#include "G973fSplashGop.h"
STATIC_ASSERT(sizeof(gs_pixel)==sizeof(EFI_GRAPHICS_OUTPUT_BLT_PIXEL), "GOP pixel layout");
STATIC BOOLEAN ValidMode(EFI_GRAPHICS_OUTPUT_PROTOCOL *Gop) {
  return Gop!=NULL && Gop->Blt!=NULL && Gop->Mode!=NULL && Gop->Mode->Info!=NULL &&
    Gop->Mode->SizeOfInfo>=sizeof(EFI_GRAPHICS_OUTPUT_MODE_INFORMATION) &&
    Gop->Mode->Mode<Gop->Mode->MaxMode &&
    Gop->Mode->Info->HorizontalResolution==GS_DISPLAY_WIDTH &&
    Gop->Mode->Info->VerticalResolution==GS_DISPLAY_HEIGHT;
}
VOID G973fSplashEnd(G973F_SPLASH_GOP *S) {
  if(S!=NULL){ S->Active=FALSE; gs_stop(&S->Player); }
}
EFI_STATUS G973fSplashBegin(G973F_SPLASH_GOP *S, EFI_GRAPHICS_OUTPUT_PROTOCOL *Gop, gs_pixel *Buffer, UINTN Capacity, CONST UINT8 *Asset, UINTN Size) {
  if(S==NULL)return EFI_INVALID_PARAMETER;
  S->Active=FALSE; S->Gop=NULL; S->Buffer=NULL; S->Capacity=0;
  if(!ValidMode(Gop))return EFI_UNSUPPORTED;
  if(Buffer==NULL||Capacity<GS_PIXELS)return EFI_BAD_BUFFER_SIZE;
  if(!gs_open(&S->Player,Asset,Size))return EFI_COMPROMISED_DATA;
  S->Gop=Gop; S->Buffer=Buffer; S->Capacity=Capacity; S->Mode=Gop->Mode->Mode; S->Active=TRUE;
  return EFI_SUCCESS;
}
EFI_STATUS G973fSplashTick(G973F_SPLASH_GOP *S, UINT32 ElapsedMs, BOOLEAN AlertOrMenu) {
  EFI_STATUS Status; gs_result Result;
  if(S==NULL)return EFI_INVALID_PARAMETER;
  if(AlertOrMenu){G973fSplashEnd(S);return EFI_ABORTED;}
  if(!S->Active)return EFI_NOT_READY;
  if(!ValidMode(S->Gop)||S->Gop->Mode->Mode!=S->Mode){G973fSplashEnd(S);return EFI_MEDIA_CHANGED;}
  Result=gs_tick(&S->Player,ElapsedMs,FALSE,S->Buffer,S->Capacity);
  if(Result==GS_IDLE)return EFI_SUCCESS;
  if(Result!=GS_FRAME){G973fSplashEnd(S);return Result==GS_STOP?EFI_NOT_READY:EFI_COMPROMISED_DATA;}
  Status=S->Gop->Blt(S->Gop,(EFI_GRAPHICS_OUTPUT_BLT_PIXEL *)(VOID *)S->Buffer,EfiBltBufferToVideo,0,0,0,0,GS_DISPLAY_WIDTH,GS_DISPLAY_HEIGHT,GS_DISPLAY_WIDTH*sizeof(EFI_GRAPHICS_OUTPUT_BLT_PIXEL));
  if(EFI_ERROR(Status))G973fSplashEnd(S);
  return Status;
}
