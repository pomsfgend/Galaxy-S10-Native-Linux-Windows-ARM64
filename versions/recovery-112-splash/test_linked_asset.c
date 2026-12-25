#include "G973fSplashAsset.h"
#include "splash_player.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int main(void){
 assert(gG973fSplashAssetSize==99488); FILE *f=fopen("splash180.bin","rb");assert(f);uint8_t *b=malloc(gG973fSplashAssetSize);assert(b);assert(fread(b,1,gG973fSplashAssetSize,f)==gG973fSplashAssetSize&&fgetc(f)==EOF);fclose(f);assert(memcmp(b,gG973fSplashAsset,gG973fSplashAssetSize)==0);free(b);gs_player p;assert(gs_open(&p,gG973fSplashAsset,gG973fSplashAssetSize));assert(p.count==9&&p.width==180&&p.height==380&&p.duration==4500);puts("PASS: linked immutable asset exact 99,488B, match approved bytes, 9 validated frames");return 0;
}
