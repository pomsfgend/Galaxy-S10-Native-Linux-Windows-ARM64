#include <Uefi/UefiBaseType.h>
#include <Protocol/GraphicsOutput.h>
#include "splash_player.h"
typedef struct {
  gs_player Player;
  EFI_GRAPHICS_OUTPUT_PROTOCOL *Gop;
  gs_pixel *Buffer;
  UINTN Capacity;
  UINT32 Mode;
  BOOLEAN Active;
} G973F_SPLASH_GOP;
EFI_STATUS G973fSplashBegin(G973F_SPLASH_GOP *Session, EFI_GRAPHICS_OUTPUT_PROTOCOL *Gop, gs_pixel *Buffer, UINTN Capacity, CONST UINT8 *Asset, UINTN Size);
EFI_STATUS G973fSplashTick(G973F_SPLASH_GOP *Session, UINT32 ElapsedMs, BOOLEAN AlertOrMenu);
VOID G973fSplashEnd(G973F_SPLASH_GOP *Session);

