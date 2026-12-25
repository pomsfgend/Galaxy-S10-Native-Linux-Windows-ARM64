#include "G973fSplashGop.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
static unsigned Calls; static EFI_STATUS ReturnStatus;
static EFI_STATUS EFIAPI FakeBlt(EFI_GRAPHICS_OUTPUT_PROTOCOL *This, EFI_GRAPHICS_OUTPUT_BLT_PIXEL *B,EFI_GRAPHICS_OUTPUT_BLT_OPERATION Op,UINTN Sx,UINTN Sy,UINTN Dx,UINTN Dy,UINTN W,UINTN H,UINTN Delta){
 assert(This && B && Op==EfiBltBufferToVideo && Sx==0 && Sy==0 && Dx==0 && Dy==0 && W==1440 && H==3040 && Delta==5760); Calls++; return ReturnStatus;
}
int main(void){
 FILE *f=fopen("splash180.bin","rb");assert(f);fseek(f,0,SEEK_END);long n=ftell(f);assert(n>0);rewind(f);UINT8 *asset=malloc((size_t)n);assert(asset&&fread(asset,1,n,f)==(size_t)n);fclose(f);
 gs_pixel *buf=malloc(GS_PIXELS*sizeof(*buf));assert(buf);EFI_GRAPHICS_OUTPUT_MODE_INFORMATION info={0}; info.HorizontalResolution=1440;info.VerticalResolution=3040;
 EFI_GRAPHICS_OUTPUT_PROTOCOL_MODE mode={0};mode.MaxMode=2;mode.Mode=0;mode.Info=&info;mode.SizeOfInfo=sizeof(info);
 EFI_GRAPHICS_OUTPUT_PROTOCOL gop={0};gop.Blt=FakeBlt;gop.Mode=&mode;G973F_SPLASH_GOP s={0};
 assert(G973fSplashBegin(&s,&gop,buf,GS_PIXELS,asset,n)==EFI_SUCCESS);
 assert(G973fSplashTick(&s,0,FALSE)==EFI_SUCCESS&&Calls==1);assert(G973fSplashTick(&s,100,FALSE)==EFI_SUCCESS&&Calls==1);assert(G973fSplashTick(&s,1500,FALSE)==EFI_SUCCESS&&Calls==2);
 assert(G973fSplashTick(&s,2000,TRUE)==EFI_ABORTED&&Calls==2);assert(G973fSplashTick(&s,2500,FALSE)==EFI_NOT_READY&&Calls==2);
 assert(G973fSplashBegin(&s,&gop,buf,GS_PIXELS,asset,n)==EFI_SUCCESS);mode.Mode=1;assert(G973fSplashTick(&s,0,FALSE)==EFI_MEDIA_CHANGED&&Calls==2); mode.Mode=0;
 assert(G973fSplashBegin(&s,&gop,buf,GS_PIXELS,asset,n)==EFI_SUCCESS);ReturnStatus=EFI_DEVICE_ERROR;assert(G973fSplashTick(&s,0,FALSE)==EFI_DEVICE_ERROR&&Calls==3);assert(G973fSplashTick(&s,500,FALSE)==EFI_NOT_READY&&Calls==3);ReturnStatus=EFI_SUCCESS;
 info.HorizontalResolution=1080;assert(G973fSplashBegin(&s,&gop,buf,GS_PIXELS,asset,n)==EFI_UNSUPPORTED);info.HorizontalResolution=1440;
 assert(G973fSplashBegin(&s,&gop,buf,GS_PIXELS-1,asset,n)==EFI_BAD_BUFFER_SIZE);assert(G973fSplashBegin(&s,&gop,buf,GS_PIXELS,asset,n-1)==EFI_COMPROMISED_DATA);
 assert(G973fSplashBegin(&s,&gop,buf,GS_PIXELS,asset,n)==EFI_SUCCESS);G973fSplashEnd(&s);assert(G973fSplashTick(&s,0,FALSE)==EFI_NOT_READY&&Calls==3);
 free(buf);free(asset);puts("PASS: ordinary GOP Blt parameters, one frame per tick, unchanged mode, early alert, stop on failed blt, invalid geometry/buffer/asset, no drawing after End");return 0;
}
