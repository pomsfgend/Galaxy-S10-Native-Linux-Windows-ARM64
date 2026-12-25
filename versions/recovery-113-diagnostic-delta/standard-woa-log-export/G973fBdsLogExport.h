#ifndef G973F_BDS_LOG_EXPORT_H
#define G973F_BDS_LOG_EXPORT_H
#include <Uefi.h>
typedef struct { EFI_GUID PartitionId; EFI_GUID PartitionType; EFI_LBA First,Last; UINT32 Number; } G973F_LOG_PROFILE;
/* Caller is normal BDS diagnostic path, before USB report. No fatal handler. */
EFI_STATUS G973fExportBdsLog(CONST G973F_LOG_PROFILE *Profile,CONST CHAR8 *Report,UINTN ReportSize,
                             CONST UINT8 *Trace,UINTN TraceSize,UINT64 Token);
EFI_STATUS G973fPersistCurrentBdsReport(CONST CHAR8 *Report,UINTN ReportSize);
#endif
