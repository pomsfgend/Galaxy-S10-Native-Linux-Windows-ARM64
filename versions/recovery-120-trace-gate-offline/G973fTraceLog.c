#include "G973fTraceLog.h"
#include "bounded_trace_ring.h"
#include <Library/ArmLib.h>
STATIC g973f_trace_ring mTrace;
STATIC UINT8 mSerialized[G973F_TRACE_MAX_FILE];
VOID G973fTraceBegin(IN UINT64 CandidateToken){UINT64 Token=CandidateToken^ArmReadCntPct();if(!Token)Token=CandidateToken;g973f_trace_init(&mTrace,Token);}
VOID G973fTraceEvent(IN UINT16 Tag,IN UINT8 Phase,IN UINT64 Status,IN UINT32 A,IN UINT32 B){(VOID)g973f_trace_push(&mTrace,Tag,Phase,0,ArmReadCntPct(),Status,A,B);ArmDataSynchronizationBarrier();}
BOOLEAN G973fTraceSnapshot(OUT CONST UINT8 **Data,OUT UINTN *Size,OUT UINT64 *Token){size_t N=0;if(!Data||!Size||!Token)return FALSE;*Data=NULL;*Size=0;*Token=0;if(!g973f_trace_serialize(&mTrace,mSerialized,sizeof(mSerialized),&N)||!g973f_trace_validate(mSerialized,N,mTrace.boot_token))return FALSE;*Data=mSerialized;*Size=N;*Token=mTrace.boot_token;return TRUE;}
