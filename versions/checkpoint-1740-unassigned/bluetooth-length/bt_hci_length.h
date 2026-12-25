#pragma once
#include <stddef.h>
#include <stdint.h>
/* BTHX v1 data excludes H4 type byte; packet length contains HCI header. */
int bt_packet_length(uint8_t type,const uint8_t *p,size_t n,size_t max_acl,int tx);
