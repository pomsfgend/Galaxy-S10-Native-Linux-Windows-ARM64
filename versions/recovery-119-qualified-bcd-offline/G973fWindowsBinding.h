#ifndef G973F_WINDOWS_BINDING_H
#define G973F_WINDOWS_BINDING_H
#include <Uefi.h>
#include <Protocol/BlockIo.h>
EFI_STATUS G973fVerifyPlannedDisk(IN EFI_BLOCK_IO_PROTOCOL *Io);
EFI_STATUS G973fVerifyBoundWindowsEsp(IN EFI_HANDLE Esp);
#endif
