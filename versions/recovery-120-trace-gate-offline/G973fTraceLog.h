#ifndef G973F_TRACE_LOG_H
#define G973F_TRACE_LOG_H
#include <Uefi.h>
VOID G973fTraceBegin(IN UINT64 CandidateToken);
VOID G973fTraceEvent(IN UINT16 Tag,IN UINT8 Phase,IN UINT64 Status,IN UINT32 A,IN UINT32 B);
BOOLEAN G973fTraceSnapshot(OUT CONST UINT8 **Data,OUT UINTN *Size,OUT UINT64 *Token);
#endif
