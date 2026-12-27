/* SPDX-License-Identifier: BSD-2-Clause; host-only fixture. */
#include "g973f_workspace_wdk.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <stdalign.h>
static alignas(4096) unsigned char memory[G973F_WORKSPACE_BYTES];
static unsigned allocs, maps, mode;
PVOID StorPortGetUncachedExtension(PVOID a, PPORT_CONFIGURATION_INFORMATION c, ULONG length) {
    assert(a && c && length==sizeof memory); allocs++; return mode==1?NULL:memory;
}
STOR_PHYSICAL_ADDRESS StorPortGetPhysicalAddress(PVOID a,PVOID request,PVOID va,ULONG *size) {
    assert(a && !request && maps<4); maps++;
    size_t off=(unsigned char*)va-memory;
    assert(off<sizeof memory); assert(*size<=sizeof memory-off);
    if(mode==2 && maps==2) (*size)--;
    uint64_t pa=UINT64_C(0x100000)+off;
    if(mode==3 && maps==3) pa=0x200000;
    if(mode==4 && maps==2) pa=0x100000;
    if(mode==5 && maps==1) pa=0;
    if(mode==6 && maps==4) (*size)--;
    if(mode==7 && maps==4) pa=0x100000;
    return (STOR_PHYSICAL_ADDRESS){(int64_t)pa};
}
static void reset(struct g973f_wdk_workspace *w, unsigned m){ memset(w,0,sizeof *w);allocs=maps=0;mode=m; }
int main(void) {
    unsigned n=0; int adapter=1; PORT_CONFIGURATION_INFORMATION c={1,0};
    struct g973f_dma_limits l={0x100000,0x200000,7};struct g973f_wdk_workspace w;
    #define T(x) do { assert(x);n++; } while(0)
    reset(&w,0);T(G973fPrepareOsOwnedWorkspace(&adapter,&c,NULL,&w)==STATUS_INVALID_PARAMETER && allocs==0);
    reset(&w,0);c.Dma64BitAddresses=1;T(G973fPrepareOsOwnedWorkspace(&adapter,&c,&l,&w)==STATUS_NOT_SUPPORTED && allocs==0);c.Dma64BitAddresses=0;
    reset(&w,0);w.allocation=memory;T(G973fPrepareOsOwnedWorkspace(&adapter,&c,&l,&w)==STATUS_INVALID_PARAMETER && allocs==0);
    reset(&w,1);T(G973fPrepareOsOwnedWorkspace(&adapter,&c,&l,&w)==STATUS_INSUFFICIENT_RESOURCES && allocs==1 && maps==0 && !w.allocation);
    for(unsigned m=2;m<=7;m++){reset(&w,m);T(G973fPrepareOsOwnedWorkspace(&adapter,&c,&l,&w)==STATUS_DEVICE_CONFIGURATION_ERROR && allocs==1 && w.allocation && !w.owner_epoch && !w.dma.region[0].address);T(G973fPrepareOsOwnedWorkspace(&adapter,&c,&l,&w)==STATUS_INVALID_PARAMETER && allocs==1);}
    reset(&w,0);T(G973fPrepareOsOwnedWorkspace(&adapter,&c,&l,&w)==STATUS_SUCCESS && allocs==1 && maps==4 && w.owner_epoch==7);T(g973f_workspace_dma_valid(&l,&w.dma));T(w.allocation==memory);
    T(G973fPrepareOsOwnedWorkspace(&adapter,&c,&l,&w)==STATUS_INVALID_PARAMETER && allocs==1);
    printf("%u actual WDK-wrapper fixture tests PASS\n",n);return 0;
}
