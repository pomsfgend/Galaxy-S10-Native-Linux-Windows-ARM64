#include "G973fLinuxMenuBoot.h"
#include "G973fLinuxMenuBootProfile.h"
#include <Library/UefiBootManagerLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiRuntimeServicesTableLib.h>
#include <Library/DevicePathLib.h>
#include <Guid/GlobalVariable.h>
#include <Protocol/SimpleFileSystem.h>

STATIC CHAR16 Lower(CHAR16 C){return C>=L'A'&&C<=L'Z'?(CHAR16)(C+L'a'-L'A'):C;}
STATIC BOOLEAN ValidUkiPath(CONST CHAR16 *P,UINTN *Chars){
 STATIC CONST CHAR16 Prefix[]=L"\\EFI\\Linux\\";
 if(!P||!Chars)return FALSE;
 UINTN n=0;while(n<128&&P[n])n++;
 if(n==128||n<sizeof(Prefix)/sizeof(Prefix[0])+4)return FALSE;
 for(UINTN i=0;i<sizeof(Prefix)/sizeof(Prefix[0])-1;i++)if(Lower(P[i])!=Lower(Prefix[i]))return FALSE;
 // Only one filename in the standard Type 2 UKI namespace; no traversal.
 UINTN first=sizeof(Prefix)/sizeof(Prefix[0])-1;if(P[first]==L'.')return FALSE;
 for(UINTN i=first;i<n;i++){CHAR16 c=Lower(P[i]);if(!((c>=L'a'&&c<=L'z')||(c>=L'0'&&c<=L'9')||c==L'.'||c==L'-'||c==L'_'))return FALSE;}
 if(P[n-4]!=L'.'||Lower(P[n-3])!=L'e'||Lower(P[n-2])!=L'f'||Lower(P[n-1])!=L'i')return FALSE;
 *Chars=n+1;return TRUE;
}
STATIC BOOLEAN Match(EFI_BOOT_MANAGER_LOAD_OPTION *Option,EFI_HANDLE Esp,CONST CHAR16 *Path,UINTN Chars){
 EFI_DEVICE_PATH_PROTOCOL *Tail;EFI_HANDLE Found=NULL;
 if(!Option||Option->OptionType!=LoadOptionTypeBoot||!Option->FilePath||!IsDevicePathValid(Option->FilePath,0)||IsDevicePathMultiInstance(Option->FilePath))return FALSE;
 Tail=Option->FilePath;
 if(EFI_ERROR(gBS->LocateDevicePath(&gEfiSimpleFileSystemProtocolGuid,&Tail,&Found))||Found!=Esp||!Tail||
    DevicePathType(Tail)!=MEDIA_DEVICE_PATH||DevicePathSubType(Tail)!=MEDIA_FILEPATH_DP||
    DevicePathNodeLength(Tail)!=sizeof(EFI_DEVICE_PATH_PROTOCOL)+Chars*sizeof(CHAR16)||!IsDevicePathEnd(NextDevicePathNode(Tail)))return FALSE;
 CONST CHAR16 *Name=(CONST CHAR16*)((CONST UINT8*)Tail+sizeof(EFI_DEVICE_PATH_PROTOCOL));
 for(UINTN i=0;i<Chars;i++)if(Lower(Name[i])!=Lower(Path[i]))return FALSE;
 return TRUE;
}
STATIC EFI_STATUS OpenApprovedFile(EFI_HANDLE Esp,CONST CHAR16 *Path){
 EFI_SIMPLE_FILE_SYSTEM_PROTOCOL *Fs=NULL;EFI_FILE_PROTOCOL *Root=NULL,*File=NULL;
 EFI_STATUS S=gBS->HandleProtocol(Esp,&gEfiSimpleFileSystemProtocolGuid,(VOID**)&Fs);
 if(EFI_ERROR(S))return S;if(!Fs||!Fs->OpenVolume)return EFI_NOT_READY;
 S=Fs->OpenVolume(Fs,&Root);if(EFI_ERROR(S))return S;
 if(!Root||!Root->Close)return EFI_DEVICE_ERROR;
 if(!Root->Open){Root->Close(Root);return EFI_UNSUPPORTED;}
 S=Root->Open(Root,&File,(CHAR16*)Path,EFI_FILE_MODE_READ,0);
 if(!EFI_ERROR(S)){if(!File||!File->Close)S=EFI_DEVICE_ERROR;else S=File->Close(File);}
 EFI_STATUS C=Root->Close(Root);return EFI_ERROR(S)?S:C;
}
EFI_STATUS G973fBootSelectedLinux(BOOLEAN ExplicitSelected,CONST G973F_BOOT_VOLUME_ID *Ei,
 CONST G973F_BOOT_VOLUME_ID *Ri,CONST EFI_GUID *RootType,CONST CHAR16 *Path){
 EFI_HANDLE Esp=NULL,Root=NULL,Esp2=NULL,Root2=NULL;UINTN Chars=0,Size=1,Count=0;UINT8 Sb=0;
 EFI_BOOT_MANAGER_LOAD_OPTION *Options=NULL,*Selected=NULL;EFI_STATUS S;
 if(!ExplicitSelected)return EFI_ABORTED;
 if(!ValidUkiPath(Path,&Chars))return EFI_INVALID_PARAMETER;
 S=gRT->GetVariable(L"SecureBoot",&gEfiGlobalVariableGuid,NULL,&Size,&Sb);if(EFI_ERROR(S))return S;
 if(Size!=1||Sb!=1)return EFI_SECURITY_VIOLATION;
 S=G973fResolveNativeBootVolumes(Ei,Ri,RootType,&Esp,&Root);if(EFI_ERROR(S))return S;
 Options=EfiBootManagerGetLoadOptions(&Count,LoadOptionTypeBoot);if(!Options)return EFI_NOT_FOUND;
 S=EFI_NOT_FOUND;
 for(UINTN i=0;i<Count;i++)if(Match(&Options[i],Esp,Path,Chars)){
  if(Selected){S=EFI_COMPROMISED_DATA;goto Done;}Selected=&Options[i];
 }
 if(!Selected)goto Done;
 // This explicit Type 2 profile is self-contained; no command line injection.
 if(!(Selected->Attributes&LOAD_OPTION_ACTIVE)||Selected->OptionNumber>=LoadOptionNumberMax||Selected->OptionalDataSize){S=EFI_UNSUPPORTED;goto Done;}
 S=OpenApprovedFile(Esp,Path);if(EFI_ERROR(S))goto Done;
 S=G973fResolveNativeBootVolumes(Ei,Ri,RootType,&Esp2,&Root2);if(EFI_ERROR(S))goto Done;
 if(Esp2!=Esp||Root2!=Root){S=EFI_MEDIA_CHANGED;goto Done;}
 // Normal BDS verification and boot policy, no direct image launch and no
 // temporary unassigned option. Existing Boot#### only; no variable creation here.
 EfiBootManagerBoot(Selected);S=Selected->Status;
Done:
 {EFI_STATUS C=EfiBootManagerFreeLoadOptions(Options,Count);if(!EFI_ERROR(S)&&EFI_ERROR(C))S=C;}
 return S;
}
EFI_STATUS G973fLinuxMenuBoot(BOOLEAN ExplicitSelected){
 if(!ExplicitSelected)return EFI_ABORTED;
#if G973F_LINUX_PROFILE_READY
 return G973fBootSelectedLinux(TRUE,&mLinuxEspId,&mLinuxRootId,&mLinuxRootType,mLinuxUkiPath);
#else
 return EFI_NOT_READY;
#endif
}
