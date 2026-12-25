#include "G973fLinuxMenuBoot.h"
#include <Library/UefiBootManagerLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiRuntimeServicesTableLib.h>
#include <Library/DevicePathLib.h>
#include <Guid/GlobalVariable.h>
#include <Protocol/SimpleFileSystem.h>
#include <assert.h>
#include <stdio.h>
#include <string.h>
EFI_BOOT_SERVICES B={0};EFI_RUNTIME_SERVICES R={0};EFI_BOOT_SERVICES *gBS=&B;EFI_RUNTIME_SERVICES *gRT=&R;
EFI_GUID gEfiSimpleFileSystemProtocolGuid,gEfiGlobalVariableGuid;
static int E,Rt,Other;
static CONST CHAR16 P[]=L"\\EFI\\Linux\\test.efi";
static struct {EFI_DEVICE_PATH_PROTOCOL Node;CHAR16 Name[sizeof(P)/sizeof(P[0])];EFI_DEVICE_PATH_PROTOCOL End;} D;
static EFI_BOOT_MANAGER_LOAD_OPTION Options[2];static UINTN Count=1,Resolves,Boots,Frees,Closes;static UINT8 Sb=1;
static BOOLEAN MissingRoot,Changed,WrongFound,MissingFile,Multi;
static EFI_SIMPLE_FILE_SYSTEM_PROTOCOL Fs;static EFI_FILE_PROTOCOL Root,File;
UINT8 EFIAPI DevicePathType(CONST VOID*p){return ((CONST EFI_DEVICE_PATH_PROTOCOL*)p)->Type;}
UINT8 EFIAPI DevicePathSubType(CONST VOID*p){return ((CONST EFI_DEVICE_PATH_PROTOCOL*)p)->SubType;}
UINTN EFIAPI DevicePathNodeLength(CONST VOID*p){const EFI_DEVICE_PATH_PROTOCOL*d=p;return d->Length[0]|((UINTN)d->Length[1]<<8);}
EFI_DEVICE_PATH_PROTOCOL *EFIAPI NextDevicePathNode(CONST VOID*p){return (EFI_DEVICE_PATH_PROTOCOL*)((UINT8*)p+DevicePathNodeLength(p));}
BOOLEAN EFIAPI IsDevicePathEnd(CONST VOID*p){return DevicePathType(p)==END_DEVICE_PATH_TYPE&&DevicePathSubType(p)==END_ENTIRE_DEVICE_PATH_SUBTYPE;}
BOOLEAN EFIAPI IsDevicePathValid(CONST EFI_DEVICE_PATH_PROTOCOL*p,UINTN n){(VOID)n;return p!=NULL;}
BOOLEAN EFIAPI IsDevicePathMultiInstance(CONST EFI_DEVICE_PATH_PROTOCOL*p){(VOID)p;return Multi;}
EFI_STATUS G973fResolveNativeBootVolumes(CONST G973F_BOOT_VOLUME_ID *ei,CONST G973F_BOOT_VOLUME_ID *ri,CONST EFI_GUID *type,EFI_HANDLE *e,EFI_HANDLE *r){assert(ei&&ri&&type);Resolves++;if(MissingRoot)return EFI_NOT_FOUND;*e=Changed&&Resolves==2?&Other:&E;*r=&Rt;return EFI_SUCCESS;}
static EFI_STATUS EFIAPI Var(CHAR16*n,EFI_GUID*g,UINT32*a,UINTN*s,VOID*d){(VOID)n;(VOID)a;assert(g==&gEfiGlobalVariableGuid&&*s==1);*(UINT8*)d=Sb;return EFI_SUCCESS;}
static EFI_STATUS EFIAPI Locate(EFI_GUID*g,EFI_DEVICE_PATH_PROTOCOL **d,EFI_HANDLE*h){assert(g==&gEfiSimpleFileSystemProtocolGuid&&*d==&D.Node);*h=WrongFound?&Other:&E;return EFI_SUCCESS;}
static EFI_STATUS EFIAPI Handle(EFI_HANDLE h,EFI_GUID*g,VOID**out){assert(h==&E&&g==&gEfiSimpleFileSystemProtocolGuid);*out=&Fs;return EFI_SUCCESS;}
static EFI_STATUS EFIAPI Close(EFI_FILE_PROTOCOL*f){assert(f==&Root||f==&File);Closes++;return EFI_SUCCESS;}
static EFI_STATUS EFIAPI Open(EFI_FILE_PROTOCOL*r,EFI_FILE_PROTOCOL**f,CHAR16*name,UINT64 m,UINT64 a){assert(r==&Root&&m==EFI_FILE_MODE_READ&&a==0&&!memcmp(name,P,sizeof(P)));if(MissingFile)return EFI_NOT_FOUND;*f=&File;return EFI_SUCCESS;}
static EFI_STATUS EFIAPI OpenVolume(EFI_SIMPLE_FILE_SYSTEM_PROTOCOL*f,EFI_FILE_PROTOCOL**r){assert(f==&Fs);*r=&Root;return EFI_SUCCESS;}
EFI_BOOT_MANAGER_LOAD_OPTION *EFIAPI EfiBootManagerGetLoadOptions(UINTN*n,EFI_BOOT_MANAGER_LOAD_OPTION_TYPE t){assert(t==LoadOptionTypeBoot);*n=Count;return Count?Options:NULL;}
EFI_STATUS EFIAPI EfiBootManagerFreeLoadOptions(EFI_BOOT_MANAGER_LOAD_OPTION *o,UINTN n){assert(o==Options&&n==Count);Frees++;return EFI_SUCCESS;}
VOID EFIAPI EfiBootManagerBoot(EFI_BOOT_MANAGER_LOAD_OPTION *o){assert(o==&Options[0]);Boots++;o->Status=EFI_DEVICE_ERROR;}
static EFI_STATUS run(CONST G973F_BOOT_VOLUME_ID *e,CONST G973F_BOOT_VOLUME_ID *r,CONST EFI_GUID*t){Resolves=0;return G973fBootSelectedLinux(TRUE,e,r,t,P);}
int main(void){
 B.HandleProtocol=Handle;B.LocateDevicePath=Locate;R.GetVariable=Var;Root.Open=Open;Root.Close=Close;File.Close=Close;Fs.OpenVolume=OpenVolume;
 D.Node=(EFI_DEVICE_PATH_PROTOCOL){MEDIA_DEVICE_PATH,MEDIA_FILEPATH_DP,{sizeof(P)+4,0}};memcpy(D.Name,P,sizeof(P));D.End=(EFI_DEVICE_PATH_PROTOCOL){END_DEVICE_PATH_TYPE,END_ENTIRE_DEVICE_PATH_SUBTYPE,{4,0}};
 Options[0].OptionNumber=7;Options[0].OptionType=LoadOptionTypeBoot;Options[0].Attributes=LOAD_OPTION_ACTIVE;Options[0].FilePath=&D.Node;Options[1]=Options[0];
 CONST G973F_BOOT_VOLUME_ID e={0},r={0};CONST EFI_GUID type={0};
 assert(G973fLinuxMenuBoot(TRUE)==EFI_NOT_READY&&Boots==0);
 assert(G973fBootSelectedLinux(FALSE,&e,&r,&type,P)==EFI_ABORTED&&Boots==0);
 assert(G973fBootSelectedLinux(TRUE,&e,&r,&type,L"\\EFI\\Microsoft\\Boot\\bootmgfw.efi")==EFI_INVALID_PARAMETER);
 assert(G973fBootSelectedLinux(TRUE,&e,&r,&type,L"\\EFI\\Linux\\..\\x.efi")==EFI_INVALID_PARAMETER);
 Sb=0;assert(run(&e,&r,&type)==EFI_SECURITY_VIOLATION);Sb=1;
 MissingRoot=TRUE;assert(run(&e,&r,&type)==EFI_NOT_FOUND);MissingRoot=FALSE;
 Count=0;assert(run(&e,&r,&type)==EFI_NOT_FOUND);Count=1;
 Count=2;assert(run(&e,&r,&type)==EFI_COMPROMISED_DATA);Count=1;
 Options[0].Attributes=0;assert(run(&e,&r,&type)==EFI_UNSUPPORTED);Options[0].Attributes=LOAD_OPTION_ACTIVE;
 Options[0].OptionalDataSize=2;assert(run(&e,&r,&type)==EFI_UNSUPPORTED);Options[0].OptionalDataSize=0;
 Options[0].OptionNumber=LoadOptionNumberUnassigned;assert(run(&e,&r,&type)==EFI_UNSUPPORTED);Options[0].OptionNumber=7;
 WrongFound=TRUE;assert(run(&e,&r,&type)==EFI_NOT_FOUND);WrongFound=FALSE;
 Multi=TRUE;assert(run(&e,&r,&type)==EFI_NOT_FOUND);Multi=FALSE;
 MissingFile=TRUE;assert(run(&e,&r,&type)==EFI_NOT_FOUND);MissingFile=FALSE;
 Changed=TRUE;assert(run(&e,&r,&type)==EFI_MEDIA_CHANGED);Changed=FALSE;
 assert(Boots==0);assert(run(&e,&r,&type)==EFI_DEVICE_ERROR&&Boots==1&&Resolves==2);
 puts("PASS: explicit Linux existing UKI option, default inactive, path namespace/traversal, policy, duplicate/absent/inactive/optional/unassigned options, root/file/identity changes, one normal BDS mock");return 0;
}
