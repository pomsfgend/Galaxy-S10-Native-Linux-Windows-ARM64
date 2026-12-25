#include <Uefi.h>
#include <Library/UefiBootServicesTableLib.h>
#include "G973fSplashGop.h"
#include "G973fSplashAsset.h"
#include <assert.h>
#include <stdlib.h>
#include <stdio.h>
#define DEBUG(x) ((void)0)
#define EFI_D_ERROR 0
#define BG_SYSTEM_LOGO 0
EFI_SYSTEM_TABLE ST={0};EFI_SYSTEM_TABLE *gST=&ST;
static EFI_SIMPLE_TEXT_OUTPUT_MODE TextMode={0};static EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL Text={0};
static EFI_GRAPHICS_OUTPUT_MODE_INFORMATION Info={0};static EFI_GRAPHICS_OUTPUT_PROTOCOL_MODE Mode={0};static EFI_GRAPHICS_OUTPUT_PROTOCOL Gop={0};
static EFI_GRAPHICS_OUTPUT_PROTOCOL *mWaitSplashGop=NULL;
static G973F_SPLASH_GOP mWaitSplash;
static gs_pixel *mWaitPixels=NULL;
static UINT32 mWaitFrame=0;
static INT32 mWaitCursorRow=0,mWaitCursorColumn=0;
static BOOLEAN mWaitEligible=FALSE;
static unsigned Allocs,Frees,Blts,Restores,FailBlt,FailAlloc;
VOID *AllocatePool(UINTN n){if(FailAlloc)return NULL;Allocs++;return malloc(n);}
VOID FreePool(VOID*p){Frees++;free(p);}
static EFI_STATUS DisplayBootGraphic(int which){assert(which==BG_SYSTEM_LOGO);Restores++;return EFI_SUCCESS;}
static EFI_STATUS EFIAPI Blt(EFI_GRAPHICS_OUTPUT_PROTOCOL *g,EFI_GRAPHICS_OUTPUT_BLT_PIXEL *pixels,EFI_GRAPHICS_OUTPUT_BLT_OPERATION op,UINTN sx,UINTN sy,UINTN dx,UINTN dy,UINTN w,UINTN h,UINTN delta){
 assert(g==&Gop&&pixels&&op==EfiBltBufferToVideo&&!sx&&!sy&&!dx&&!dy&&w==GS_DISPLAY_WIDTH&&h==GS_DISPLAY_HEIGHT&&delta==GS_DISPLAY_WIDTH*sizeof(*pixels));
 Blts++;return FailBlt?EFI_DEVICE_ERROR:EFI_SUCCESS;
}
#include "DrawWaitSplash-extracted.inc"
static void init(void){assert(mWaitPixels==NULL);mWaitEligible=TRUE;mWaitSplashGop=&Gop;mWaitCursorRow=TextMode.CursorRow=0;mWaitCursorColumn=TextMode.CursorColumn=0;Blts=Allocs=Frees=Restores=FailBlt=FailAlloc=0;}
int main(void){
 ST.ConOut=&Text;Text.Mode=&TextMode;Info.HorizontalResolution=GS_DISPLAY_WIDTH;Info.VerticalResolution=GS_DISPLAY_HEIGHT;Mode.Info=&Info;Mode.SizeOfInfo=sizeof(Info);Mode.MaxMode=1;Mode.Mode=0;Gop.Mode=&Mode;Gop.Blt=Blt;
 init();for(unsigned i=0;i<9;i++)assert(DrawWaitSplash(3-i/3));assert(Blts==9&&Allocs==1&&Frees==1&&!mWaitEligible&&!mWaitPixels);assert(!DrawWaitSplash(0));
 init();assert(DrawWaitSplash(3));TextMode.CursorRow=1;assert(!DrawWaitSplash(3)&&Blts==1&&Frees==1&&Restores==0);
 init();assert(DrawWaitSplash(3));assert(!DrawWaitSplash(0)&&Blts==1&&Frees==1&&Restores==0);
 init();assert(DrawWaitSplash(3));FailBlt=1;assert(!DrawWaitSplash(3)&&Blts==2&&Frees==1&&Restores==1);
 init();FailAlloc=1;assert(!DrawWaitSplash(3)&&!Blts&&!Allocs&&!Frees&&!mWaitEligible);
 puts("PASS: actual extracted session + approved 9-frame asset/player, 9 Blts, cleanup, cursor abort, early stop, Blt failure restore, allocation failure");return 0;
}
