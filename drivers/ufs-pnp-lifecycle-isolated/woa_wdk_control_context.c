/* SPDX-License-Identifier: MIT
 * WDK-header contract adapter only: no callbacks, driver entry, IO, or imports. */
#include <ntddk.h>
#include <storport.h>
#include "woa_pnp_lifecycle_contract.h"
_Static_assert(ScsiStopAdapter != ScsiRestartAdapter,"separate controls required");
_Static_assert(PASSIVE_LEVEL < DISPATCH_LEVEL,"IRQL ordering");
woa_context woa_expected_control_context(SCSI_ADAPTER_CONTROL_TYPE ctl) {
 switch(ctl) {
 case ScsiQuerySupportedControlTypes: return WOA_PASSIVE;
 case ScsiStopAdapter:
 case ScsiRestartAdapter: return WOA_INTERRUPT;
 default: return WOA_OTHER;
 }
}