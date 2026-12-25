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
