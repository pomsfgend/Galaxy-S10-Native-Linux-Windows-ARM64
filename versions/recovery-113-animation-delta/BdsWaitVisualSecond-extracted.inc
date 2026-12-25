STATIC EFI_STATUS BdsWaitVisualSecond(IN EFI_EVENT HotkeyTriggered,IN UINT16 TimeoutRemain)
{
  EFI_EVENT Deadline = NULL, Visual = NULL, WaitList[3];
  UINTN Index, Count = 0, Ticks = 0, DeadlineIndex, VisualIndex;
  EFI_STATUS Status;
  Status = gBS->CreateEvent(EVT_TIMER,0,NULL,NULL,&Deadline);
  if (EFI_ERROR(Status)) goto Fallback;
  Status = gBS->CreateEvent(EVT_TIMER,0,NULL,NULL,&Visual);
  if (EFI_ERROR(Status)) goto Fallback;
  Status = gBS->SetTimer(Deadline,TimerRelative,EFI_TIMER_PERIOD_SECONDS(1));
  if (EFI_ERROR(Status)) goto Fallback;
  Status = gBS->SetTimer(Visual,TimerPeriodic,3333333ULL);
  if (EFI_ERROR(Status)) goto Fallback;
  if (HotkeyTriggered != NULL) WaitList[Count++] = HotkeyTriggered;
  DeadlineIndex = Count; WaitList[Count++] = Deadline;
  VisualIndex = Count; WaitList[Count++] = Visual;
  // Original initial callback / input polling occurs within the same deadline.
  PlatformBootManagerWaitCallback(TimeoutRemain);
  BdsReadKeys();
  for (;;) {
    Status = gBS->WaitForEvent(Count,WaitList,&Index);
    if (EFI_ERROR(Status)) { PlatformBootManagerWaitCallback(0); break; }
    if (Index == DeadlineIndex) { Status = EFI_TIMEOUT; break; }
    if (HotkeyTriggered != NULL && Index == 0) { Status = EFI_SUCCESS; break; }
    if (Index == VisualIndex && Ticks < 2) {
      ++Ticks;
      PlatformBootManagerWaitCallback(TimeoutRemain);
    }
  }
  gBS->CloseEvent(Visual); gBS->CloseEvent(Deadline);
  return Status;
Fallback:
  if (Visual != NULL) gBS->CloseEvent(Visual);
  if (Deadline != NULL) gBS->CloseEvent(Deadline);
  // Visual resource failure: disable playback, retain original wait semantics.
  PlatformBootManagerWaitCallback(0);
  PlatformBootManagerWaitCallback(TimeoutRemain);
  BdsReadKeys();
  if (HotkeyTriggered != NULL) return BdsWaitForSingleEvent(HotkeyTriggered,EFI_TIMER_PERIOD_SECONDS(1));
  gBS->Stall(1000000);
  return EFI_TIMEOUT;
}
