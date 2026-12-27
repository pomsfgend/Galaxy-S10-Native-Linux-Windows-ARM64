#include <assert.h>
#include <stddef.h>
#include <stdio.h>
typedef int EFI_STATUS;
#define EFI_SUCCESS 0
#define EFI_DEVICE_ERROR 7
#define EFI_D_WARN 0
#define EFI_D_ERROR 0
#define DEBUG(x) ((void)0)
#define OCS_SUCCESS 0
#define UPIU_TRANSACTION_RESPONSE 0x21
#define SCSI_STATUS_GOOD 0
struct UfsUtrd {unsigned dw[3];}; struct UfsUpiuHeader {unsigned Type,Tag,Status,Response;}; struct UfsUpiu {struct UfsUpiuHeader Header;}; struct UfsCmdDesc {struct UfsUpiu ResponseUpiu;}; struct ScsiCommand {unsigned Status,Cdb[16];}; struct UfsHost {struct UfsUtrd *UtrdAddr;struct UfsCmdDesc *CmdDescAddr;struct ScsiCommand *ScsiCmd;};
EFI_STATUS
UfsUtpCheckResult (struct UfsHost *Ufs)
{
  struct UfsUtrd *utrd = Ufs->UtrdAddr;
  struct UfsUpiu *resp = &Ufs->CmdDescAddr->ResponseUpiu;
  struct UfsUpiuHeader *hdr = &resp->Header;

  if (utrd->dw[2] != OCS_SUCCESS)
  {
    // Only warn even if it's technically not SUCCESS, NOP throws OCS 01 but UFS works as normal.
    DEBUG ((EFI_D_WARN, "UFS OCS=0x%02x response=0x%02x type=0x%02x\n", utrd->dw[2], hdr->Response, hdr->Type));
  
    return (Ufs->ScsiCmd != NULL || hdr->Response != 0) ? EFI_DEVICE_ERROR : EFI_SUCCESS;
  }

  if (Ufs->ScsiCmd) {
    // Existing command writer uses slot/tag zero. Only trust a matching
    // response after OCS success; query/NOP handling remains unchanged.
    if (hdr->Type != UPIU_TRANSACTION_RESPONSE || hdr->Tag != 0)
      return EFI_DEVICE_ERROR;
    Ufs->ScsiCmd->Status = hdr->Status;
  }
  if (hdr->Response != 0) return EFI_DEVICE_ERROR;

  /* OCS is good, but also check SCSI status for COMMAND UPIUs */
  if (Ufs->ScsiCmd && hdr->Status != SCSI_STATUS_GOOD)
  {
    DEBUG ((EFI_D_ERROR, "UFS SCSI CHECK CONDITION status=0x%02x cdb0=0x%02x\n", hdr->Status, Ufs->ScsiCmd->Cdb[0]));
    return EFI_DEVICE_ERROR;
  }

  return EFI_SUCCESS;
}
int main(void){struct UfsUtrd tr={{0,0,0}};struct UfsCmdDesc desc={{{0x21,0,0,0}}};struct ScsiCommand cmd={55,{0}};struct UfsHost h={&tr,&desc,&cmd};assert(UfsUtpCheckResult(&h)==0&&cmd.Status==0);cmd.Status=55;tr.dw[2]=1;assert(UfsUtpCheckResult(&h)==7&&cmd.Status==55);tr.dw[2]=0;desc.ResponseUpiu.Header.Type=0x20;assert(UfsUtpCheckResult(&h)==7&&cmd.Status==55);desc.ResponseUpiu.Header.Type=0x21;desc.ResponseUpiu.Header.Tag=1;assert(UfsUtpCheckResult(&h)==7&&cmd.Status==55);desc.ResponseUpiu.Header.Tag=0;desc.ResponseUpiu.Header.Status=2;assert(UfsUtpCheckResult(&h)==7&&cmd.Status==2);desc.ResponseUpiu.Header.Status=0;desc.ResponseUpiu.Header.Response=1;assert(UfsUtpCheckResult(&h)==7);h.ScsiCmd=NULL;desc.ResponseUpiu.Header.Response=0;tr.dw[2]=1;assert(UfsUtpCheckResult(&h)==0);puts("7 actual response identity/status cases PASS");}