/**
  Copyright (C) DuoWoA authors. All rights reserved.
  Copyright (C) Microsoft Corporation. All rights reserved.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Library/PcdLib.h>
#include <Library/DebugLib.h>
#include <Library/AcpiTableUpdateLib.h>
#include <Library/DeviceBootManagerLib.h>
#include <Library/PlatformBootManagerLib.h>
#include <Library/UefiRuntimeServicesTableLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/SecureBootHandlerLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/MsBootOptionsLib.h>
#include <Library/BootGraphicsLib.h>
#include <Library/BootGraphics.h>
#include <Library/PrintLib.h>
#include <Protocol/BlockIo.h>
BOOLEAN G973fNextEvidenceReport(IN BOOLEAN NativeOptIn);
VOID G973fDockProbeWait(VOID);
VOID G973fPerformRecovery(VOID);
VOID G973fArmNormalReboot(VOID);
VOID G973fPerformNormalReboot(VOID);
VOID G973fWaitForExplicitRecovery(VOID);
VOID G973fBigStatusRender(VOID);

#include <Configuration/BootDevices.h>

#include "BootManager.h"
#include "G973fSettingsMenu.h"
#include "G973fWindowsMenuBoot.h"
#include "G973fLinuxMenuBoot.h"
#include "G973fV9MenuBoot.h"
#include "G973fMenuKeyboard.h"
#include "G973fSplashGop.h"
#include "G973fSplashAsset.h"

//
// Global Variables
//
STATIC UINTN XPos = 0;
STATIC UINTN YPos = 0;
STATIC BOOLEAN mShowDiagnosticDetails = TRUE;
STATIC BOOLEAN mNativeOptIn = FALSE;
// Cosmetic playback is only advanced by application-context BDS wait calls.
STATIC EFI_GRAPHICS_OUTPUT_PROTOCOL *mWaitSplashGop = NULL;
STATIC G973F_SPLASH_GOP mWaitSplash;
STATIC gs_pixel *mWaitPixels = NULL;
STATIC UINT32 mWaitFrame = 0;
STATIC INT32 mWaitCursorRow = 0, mWaitCursorColumn = 0;
STATIC BOOLEAN mWaitEligible = FALSE;

STATIC BOOLEAN SplashCursorStable(VOID) {
  return gST != NULL && gST->ConOut != NULL && gST->ConOut->Mode != NULL &&
    gST->ConOut->Mode->CursorRow == mWaitCursorRow &&
    gST->ConOut->Mode->CursorColumn == mWaitCursorColumn;
}
STATIC VOID StopWaitSplash(VOID) {
  G973fSplashEnd(&mWaitSplash);
  if (mWaitPixels != NULL) { FreePool(mWaitPixels); mWaitPixels = NULL; }
  mWaitEligible = FALSE;
  mWaitSplashGop = NULL;
}
STATIC BOOLEAN DrawWaitSplash(UINT16 TimeoutRemain) {
  EFI_STATUS Status;
  if (TimeoutRemain == 0 || !mWaitEligible || !SplashCursorStable()) {
    StopWaitSplash(); return FALSE;
  }
  if (mWaitPixels == NULL) {
    mWaitPixels = AllocatePool(GS_PIXELS * sizeof(gs_pixel));
    if (mWaitPixels == NULL) {
      StopWaitSplash();
      DEBUG ((EFI_D_ERROR, "%a: Animation buffer unavailable\n", __FUNCTION__));
      return FALSE;
    }
    Status = G973fSplashBegin(&mWaitSplash,mWaitSplashGop,mWaitPixels,GS_PIXELS,
                            gG973fSplashAsset,gG973fSplashAssetSize);
    if (EFI_ERROR(Status)) {
      StopWaitSplash();
      DEBUG ((EFI_D_ERROR, "%a: Animation setup failed %r\n", __FUNCTION__, Status));
      return FALSE;
    }
    mWaitFrame = 0;
  }
  // Existing 3-second BDS wait: 0,333,666ms ticks per second.
  // Asset time remains 500ms/frame; playback is accelerated, no added wait.
  if (mWaitFrame >= 9) { StopWaitSplash(); return FALSE; }
  Status = G973fSplashTick(&mWaitSplash,mWaitFrame * 500,FALSE);
  if (EFI_ERROR(Status)) {
    StopWaitSplash();
    if (SplashCursorStable()) { (VOID)DisplayBootGraphic(BG_SYSTEM_LOGO); }
    DEBUG ((EFI_D_ERROR, "%a: Animation stopped %r\n", __FUNCTION__, Status));
    return FALSE;
  }
  ++mWaitFrame;
  if (mWaitFrame == 9) { StopWaitSplash(); }
  return TRUE;
}


//
// BDS Combo Message
//
STATIC CONST CHAR8 *ComboMessage = "[Volume Up] UEFI Settings";

VOID
EFIAPI
PlatformBootManagerBeforeConsole ()
{
  // Signal End Of DXE
  EfiEventGroupSignal (&gEfiEndOfDxeEventGroupGuid);

  // Dispatch Deferred Images
  EfiBootManagerDispatchDeferredImages ();

  // Register Boot Options
  MsBootOptionsLibRegisterDefaultBootOptions ();

  // Register Console Variables
  EfiBootManagerUpdateConsoleVariable (ConIn,  (EFI_DEVICE_PATH_PROTOCOL *)&KeypadDevicePath,  NULL);
  EfiBootManagerUpdateConsoleVariable (ConIn,  (EFI_DEVICE_PATH_PROTOCOL *)&UsbKeyboardDevicePath, NULL);
  EfiBootManagerUpdateConsoleVariable (ConOut, (EFI_DEVICE_PATH_PROTOCOL *)&DisplayDevicePath, NULL);
  EfiBootManagerUpdateConsoleVariable (ErrOut, (EFI_DEVICE_PATH_PROTOCOL *)&DisplayDevicePath, NULL);

  // Execute Secondary Before Console
  DeviceBootManagerBeforeConsole (NULL, NULL);

  // Initialise USB controller
  EfiEventGroupSignal (&gUsbControllerInitGuid);
}

VOID
PostGopSetup (OUT EFI_GRAPHICS_OUTPUT_PROTOCOL **GopProtocol)
{
  EFI_STATUS                    Status;
  EFI_GRAPHICS_OUTPUT_PROTOCOL *LocalGopProtocol;

  // Verify Parameters
  if (GopProtocol == NULL) {
    return;
  }

  // Locate GOP Protocol
  Status = gBS->HandleProtocol (gST->ConsoleOutHandle, &gEfiGraphicsOutputProtocolGuid, (VOID *)&LocalGopProtocol);
  if (EFI_ERROR (Status) && Status != EFI_UNSUPPORTED) {
    DEBUG ((EFI_D_ERROR, "%a: Failed to Locate GOP Protocol from Handle! Status = %r\n", __FUNCTION__, Status));
    return;
  }

  // Check Status
  if (Status == EFI_UNSUPPORTED) {
    // Locate GOP Protocol
    Status = gBS->LocateProtocol (&gEfiGraphicsOutputProtocolGuid, NULL, (VOID *)&LocalGopProtocol);
    if (EFI_ERROR (Status)) {
      DEBUG ((EFI_D_ERROR, "%a: Failed to Locate GOP Protocol! Status = %r\n", __FUNCTION__, Status));
      return;
    }

    // Install GOP Protocol
    Status = gBS->InstallProtocolInterface (&gST->ConsoleOutHandle, &gEfiGraphicsOutputProtocolGuid, EFI_NATIVE_INTERFACE, LocalGopProtocol);
    if (EFI_ERROR (Status)) {
      DEBUG ((EFI_D_ERROR, "%a: Failed to Install GOP Protocol onto \"ConsoleOutHandle\"! Status = %r\n", __FUNCTION__, Status));
    }
  }

  // Pass GOP Protocol
  *GopProtocol = LocalGopProtocol;
}

VOID
EFIAPI
PlatformBootManagerAfterConsole ()
{
  EFI_STATUS                    Status      = EFI_SUCCESS;
  EFI_GRAPHICS_OUTPUT_PROTOCOL *GopProtocol = NULL;

  // Post Setup GOP
  PostGopSetup (&GopProtocol);

  // Display Boot Logo
  Status = DisplayBootGraphic (BG_SYSTEM_LOGO);
  if (EFI_ERROR (Status)) {
    DEBUG ((EFI_D_ERROR, "%a: Failed to Display Boot Logo! Status = %r\n", __FUNCTION__, Status));
  }

  // Optional first keyframe. Further frames use only the existing BDS wait;
  // no blocking playback loop, no high-TPL draw, no log suppression.
  if (!EFI_ERROR (Status) && GopProtocol != NULL) {
    gs_pixel *SplashPixels = AllocatePool (GS_PIXELS * sizeof (gs_pixel));
    if (SplashPixels != NULL) {
      G973F_SPLASH_GOP Splash;
      EFI_STATUS SplashStatus = G973fSplashBegin (&Splash, GopProtocol, SplashPixels,
                                                 GS_PIXELS, gG973fSplashAsset,
                                                 gG973fSplashAssetSize);
      if (!EFI_ERROR (SplashStatus)) {
        SplashStatus = G973fSplashTick (&Splash, 0, FALSE);
      }
      if (!EFI_ERROR (SplashStatus) && gST != NULL && gST->ConOut != NULL && gST->ConOut->Mode != NULL) {
        mWaitSplashGop = GopProtocol;
        mWaitCursorRow = gST->ConOut->Mode->CursorRow;
        mWaitCursorColumn = gST->ConOut->Mode->CursorColumn;
        mWaitEligible = TRUE;
      }
      G973fSplashEnd (&Splash);
      FreePool (SplashPixels);
      if (EFI_ERROR (SplashStatus)) {
        // A failed Blt may be partial; restore the ordinary graphic, then show errors.
        EFI_STATUS RestoreStatus = DisplayBootGraphic (BG_SYSTEM_LOGO);
        DEBUG ((EFI_D_ERROR, "%a: Optional splash skipped: %r (restore %r)\n",
                __FUNCTION__, SplashStatus, RestoreStatus));
      }
    } else {
      DEBUG ((EFI_D_ERROR, "%a: Optional splash buffer unavailable\n", __FUNCTION__));
    }
  }

  // Register Key Callback
  Status = RegisterKeyCallback ((EFI_DEVICE_PATH_PROTOCOL *)&KeypadDevicePath);
  if (!EFI_ERROR (Status) && GopProtocol != NULL) {
    // Set Screen Resolution
    UINT32 ScreenWidth  = GopProtocol->Mode->Info->HorizontalResolution;
    UINT32 ScreenHeight = GopProtocol->Mode->Info->VerticalResolution;

    // Set Combo Message Position
    XPos = (ScreenWidth - AsciiStrLen (ComboMessage) * EFI_GLYPH_WIDTH) / 2;
    YPos = ScreenHeight * 48 / 50;
  }

  // Execute Secondary After Console
  DeviceBootManagerAfterConsole ();
  G973fArmNormalReboot ();
  if (G973fMenuHotkeyArm () && GopProtocol && GopProtocol->Mode && GopProtocol->Mode->Info) {
    ComboMessage = "[Volume Up / F2] UEFI Settings";
    UINTN Width = GopProtocol->Mode->Info->HorizontalResolution;
    UINTN MessageWidth = AsciiStrLen (ComboMessage) * EFI_GLYPH_WIDTH;
    XPos = Width > MessageWidth ? (Width - MessageWidth) / 2 : 0;
    YPos = GopProtocol->Mode->Info->VerticalResolution * 48 / 50;
  }
}

VOID
EFIAPI
PlatformBootManagerOnDemandConInConnect ()
{
  // Execute Secondary On Demand
  DeviceBootManagerOnDemandConInConnect ();
}

VOID
EFIAPI
PlatformBootManagerProcessBootCompletion (OUT EFI_BOOT_MANAGER_LOAD_OPTION *BootOption)
{
  return;
}

VOID
EFIAPI
PlatformBootManagerPriorityBoot (IN OUT UINT16 **BootNext)
{
  BOOLEAN BootManagerFlag;
  sm_action Action;
  (VOID)BootNext;

  StopWaitSplash ();
  UnregisterKeyCallback ();
  BootManagerFlag = G973fMenuHotkeyDisarm ();
  BootManagerFlag = EnterBootManager () || BootManagerFlag;
  if (!BootManagerFlag) {
    return;
  }
  EFI_STATUS WindowsStatus = EFI_NOT_READY;
  BOOLEAN WindowsReturned = FALSE;
  EFI_STATUS LinuxStatus = EFI_NOT_READY;
  BOOLEAN LinuxReturned = FALSE;
  EFI_STATUS V9Status = EFI_NOT_READY;
  BOOLEAN V9Returned = FALSE;
  do {
    Action = G973fSettingsMenu (TRUE, &mShowDiagnosticDetails, &mNativeOptIn, WindowsReturned ? &WindowsStatus : NULL, LinuxReturned ? &LinuxStatus : NULL, V9Returned ? &V9Status : NULL);
    if (Action == SM_WINDOWS_BOOT) {
      WindowsStatus = G973fWindowsMenuBoot (TRUE);
      WindowsReturned = TRUE;
    } else if (Action == SM_LINUX_BOOT) {
      LinuxStatus = G973fLinuxMenuBoot (TRUE);
      LinuxReturned = TRUE;
    } else if (Action == SM_V9_BOOT) {
      V9Status = G973fV9MenuBoot (TRUE);
      V9Returned = TRUE;
    } else if (Action == SM_V9_SEMCO_BOOT) {
      V9Status = G973fV9SemcoMenuBoot (TRUE);
      V9Returned = TRUE;
    }
  } while (Action == SM_WINDOWS_BOOT || Action == SM_LINUX_BOOT || Action == SM_V9_BOOT || Action == SM_V9_SEMCO_BOOT);
  if (Action == SM_RECOVERY) {
    G973fPerformRecovery (); // One explicit request; ordinary fallback remains.
  } else if (Action == SM_NORMAL_REBOOT) {
    G973fPerformNormalReboot ();
  }
  // Windows selection above is separate from the existing diagnostic action.

}

VOID
EFIAPI
PlatformBootManagerWaitCallback (IN UINT16 TimeoutRemain)
{
  EFI_GRAPHICS_OUTPUT_BLT_PIXEL Color;
  BOOLEAN FrameDrawn = DrawWaitSplash (TimeoutRemain);

  // Verify Combo Message Position
  if (XPos == 0 && YPos == 0) {
    return;
  }

  // Get Timeout Time
  UINT16 Timeout = PcdGet16 (PcdPlatformBootTimeOut);

  // Check Remaining Timeout
  if (FrameDrawn || TimeoutRemain == Timeout || TimeoutRemain == 0) {
    // Set Draw Color
    UINT8 DrawColor = (TimeoutRemain != 0) ? 0xFF : 0x00;

    // Set GOP Draw Color
    Color.Red = Color.Green = Color.Blue = DrawColor;

    // Print Combo Message
    AsciiPrintXY (XPos, YPos, &Color, NULL, ComboMessage);
  }
}

VOID
EFIAPI
PlatformBootManagerUnableToBoot ()
{
  EFI_STATUS Status;
  EFI_GRAPHICS_OUTPUT_PROTOCOL *Gop = NULL;
  EFI_HANDLE *Handles = NULL;
  UINTN Count = 0;
  UINTN MapSize = 0, Key = 0, DescriptorSize = 0;
  UINT32 Version = 0;
  EFI_GRAPHICS_OUTPUT_BLT_PIXEL White = {255,255,255,0};
  EFI_GRAPHICS_OUTPUT_BLT_PIXEL Black = {0,0,0,0};

  // Deliberately retain proof of BDS reached. No boot image, no disk access.
  DeviceBootManagerUnableToBoot ();
  if (mShowDiagnosticDetails && gST != NULL && gST->ConOut != NULL) {
    gST->ConOut->ClearScreen (gST->ConOut);
    Print (L"G973F UEFI DIAGNOSTIC 13: BDS REACHED\n");
    Print (L"No Windows installation or UFS/ACPI initialization.\n");
    Status = gBS->GetMemoryMap (&MapSize, NULL, &Key, &DescriptorSize, &Version);
    Print (L"Memory map metadata: %r, bytes %u, descriptor %u\n", Status, MapSize, DescriptorSize);
    Status = gBS->LocateHandleBuffer (ByProtocol, &gEfiBlockIoProtocolGuid, NULL, &Count, &Handles);
    if (Handles != NULL) FreePool (Handles);
    Print (L"BlockIO handles: %u (%r); no media read.\n", Count, Status);
    Print (L"Diagnostic evidence; no Windows boot yet.\n");
  }
  Status = gBS->LocateProtocol (&gEfiGraphicsOutputProtocolGuid, NULL, (VOID **)&Gop);
  if (!EFI_ERROR (Status) && Gop != NULL && Gop->Mode != NULL && Gop->Mode->Info != NULL && Gop->Mode->Info->HorizontalResolution >= 800 && Gop->Mode->Info->VerticalResolution >= 600) {
    // Visible independent GOP marker; avoid overwriting console top lines.
    AsciiPrintXY (16, Gop->Mode->Info->VerticalResolution / 2, &White, &Black, "G973F UEFI DIAGNOSTIC 13: BDS REACHED");
  }
  DEBUG ((EFI_D_ERROR, "G973F-DIAG115 BDS reached; no OS boot requested\n"));
  (VOID)G973fNextEvidenceReport (mNativeOptIn);
  G973fWaitForExplicitRecovery ();
  if (gST != NULL && gST->ConOut != NULL) Print (L"Recovery key unavailable or consumed; no retry.\n");
  G973fBigStatusRender();
  // No automatic reset route is verified; retain screen and idle, watchdog not modified.
  CpuDeadLoop ();

}

VOID
EFIAPI
PlatformBootManagerBdsEntry ()
{
  EFI_STATUS Status;

  // Setup Secure Boot
  Status = SetupSecureBoot ();
  ASSERT_EFI_ERROR (Status);

  // Update ACPI Tables
  UpdateAcpiTables ();

  // Execute Secondary BDS Entry
  DeviceBootManagerBdsEntry ();
}
