
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <errno.h>
#include <stdarg.h>
typedef uint32_t u32;
struct device {void *of_node; int compat, prop, subsystem; const char *part, *prefix; unsigned addr; int reg_valid;};
struct dsp {const char *part;};
struct cs35l41_private {struct device *dev; struct dsp dsp;};
static int root;
static int of_machine_is_compatible(const char *s){return root && !strcmp(s,"samsung,beyond1lte");}
static int of_device_is_compatible(void *p,const char *s){return p && ((struct device*)p)->compat && !strcmp(s,"cirrus,cs35l40");}
static int device_property_present(struct device*d,const char*k){if(!strcmp(k,"cirrus,dsp-part-name"))return d->prop;if(!strcmp(k,"cirrus,subsystem-id"))return d->subsystem;return 0;}
static int device_property_read_string(struct device*d,const char*k,const char**v){if(!strcmp(k,"cirrus,dsp-part-name"))*v=d->part;else if(!strcmp(k,"sound-name-prefix"))*v=d->prefix;else return -EINVAL;return *v?0:-EINVAL;}
static int device_property_read_u32(struct device*d,const char*k,u32*v){if(strcmp(k,"reg")||!d->reg_valid)return -EINVAL;*v=d->addr;return 0;}
static int dev_err_probe(struct device*d,int ret,const char*fmt,...){(void)d;(void)fmt;return ret;}
static void dev_info(struct device*d,const char*fmt,...){(void)d;(void)fmt;}
static int cs35l41_select_g973f_stock_part(struct cs35l41_private *cs35l41)
{
	struct device *dev = cs35l41->dev;
	const char *part, *prefix, *expected;
	u32 addr;

	cs35l41->dsp.part = "cs35l41";
	if (!dev->of_node ||
	    !of_machine_is_compatible("samsung,beyond1lte") ||
	    !of_device_is_compatible(dev->of_node, "cirrus,cs35l40") ||
	    !device_property_present(dev, "cirrus,dsp-part-name"))
		return 0;

	if (device_property_present(dev, "cirrus,subsystem-id") ||
	    device_property_read_string(dev, "cirrus,dsp-part-name", &part) ||
	    device_property_read_string(dev, "sound-name-prefix", &prefix) ||
	    device_property_read_u32(dev, "reg", &addr))
		return dev_err_probe(dev, -EINVAL,
				     "invalid G973F stock DSP naming properties\n");

	if (addr == 0x40 && !strcmp(prefix, "Bottom"))
		expected = "cs35l40-bot";
	else if (addr == 0x41 && !strcmp(prefix, "Receiver"))
		expected = "cs35l40-rcv";
	else
		return dev_err_probe(dev, -EINVAL,
				     "G973F stock DSP amplifier role mismatch\n");

	if (strcmp(part, expected))
		return dev_err_probe(dev, -EINVAL,
				     "G973F stock DSP part name mismatch\n");

	cs35l41->dsp.part = expected;
	dev_info(dev, "G973F explicit DSP part name: %s (naming only)\n", expected);

	return 0;
}
static int test(const char*label,int isroot,int compat,int prop,int subsystem,const char *part,const char *prefix,unsigned addr,int reg_valid,int has_of,int expected_rc,const char*expected_part)
{
 struct device d={.compat=compat,.prop=prop,.subsystem=subsystem,.part=part,.prefix=prefix,.addr=addr,.reg_valid=reg_valid};
 struct cs35l41_private c={.dev=&d};
 d.of_node=has_of?&d:NULL;root=isroot;
 int rc=cs35l41_select_g973f_stock_part(&c);
 if(rc!=expected_rc||strcmp(c.dsp.part,expected_part)){fprintf(stderr,"%s FAIL rc=%d part=%s\n",label,rc,c.dsp.part);return 1;}
 printf("%s PASS\n",label);
 return 0;
}
int main(void)
{
 int n=0;
 n+=test("ordinary-default",1,1,0,0,NULL,"Bottom",0x40,1,1,0,"cs35l41");
 n+=test("other-root",0,1,1,0,"cs35l40-bot","Bottom",0x40,1,1,0,"cs35l41");
 n+=test("other-codec",1,0,1,0,"cs35l40-bot","Bottom",0x40,1,1,0,"cs35l41");
 n+=test("non-OF",1,1,1,0,"cs35l40-bot","Bottom",0x40,1,0,0,"cs35l41");
 n+=test("bottom-exact",1,1,1,0,"cs35l40-bot","Bottom",0x40,1,1,0,"cs35l40-bot");
 n+=test("receiver-exact",1,1,1,0,"cs35l40-rcv","Receiver",0x41,1,1,0,"cs35l40-rcv");
 n+=test("reject-cross-part",1,1,1,0,"cs35l40-rcv","Bottom",0x40,1,1,-EINVAL,"cs35l41");
 n+=test("reject-cross-prefix",1,1,1,0,"cs35l40-bot","Receiver",0x40,1,1,-EINVAL,"cs35l41");
 n+=test("reject-unexpected-address",1,1,1,0,"cs35l40-bot","Bottom",0x42,1,1,-EINVAL,"cs35l41");
 n+=test("reject-malformed-part",1,1,1,0,NULL,"Bottom",0x40,1,1,-EINVAL,"cs35l41");
 n+=test("reject-missing-prefix",1,1,1,0,"cs35l40-bot",NULL,0x40,1,1,-EINVAL,"cs35l41");
 n+=test("reject-missing-reg",1,1,1,0,"cs35l40-bot","Bottom",0x40,0,1,-EINVAL,"cs35l41");
 n+=test("reject-subsystem-conflict",1,1,1,1,"cs35l40-bot","Bottom",0x40,1,1,-EINVAL,"cs35l41");
 return n?1:0;
}
