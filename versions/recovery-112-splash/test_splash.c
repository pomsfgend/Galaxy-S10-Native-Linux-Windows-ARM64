#include "splash_player.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
static uint8_t *file(const char *n,size_t *sz){FILE *f=fopen(n,"rb");assert(f);fseek(f,0,SEEK_END);long z=ftell(f);assert(z>0);*sz=(size_t)z;rewind(f);uint8_t *b=malloc(*sz);assert(b&&fread(b,1,*sz,f)==*sz);fclose(f);return b;}
static uint32_t rd(const uint8_t *p){return (uint32_t)p[0]|((uint32_t)p[1]<<8)|((uint32_t)p[2]<<16)|((uint32_t)p[3]<<24);}
static uint64_t hash(const void *p,size_t n){const uint8_t *b=p;uint64_t hv=14695981039346656037ull;while(n--){hv^=*b++;hv*=1099511628211ull;}return hv;}
int main(int argc,char **argv){assert(argc==2);size_t n;uint8_t *b=file(argv[1],&n),*copy=malloc(n);assert(copy);gs_pixel *o=malloc(GS_PIXELS*sizeof(*o));assert(o);gs_player p;
 assert(gs_open(&p,b,n));unsigned cnt=p.count;clock_t begin=clock();for(unsigned i=0;i<cnt;i++){assert(gs_tick(&p,i*500u,0,o,GS_PIXELS)==GS_FRAME);printf("frame%u %016llx\n",i,(unsigned long long)hash(o,GS_PIXELS*sizeof(*o)));assert(gs_tick(&p,i*500u,0,o,GS_PIXELS)==GS_IDLE);}printf("decode+hash_host_ms %.1f\n",1000.0*(clock()-begin)/CLOCKS_PER_SEC);assert(gs_tick(&p,p.duration,0,o,GS_PIXELS)==GS_STOP);
 assert(gs_open(&p,b,n));assert(gs_tick(&p,2000,0,o,GS_PIXELS)==GS_FRAME&&p.last==4);assert(gs_tick(&p,500,0,o,GS_PIXELS)==GS_IDLE);o[0]=(gs_pixel){1,2,3,4};assert(gs_tick(&p,2500,1,o,GS_PIXELS)==GS_STOP&&o[0].Reserved==4);assert(gs_tick(&p,3000,0,o,GS_PIXELS)==GS_STOP&&o[0].Reserved==4);
 assert(gs_open(&p,b,n));assert(gs_tick(&p,0,0,o,GS_PIXELS-1)==GS_BAD&&p.stopped);assert(gs_tick(&p,1000,0,o,GS_PIXELS)==GS_STOP);
 assert(!gs_open(&p,b,19));assert(!gs_open(&p,b,n-1));assert(!gs_open(&p,NULL,n));assert(!gs_open(NULL,b,n));
 unsigned offs[]={0,8,10,12,14,16,20,24,28,32,36,40};for(unsigned i=0;i<sizeof(offs)/sizeof(offs[0]);i++){memcpy(copy,b,n);copy[offs[i]]^=0x80;assert(!gs_open(&p,copy,n));}
 size_t first=rd(b+20),palette=3u*b[14];memcpy(copy,b,n);copy[first+palette]=0;assert(!gs_open(&p,copy,n));memcpy(copy,b,n);copy[first+palette+1]=255;assert(!gs_open(&p,copy,n));
 /* Even if caller violates immutable contract and corrupts directory after admission, fail safely at draw. */
 memcpy(copy,b,n);assert(gs_open(&p,copy,n));memset(copy+20,255,4);assert(gs_tick(&p,0,0,o,GS_PIXELS)==GS_BAD&&p.stopped);
 free(o);free(copy);free(b);puts("PASS: actual asset frames; bounds, malformed metadata, corruption, dropped frames, alert and no post-stop render");return 0;}
