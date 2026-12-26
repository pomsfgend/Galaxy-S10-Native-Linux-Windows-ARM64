#include <Uefi.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiRuntimeServicesTableLib.h>
#include <Library/PrintLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/BaseMemoryLib.h>
#include "ru_menu.h"
#include <Protocol/GraphicsOutput.h>
#include <Guid/GlobalVariable.h>
#include <Protocol/G973fUsbPreflight.h>
#include "G973fSettingsMenu.h"
#include "G973fMenuKeyboard.h"
#include "G973fExternalBoot.h"

STATIC EFI_GRAPHICS_OUTPUT_PROTOCOL *mMenuGop;
STATIC ru_page mMenuPage;
STATIC UINT32 mCableState;
STATIC INT32 mSoc=-1,mCpu=-32768;
BOOLEAN G973fReportMsdResetSafe(VOID);
STATIC CONST CHAR16* CableText(VOID){
 switch(mCableState){
 case G973F_USB_ABSENT:return L"Кабель USB: не подключён\r\n";
 case G973F_USB_SINK:case G973F_USB_LEGACY:return L"Кабель USB: обнаружен ПК\r\n";
 case G973F_USB_FAULT:return L"Кабель USB: блокировка\r\n";
 default:return L"Кабель USB: состояние не определено\r\n";
 }
}
STATIC BOOLEAN PollCable(VOID){
 G973F_USB_PREFLIGHT_PROTOCOL*P=NULL;UINT32 State=G973F_USB_UNKNOWN;
 if(G973fReportMsdResetSafe()&&!EFI_ERROR(gBS->LocateProtocol(&gG973fUsbPreflightProtocolGuid,NULL,(VOID**)&P))&&P&&P->Revision>=3&&P->Quiescent&&P->Sample&&P->Quiescent(P)){
  if(EFI_ERROR(P->Sample(P,&State)))State=G973F_USB_UNKNOWN;
 }
 if(State==mCableState)return FALSE;mCableState=State;return TRUE;
}
STATIC BOOLEAN PollTelemetry(VOID){
 G973F_USB_PREFLIGHT_PROTOCOL*P=NULL;INT32 Soc=-1,Cpu=-32768;
 if(G973fReportMsdResetSafe()&&!EFI_ERROR(gBS->LocateProtocol(&gG973fUsbPreflightProtocolGuid,NULL,(VOID**)&P))&&P&&P->Revision>=4&&P->Quiescent&&P->Telemetry&&P->Quiescent(P)){
  if(EFI_ERROR(P->Telemetry(P,&Soc,&Cpu))){Soc=-1;Cpu=-32768;}
 }
 if(Soc<0||Soc>100)Soc=-1;
 if(Cpu< -40||Cpu>150)Cpu=-32768;
 BOOLEAN Changed=Soc!=mSoc||Cpu!=mCpu;mSoc=Soc;mCpu=Cpu;return Changed;
}
STATIC VOID BeginPage(VOID){
 ru_reset(&mMenuPage);(VOID)gST->ConOut->ClearScreen(gST->ConOut);
}
STATIC VOID PresentPage(VOID){
 EFI_GRAPHICS_OUTPUT_PROTOCOL*G=mMenuGop;UINT32 Background=RU_BACKGROUND;ru_layout Fit;
 if(!G||!G->Mode||!G->Mode->Info||!G->Blt)return;
 UINTN W=G->Mode->Info->HorizontalResolution,H=G->Mode->Info->VerticalResolution;
 if(!ru_fit(&mMenuPage,(unsigned)W,(unsigned)H,&Fit))return;
 UINTN MaxH=0;for(UINTN I=0;I<Fit.Count;I++)MaxH=MAX(MaxH,Fit.Rows[I].H);
 UINT32*Buf=AllocatePool(Fit.PanelW*MaxH*sizeof(*Buf));if(!Buf)return;
 EFI_STATUS Status=G->Blt(G,(EFI_GRAPHICS_OUTPUT_BLT_PIXEL*)&Background,EfiBltVideoFill,0,0,0,0,W,H,0);
 for(UINTN I=0;!EFI_ERROR(Status)&&I<Fit.Count;I++){
  CONST ru_row*R=&Fit.Rows[I];
  if(!ru_draw(&mMenuPage,&Fit,(unsigned)I,Buf,Fit.PanelW*R->H)){Status=EFI_DEVICE_ERROR;break;}
  Status=G->Blt(G,(EFI_GRAPHICS_OUTPUT_BLT_PIXEL*)Buf,EfiBltBufferToVideo,0,0,Fit.X,R->Y,Fit.PanelW,R->H,Fit.PanelW*sizeof(*Buf));
 }
 FreePool(Buf);
 if(EFI_ERROR(Status)){
  // Restore entire original Unicode textual menu; GOP failed after clear.
  (VOID)gST->ConOut->ClearScreen(gST->ConOut);
  for(UINTN I=0;I<mMenuPage.Count;I++){
   CHAR16 Text[RU_TEXT+2];CONST ru_line*L=&mMenuPage.Lines[I];
   for(UINTN J=0;J<L->Length;J++)Text[J]=(CHAR16)L->Text[J];
   Text[L->Length]=L'\r';Text[L->Length+1]=L'\n';Text[L->Length+2]=0;
   (VOID)gST->ConOut->SetAttribute(gST->ConOut,L->Selected?EFI_TEXT_ATTR(EFI_BLACK,EFI_LIGHTGRAY):EFI_TEXT_ATTR(EFI_LIGHTGRAY,EFI_BLACK));
   (VOID)gST->ConOut->OutputString(gST->ConOut,Text);
  }
 }
}
STATIC VOID Styled(IN CONST CHAR16 *Str,IN ru_style Style,IN BOOLEAN Selected){
 if(!gST||!gST->ConOut)return;
 (VOID)ru_add(&mMenuPage,(CONST uint16_t*)Str,Style,Selected);
 (VOID)gST->ConOut->SetAttribute(gST->ConOut,Selected?EFI_TEXT_ATTR(EFI_BLACK,EFI_LIGHTGRAY):EFI_TEXT_ATTR(EFI_LIGHTGRAY,EFI_BLACK));
 (VOID)gST->ConOut->OutputString(gST->ConOut,(CHAR16*)Str);
}
STATIC VOID Line(IN CONST CHAR16*Str,IN BOOLEAN Selected){Styled(Str,RU_BODY,Selected);}
STATIC VOID Item(IN CONST CHAR16*Str,IN BOOLEAN Selected){Styled(Str,RU_ITEM,Selected);}
STATIC VOID Title(IN CONST CHAR16*Str){Styled(Str,RU_TITLE,FALSE);}
STATIC VOID Sub(IN CONST CHAR16*Str){Styled(Str,RU_SUBTITLE,FALSE);}
STATIC VOID Footer(IN CONST CHAR16*Str){Styled(Str,RU_FOOTER,FALSE);}
STATIC INTN Flag(IN CHAR16 *Name){
 UINT8 Value=0;UINTN Size=sizeof(Value);
 if(!gRT||!gRT->GetVariable||EFI_ERROR(gRT->GetVariable(Name,&gEfiGlobalVariableGuid,NULL,&Size,&Value))||Size!=sizeof(Value)||Value>1)return -1;
 return (INTN)Value;
}
STATIC CONST CHAR16* FlagText(IN INTN Value){return Value==1?L"Вкл":Value==0?L"Выкл":L"Неизвестно";}
STATIC VOID RenderTelemetry(VOID){
 CHAR16 Battery[16],Cpu[20],Buffer[80];Sub(CableText());
 if(mSoc<0)UnicodeSPrint(Battery,sizeof(Battery),L"—");else UnicodeSPrint(Battery,sizeof(Battery),L"%d%%",mSoc);
 if(mCpu==-32768)UnicodeSPrint(Cpu,sizeof(Cpu),L"—");else UnicodeSPrint(Cpu,sizeof(Cpu),L"%d C",mCpu);
 UnicodeSPrint(Buffer,sizeof(Buffer),L"Заряд: %s  /  CPU: %s\r\n",Battery,Cpu);Sub(Buffer);
}
STATIC VOID Render(IN CONST sm_state *S,IN CONST EFI_STATUS *WindowsLastStatus,IN CONST EFI_STATUS *LinuxLastStatus,IN CONST EFI_STATUS *V9LastStatus){
 CHAR16 Buffer[120];
 BeginPage();
 Title(L"Настройки UEFI\r\n");
 Sub(L"Galaxy S10  /  SM-G973F\r\n");
 Sub(L"Текущий сеанс / без автовыхода\r\n");
 RenderTelemetry();
 if(S->screen==SM_INFO){
  Title(L"Сведения о системе\r\n");
  UnicodeSPrint(Buffer,sizeof(Buffer),L"Secure Boot: %s  /  Setup: %s\r\n",FlagText(Flag(L"SecureBoot")),FlagText(Flag(L"SetupMode")));Line(Buffer,FALSE);
  UnicodeSPrint(Buffer,sizeof(Buffer),L"UEFI: 0x%08x\r\n",gST->Hdr.Revision);Line(Buffer,FALSE);
  UnicodeSPrint(Buffer,sizeof(Buffer),L"Версия прошивки: 0x%08x\r\n",gST->FirmwareRevision);Line(Buffer,FALSE);
  Line(L"Экран и консоль доступны.\r\nПроверки RAM, ACPI и WinPE выполняются отдельно.\r\n",FALSE);
  Line(L"USB-хост, HDMI, UFS и работа без батареи пока не включены.\r\n",FALSE);
  Line(L"Нет изменения Secure Boot, прошивки или разделов.\r\n\r\n",FALSE);
  Footer(L"Enter или Esc: назад\r\n");PresentPage();return;
 }
 if(S->screen==SM_POWER_INFO){
  Title(L"Частоты CPU / GPU\r\n");
  Sub(L"Справочные данные Exynos9820, МГц\r\n");
  Line(L"CPU 0-3: 442-1950\r\nCPU 4-5: 507-2400\r\nCPU 6-7: 520-2080\r\n",FALSE);
  Line(L"Это не текущие частоты и не таблица OPP.\r\nGPU: таблица чипа не проверена.\r\n",FALSE);
  Line(L"Eco / Performance / Ultra: пока недоступны.\r\nНужны драйверы DVFS и термозащиты.\r\n",FALSE);
  Footer(L"Разгон и управление напряжением не включены.\r\nEnter или Esc: назад\r\n");PresentPage();return;
 }
 if(S->screen==SM_CONFIRM_RECOVERY||S->screen==SM_CONFIRM_NORMAL_REBOOT||S->screen==SM_CONFIRM_WINDOWS||S->screen==SM_CONFIRM_LINUX||S->screen==SM_CONFIRM_V9||S->screen==SM_CONFIRM_V9_SEMCO){
  Title(S->screen==SM_CONFIRM_V9_SEMCO?L"Запустить Linux v9: тест Wi-Fi Semco?\r\n":S->screen==SM_CONFIRM_V9?L"Запустить Linux v9 напрямую?\r\n":S->screen==SM_CONFIRM_LINUX?L"Запустить Arch Linux?\r\n":S->screen==SM_CONFIRM_WINDOWS?L"Запустить Windows 23H2?\r\n":S->screen==SM_CONFIRM_RECOVERY?L"Перейти в Recovery?\r\n":L"Перезагрузить устройство?\r\n");
  if(S->screen==SM_CONFIRM_WINDOWS)Line(L"Проверка GPT и BCD; затем штатный Boot Manager.\r\n",FALSE);
  Item(L"Отмена\r\n",!S->recovery_confirm);
  Item(S->screen==SM_CONFIRM_V9_SEMCO?L"Подтвердить Semco\r\n":S->screen==SM_CONFIRM_V9?L"Подтвердить Linux v9\r\n":S->screen==SM_CONFIRM_LINUX?L"Подтвердить Linux\r\n":S->screen==SM_CONFIRM_WINDOWS?L"Подтвердить Windows 23H2\r\n":S->screen==SM_CONFIRM_RECOVERY?L"Подтвердить Recovery\r\n":L"Подтвердить перезагрузку\r\n",S->recovery_confirm);
  Footer(L"Громкость: выбор. Power / Enter: подтвердить.\r\nEsc: отмена.\r\n");PresentPage();return;
 }
 Item(L"Диагностика UFS (чтение)\r\n",S->selected==SM_CONTINUE_LINE);
 UnicodeSPrint(Buffer,sizeof(Buffer),L"Текст диагностики: %s\r\n",S->details?L"Вкл":L"Выкл");Item(Buffer,S->selected==SM_DETAIL_LINE);
 Item(L"Сведения о системе\r\n",S->selected==SM_INFORMATION_LINE);
 Item(S->stock_boot_allowed?L"Arch Linux (ручной запуск)\r\n":L"Загрузка (недоступно)\r\n",S->selected==SM_BOOT_LINE);
 Item(L"Перейти в Recovery\r\n",S->selected==SM_RECOVERY_LINE);
 Item(L"Частоты CPU / GPU (справка)\r\n",S->selected==SM_POWER_LINE);
 Item(L"Внешние устройства\r\n",S->selected==SM_EXTERNAL_LINE);
 Item(L"Обычная перезагрузка\r\n",S->selected==SM_REBOOT_LINE);
 Item(L"Обычная диагностика\r\n",S->selected==SM_EXIT_LINE);
 Item(L"Windows 23H2 (ручной запуск)\r\n",S->selected==SM_WINDOWS_LINE);
 Item(S->stock_boot_allowed?L"Linux v9: DECON + сенсоры (EFI)\r\n":L"Linux v9 (недоступно)\r\n",S->selected==SM_V9_LINE);
 Item(S->stock_boot_allowed?L"Linux v9: Wi-Fi Semco (EFI, тест 1)\r\n":L"Wi-Fi Semco (недоступно)\r\n",S->selected==SM_V9_SEMCO_LINE);
 if(V9LastStatus){UnicodeSPrint(Buffer,sizeof(Buffer),L"Linux v9: возврат EFI %r\r\n",*V9LastStatus);Line(Buffer,FALSE);}
 if(LinuxLastStatus){UnicodeSPrint(Buffer,sizeof(Buffer),L"Linux: возврат EFI %r\r\n",*LinuxLastStatus);Line(Buffer,FALSE);}
 if(WindowsLastStatus){UnicodeSPrint(Buffer,sizeof(Buffer),L"Windows: возврат EFI %r\r\n",*WindowsLastStatus);Line(Buffer,FALSE);}
 Footer(L"\r\nГромкость вверх / вниз: выбор\r\nPower / Enter: открыть\r\nКлавиатура: стрелки, Enter, Esc\r\n");
 PresentPage();
}
STATIC VOID RenderExternal(IN CONST G973F_EXTERNAL_LIST *List,IN UINTN Selected,IN EFI_STATUS Last,IN BOOLEAN Refreshed){
 CHAR16 Buffer[128];BeginPage();Title(L"Внешние устройства\r\n");
 Sub(L"Только проверка загрузчика ARM64\r\n");RenderTelemetry();
 Item(L"Обновить список USB / SD\r\n",Selected==0);
 for(UINTN I=0;I<List->Count;I++){
  UnicodeSPrint(Buffer,sizeof(Buffer),L"%u. %.32s  %Lu байт\r\n",I+1,List->Entry[I].Label[0]?List->Entry[I].Label:L"Без метки",List->Entry[I].Capacity);
  Item(Buffer,Selected==I+1);
 }
 if(List->More)Line(L"Показаны первые восемь устройств.\r\n",FALSE);
 if(Refreshed){UnicodeSPrint(Buffer,sizeof(Buffer),L"Результат EFI: %r\r\n",Last);Line(Buffer,FALSE);}
 else Line(L"Обновите список для поиска устройств.\r\n",FALSE);
 Footer(L"Выбор проверяет загрузчик. Запуска, записи и установки нет.\r\nEsc: назад. Нужен работающий USB-хост.\r\n");PresentPage();
}
STATIC sm_key Translate(IN EFI_INPUT_KEY Key){
 if(Key.ScanCode==SCAN_UP)return SM_UP;
 if(Key.ScanCode==SCAN_DOWN)return SM_DOWN;
 if(Key.ScanCode==SCAN_ESC)return SM_ESCAPE;
 if(Key.UnicodeChar==CHAR_CARRIAGE_RETURN)return SM_ENTER;
 return SM_NO_KEY;
}
sm_action G973fSettingsMenu(IN BOOLEAN StockBootAllowed,OUT BOOLEAN *DetailedDiagnostics OPTIONAL,OUT BOOLEAN *NativeOptIn OPTIONAL,IN CONST EFI_STATUS *WindowsLastStatus OPTIONAL,IN CONST EFI_STATUS *LinuxLastStatus OPTIONAL,IN CONST EFI_STATUS *V9LastStatus OPTIONAL){
 if(NativeOptIn)*NativeOptIn=FALSE;
 EFI_STATUS Status;
 EFI_EVENT InputEvent,SampleTick=NULL,Events[2];UINTN EventCount=1;
 EFI_GRAPHICS_OUTPUT_PROTOCOL *Gop=NULL;
 G973F_MENU_INPUT Input;
 EFI_INPUT_KEY Key;UINTN Index;INT32 OldAttribute;UINTN Columns=0,Rows=0;
 sm_state State;
 G973F_EXTERNAL_LIST Devices={0};UINTN DeviceSelection=0;EFI_STATUS DeviceStatus=EFI_NOT_READY;BOOLEAN Refreshed=FALSE;
 if(!gST||!gBS||!gST->ConOut||!gST->ConOut->Mode||
 !gST->ConOut->OutputString||!gST->ConOut->SetAttribute||!gST->ConOut->ClearScreen||
 !gST->ConOut->QueryMode||!G973fMenuInputOpen(gST,&Input))
 return SM_CONTINUE;
 /* A silent headless panel is not permission to block the boot flow. An actual
  * external GOP/console may later meet this same check, but is not created here. */
 Status=gBS->HandleProtocol(gST->ConsoleOutHandle,&gEfiGraphicsOutputProtocolGuid,(VOID**)&Gop);
 if(EFI_ERROR(Status)||!Gop||!Gop->Mode||!Gop->Mode->Info)return SM_CONTINUE;
 Status=gST->ConOut->QueryMode(gST->ConOut,gST->ConOut->Mode->Mode,&Columns,&Rows);
 if(EFI_ERROR(Status)||Columns<64||Rows<20)return SM_CONTINUE;
 mMenuGop=Gop;
 sm_init(&State,StockBootAllowed!=FALSE);
 InputEvent=Input.Event;Events[0]=InputEvent;mCableState=G973F_USB_UNKNOWN;(VOID)PollCable();mSoc=-1;mCpu=-32768;(VOID)PollTelemetry();
 if(!EFI_ERROR(gBS->CreateEvent(EVT_TIMER,0,NULL,NULL,&SampleTick))){if(!EFI_ERROR(gBS->SetTimer(SampleTick,TimerPeriodic,5000000ULL))){Events[1]=SampleTick;EventCount=2;}else{gBS->CloseEvent(SampleTick);SampleTick=NULL;}}
 OldAttribute=gST->ConOut->Mode->Attribute;
 Render(&State,WindowsLastStatus,LinuxLastStatus,V9LastStatus);
 while(State.action==SM_RUNNING){
  Status=gBS->WaitForEvent(EventCount,Events,&Index);
  if(!EFI_ERROR(Status)&&Index==1){BOOLEAN Changed=PollCable();STATIC UINTN Tick; if(++Tick>=4){Tick=0;Changed=PollTelemetry()||Changed;}if(Changed){if(State.screen==SM_EXTERNAL_INFO)RenderExternal(&Devices,DeviceSelection,DeviceStatus,Refreshed);else Render(&State,WindowsLastStatus,LinuxLastStatus,V9LastStatus);}continue;}
  if(EFI_ERROR(Status)||Index!=0){gBS->Stall(100000);continue;} // visible menu remains, no implicit boot
  Status=G973fMenuInputRead(&Input,&Key);
  if(Status==EFI_NOT_READY)continue;
  if(EFI_ERROR(Status)){gBS->Stall(100000);continue;}
  sm_key K=Translate(Key);
  if(State.screen==SM_EXTERNAL_INFO&&K!=SM_ESCAPE){
   if(K==SM_UP)DeviceSelection=(DeviceSelection+Devices.Count)%(Devices.Count+1);
   if(K==SM_DOWN)DeviceSelection=(DeviceSelection+1)%(Devices.Count+1);
   if(K==SM_ENTER){
    if(DeviceSelection==0){DeviceStatus=G973fExternalRefresh(&Devices);Refreshed=TRUE;}
    else {DeviceStatus=G973fExternalValidate(&Devices.Entry[DeviceSelection-1]);Refreshed=TRUE;}
   }
   if(K!=SM_NO_KEY)RenderExternal(&Devices,DeviceSelection,DeviceStatus,Refreshed);
   continue;
  }
  if(sm_step(&State,K,0)&&State.action==SM_RUNNING){
   if(State.screen==SM_EXTERNAL_INFO){Devices.Count=0;Devices.More=FALSE;DeviceSelection=0;Refreshed=FALSE;RenderExternal(&Devices,0,EFI_NOT_READY,FALSE);}
   else Render(&State,WindowsLastStatus,LinuxLastStatus,V9LastStatus);
  }
 }
 (VOID)gST->ConOut->SetAttribute(gST->ConOut,OldAttribute);
 (VOID)gST->ConOut->ClearScreen(gST->ConOut);
 if(DetailedDiagnostics)*DetailedDiagnostics=State.details?TRUE:FALSE;
 if(NativeOptIn&&State.action==SM_CONTINUE&&State.selected==SM_CONTINUE_LINE)*NativeOptIn=TRUE;
 if(SampleTick){(VOID)gBS->SetTimer(SampleTick,TimerCancel,0);(VOID)gBS->CloseEvent(SampleTick);}
 mMenuGop=NULL;
 return State.action==SM_RUNNING?SM_CONTINUE:State.action;
}
