/* SPDX-License-Identifier: MIT */
/* Optional read-only diagnostic protocol; never used by boot policy. */
static const Guid fsys1_id={0x0c15a693,0xa182,0x4f31,{0xa1,0xc0,0x12,0x8e,0x32,0xc5,0x81,0xd3}};
typedef struct {u32 version,size,registered,configured,gate_valid,rate_valid,manual_driver,mode_known;u64 rate[3];int32_t refs[3],lookup[3],gate[3],rate_status[3];} Fsys1Wire;
typedef struct {u32 version,size;Status (*read)(Fsys1Wire*,u32);} Fsys1Service;
_Static_assert(sizeof(Fsys1Wire)==104 && sizeof(Fsys1Service)==16,"FSYS1 observation ABI");
static void fs1_hex(char *s,u64 v,unsigned digits){for(unsigned i=0;i<digits;i++)s[i]="0123456789abcdef"[(v>>(4*(digits-i-1)))&15];}
static void fs1_append(const char *s,N n){if(used+n<sizeof(record)){copy(record+used,s,n);used+=n;}}
static void fs1_silent(Context*c){
    void *p=0;Fsys1Service *svc;Fsys1Wire w={0};Status st;
    static const char tmpl[]="FS1 v1 hw=? masks=00000 hz=0000000000000000,0000000000000000,0000000000000000\n";
    char row[sizeof(tmpl)]; copy(row,tmpl,sizeof(tmpl));
    if(!c->b->locate_proto)return;
    st=c->b->locate_proto(&fsys1_id,0,&p);
    if(st||!p){static const char missing[]="FS1 UNAVAILABLE\n";fs1_append(missing,sizeof(missing)-1);return;}
    svc=p;
    if(svc->version!=1||svc->size!=sizeof(*svc)||!svc->read||svc->read(&w,sizeof(w))!=OK||w.version!=1||w.size!=sizeof(w)||w.mode_known||w.manual_driver>1||((w.registered|w.configured|w.gate_valid|w.rate_valid)&~7u)||(w.configured&~w.gate_valid)||(w.gate_valid&~w.registered)||(w.rate_valid&~w.registered)){
        static const char invalid[]="FS1 INVALID\n";fs1_append(invalid,sizeof(invalid)-1);return;
    }
    fs1_hex(row+18,w.registered,1);fs1_hex(row+19,w.configured,1);fs1_hex(row+20,w.gate_valid,1);fs1_hex(row+21,w.rate_valid,1);fs1_hex(row+22,w.manual_driver,1);
    fs1_hex(row+27,w.rate[0],16);fs1_hex(row+44,w.rate[1],16);fs1_hex(row+61,w.rate[2],16);
    fs1_append(row,sizeof(row)-1);
}
