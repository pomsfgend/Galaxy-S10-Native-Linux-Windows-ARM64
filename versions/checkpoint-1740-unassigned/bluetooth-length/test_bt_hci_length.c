#include "bt_hci_length.h"
#include <assert.h>
#include <stdio.h>
int main(void){
 uint8_t cmd[258]={3,12,255},ev[257]={14,255},acl[1028]={1,0,0,4};
 assert(bt_packet_length(1,cmd,sizeof(cmd),1028,1));assert(!bt_packet_length(1,cmd,sizeof(cmd),1028,0));
 assert(bt_packet_length(4,ev,sizeof(ev),1028,0));assert(!bt_packet_length(4,ev,sizeof(ev),1028,1));
 assert(bt_packet_length(2,acl,sizeof(acl),1028,0));assert(bt_packet_length(2,acl,sizeof(acl),1028,1));
 assert(!bt_packet_length(2,acl,sizeof(acl),1027,0));
 unsigned n=0;for(size_t i=0;i<sizeof(cmd);++i){assert(!bt_packet_length(1,cmd,i,1028,1));n++;}
 for(size_t i=0;i<sizeof(ev);++i){assert(!bt_packet_length(4,ev,i,1028,0));n++;}
 for(size_t i=0;i<sizeof(acl);++i){assert(!bt_packet_length(2,acl,i,1028,0));n++;}
 for(unsigned i=0;i<256;++i)if(i!=1&&i!=2&&i!=4){assert(!bt_packet_length(i,cmd,sizeof(cmd),1028,1));n++;}
 printf("BTHX_LENGTH_PASS %u malformed packets rejected; ACL/command/event direction and exact size\n",n);
}
