#include "bt_hci_length.h"
int bt_packet_length(uint8_t type,const uint8_t *p,size_t n,size_t max_acl,int tx) {
 if(!p)return 0;
 switch(type){
 case 1:return tx&&n>=3&&n<=258&&n==3u+p[2];
 case 2:return n>=4&&n<=max_acl&&n==4u+p[2]+((size_t)p[3]<<8);
 case 4:return !tx&&n>=2&&n<=257&&n==2u+p[1];
 default:return 0;
 }
}
