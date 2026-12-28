#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-2.0-only
"""Apply AFTER prepare.py. Adds an opt-in governor to this Panfrost tree."""
import sys
from pathlib import Path
src=Path(sys.argv[1])/'drivers/gpu/drm/panfrost/panfrost_devfreq.c'
s=src.read_text(encoding="utf-8")
def change(needle,replace):
    global s
    if s.count(needle)!=1: raise RuntimeError('source drift: '+needle[:30])
    s=s.replace(needle,replace)
change('#include <linux/devfreq.h>', '#include <linux/devfreq.h>\n#include <linux/devfreq-governor.h>\n#include <linux/slab.h>')
mark='static int panfrost_read_speedbin(struct device *dev)'
change(mark,r'''/* G973F only, sampled at the Panfrost interval. The frequencies and
 * per-level thresholds follow the Exynos 9820 G3D table. The timing policy
 * is independent of Android. Normal devfreq PM QoS/OPP clamping stays in
 * the core. No forced clocks or voltages. Default remains simple_ondemand.
 */
struct s10_level {
	unsigned long hz;
	unsigned int down, up, samples;
};

static const struct s10_level s10_levels[] = {
	{ 156000000,  0,  85, 1 },
	{ 200000000, 78,  85, 1 },
	{ 260000000, 78,  85, 1 },
	{ 325000000, 78,  85, 1 },
	{ 377000000, 78,  90, 1 },
	{ 433000000, 78,  95, 1 },
	{ 572000000, 78,  98, 5 },
	{ 650000000, 78,  98, 5 },
	{ 702000000, 78, 100, 9 },
};

struct s10_filter {
	unsigned long last;
	unsigned int low;
};

static int s10_step(struct s10_filter *state, unsigned long hz,
		    unsigned long busy, unsigned long total, unsigned long *out)
{
	const struct s10_level *level;
	unsigned int i;

	for (i = 0; i < ARRAY_SIZE(s10_levels); i++)
		if (s10_levels[i].hz == hz)
			break;
	if (i == ARRAY_SIZE(s10_levels) || busy > total || !total ||
	    total > ULONG_MAX / 100) {
		state->low = 0;
		return -EINVAL;
	}
	if (state->last != hz)
		state->low = 0;
	state->last = hz;
	level = &s10_levels[i];
	if (busy * 100 > total * level->up && i + 1 < ARRAY_SIZE(s10_levels)) {
		i++;
		state->low = 0;
	} else if (i && busy * 100 < total * level->down) {
		if (++state->low >= level->samples) {
			i--;
			state->low = 0;
		}
	} else {
		state->low = 0;
	}
	*out = s10_levels[i].hz;
	return 0;
}

static int s10_gov_target(struct devfreq *df, unsigned long *hz)
{
	struct devfreq_dev_status *st = &df->last_status;
	int err;

	if (!df->governor_data)
		return -ENODEV;
	err = devfreq_update_stats(df);
	if (err)
		return err;
	return s10_step(df->governor_data, st->current_frequency, st->busy_time,
			st->total_time, hz);
}

static int s10_gov_event(struct devfreq *df, unsigned int event, void *data)
{
	struct device *dev = df->dev.parent;
	struct panfrost_device *pf;

	if (df->profile != &panfrost_devfreq_profile ||
	    !of_machine_is_compatible("samsung,beyond1lte") ||
	    !of_device_is_compatible(dev->of_node, "samsung,exynos9820-mali"))
		return -ENODEV;
	pf = dev_get_drvdata(dev);
	if (!pf || !pf->pfdevfreq.s10_mif)
		return -ENODEV;
	switch (event) {
	case DEVFREQ_GOV_START:
		df->governor_data = kzalloc(sizeof(struct s10_filter), GFP_KERNEL);
		if (!df->governor_data)
			return -ENOMEM;
		devfreq_monitor_start(df);
		break;
	case DEVFREQ_GOV_STOP:
		devfreq_monitor_stop(df);
		kfree(df->governor_data);
		df->governor_data = NULL;
		break;
	case DEVFREQ_GOV_SUSPEND:
		devfreq_monitor_suspend(df);
		break;
	case DEVFREQ_GOV_RESUME:
		devfreq_monitor_resume(df);
		break;
	case DEVFREQ_GOV_UPDATE_INTERVAL:
		devfreq_update_interval(df, data);
		break;
	}
	return 0;
}

static struct devfreq_governor s10_governor = {
	.name = "s10_steps",
	.get_target_freq = s10_gov_target,
	.event_handler = s10_gov_event,
};

'''+mark)
change('\tdevfreq = devm_devfreq_add_device(dev, &panfrost_devfreq_profile,',r'''	if (pfdevfreq->s10_mif) {
		ret = devm_devfreq_add_governor(dev, &s10_governor);
		if (ret)
			dev_warn(dev, "s10_steps unavailable: %d\n", ret);
	}

	devfreq = devm_devfreq_add_device(dev, &panfrost_devfreq_profile,''')
src.write_text(s,encoding="utf-8",newline="\n")
