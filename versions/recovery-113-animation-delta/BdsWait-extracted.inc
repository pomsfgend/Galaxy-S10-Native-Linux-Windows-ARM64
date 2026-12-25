VOID
BdsWait (
  IN EFI_EVENT  HotkeyTriggered
  )
{
  EFI_STATUS  Status;
  UINT16      TimeoutRemain;

  DEBUG ((DEBUG_INFO, "[Bds]BdsWait ...Zzzzzzzzzzzz...\n"));

  TimeoutRemain = PcdGet16 (PcdPlatformBootTimeOut);
  while (TimeoutRemain != 0) {
    DEBUG ((DEBUG_INFO, "[Bds]BdsWait(%d)..Zzzz...\n", (UINTN)TimeoutRemain));
    Status = BdsWaitVisualSecond (HotkeyTriggered, TimeoutRemain);
    if (!EFI_ERROR (Status)) {
      // Early input: release visual session before existing hotkey processing.
      PlatformBootManagerWaitCallback (0);
      break;
    }

    //
    // 0xffff means waiting forever
    // BDS with no hotkey provided and 0xffff as timeout will "hang" in the loop
    //
    if (TimeoutRemain != 0xffff) {
      TimeoutRemain--;
    }
  }

  //
  // If the platform configured a nonzero and finite time-out, and we have
  // actually reached that, report 100% completion to the platform.
  //
  // Note that the (TimeoutRemain == 0) condition excludes
  // PcdPlatformBootTimeOut=0xFFFF, and that's deliberate.
  //
  if ((PcdGet16 (PcdPlatformBootTimeOut) != 0) && (TimeoutRemain == 0)) {
    PlatformBootManagerWaitCallback (0);
  }

  DEBUG ((DEBUG_INFO, "[Bds]Exit the waiting!\n"));
}
