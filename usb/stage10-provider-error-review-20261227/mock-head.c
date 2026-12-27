/* Synthetic unit adapters: no hardware, register or USB calls. SPDX-License-Identifier: GPL-2.0 */
#include <stdio.h>
#include <stdbool.h>
#include <stddef.h>
#include <string.h>
enum usb_role {USB_ROLE_NONE, USB_ROLE_HOST, USB_ROLE_DEVICE};
enum {EXTCON_USB=1, EXTCON_USB_HOST, MAX77705_CC_INT, MAX77705_CC_STATUS0, MAX77705_PD_STATUS1};
enum {MAX77705_CCSTAT=7, MAX77705_CCSTAT_SINK=1, MAX77705_PD_DATAROLE_DFP=128,
 MAX77705_CC_STAT_INT=1, MAX77705_POLL_INTERVAL_MS=1000};
struct work_struct {int unused;}; struct device {void *of_node;}; struct device_node {int unused;};
struct max77705_muic {struct device *dev;void *regmap,*edev,*role_sw;enum usb_role current_role;struct work_struct work; bool routed,mailbox_failed;};
static struct device node; static struct max77705_muic m;
static int fails, attached, dfp, route_calls, route_error, sets, queues, withdraw_error, direct_calls;
static bool state[3];
#define FIELD_GET(mask,x) ((x)&(mask))
#define container_of(p,t,f) ((t *)((char *)(p)-offsetof(t,f)))
#define to_delayed_work(w) (w)
#define dev_warn_ratelimited(...) ((void)0)
#define dev_warn(...) ((void)0)
#define dev_info(...) ((void)0)
static int max77705_muic_read_uic(struct max77705_muic *x,unsigned *uic,bool *reset){*uic=0;*reset=false;return fails==1?-1:0;}
static int regmap_read(void *r,int a,unsigned *v){*v=a==MAX77705_CC_STATUS0?(unsigned)attached:a==MAX77705_PD_STATUS1?(unsigned)dfp:0;return ((a==MAX77705_CC_INT&&fails==2)||(a==MAX77705_CC_STATUS0&&fails==3)||(a==MAX77705_PD_STATUS1&&fails==4))?-1:0;}
static int max77705_muic_route_usb(struct max77705_muic*x){route_calls++;return route_error;}
static int extcon_get_state(void *e,unsigned c){return state[c];}
static int extcon_set_state_sync(void *e,unsigned c,bool val){sets++;if(withdraw_error&&state[c]&&!val)return -1;state[c]=val;return 0;}
#define of_find_node_opts_by_path(a,b) NULL
#define of_parse_phandle(a,b,c) NULL
#define of_fwnode_handle(a) (a)
#define of_node_put(a) ((void)0)
#define usb_role_switch_find_by_fwnode(a) NULL
#define usb_role_switch_get(a) NULL
static int usb_role_switch_set_role(void *sw,enum usb_role r){direct_calls++;return 0;}
#define system_freezable_wq NULL
#define msecs_to_jiffies(x) (x)
static int queue_delayed_work(void *w,struct work_struct *x,int t){queues++;return 1;}
