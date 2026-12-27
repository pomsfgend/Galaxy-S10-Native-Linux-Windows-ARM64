#pragma once
#include <dm.h>
#include <efi_loader.h>
struct g973_observation{u64 affinity,gicd,gicc,gich,gicv;u32 timer_hz,banked_targets;};typedef efi_status_t (*g973_observer)(struct g973_observation *);efi_status_t g973_install_observer(g973_observer);
