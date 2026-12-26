/* SPDX-License-Identifier: MIT
 * Offline observation contract only. Never linked to an operational miniport.
 * States describe synthetic provenance; cannot authorize hardware access. */
#ifndef WOA_PNP_LIFECYCLE_CONTRACT_H
#define WOA_PNP_LIFECYCLE_CONTRACT_H
#include <stdint.h>
#include <stdbool.h>
typedef enum { WOA_DETACHED, WOA_ENUMERATED, WOA_PLATFORM_READY, WOA_INITIALIZED, WOA_QUIESCED, WOA_STOPPED, WOA_REMOVED } woa_state;
typedef enum { WOA_ENUMERATE, WOA_PLATFORM_READY_EVENT, WOA_INITIALIZE_EVENT, WOA_IO_OBSERVED, WOA_QUIESCE_EVENT, WOA_STOP_EVENT, WOA_RESTART_EVENT, WOA_SURPRISE_REMOVE_EVENT } woa_event;
typedef enum { WOA_PASSIVE, WOA_INTERRUPT, WOA_OTHER } woa_context;
typedef struct {woa_state state;uint32_t epoch;} woa_observation;
typedef struct {woa_event event;woa_context context;uint32_t epoch;bool independentProviderProof;bool freshOsQueues;bool drained;bool noHardwareTouch;} woa_record;
/* Synthetic validator accepts one observation sequence. No output is a real
 * ownership token, no hardware control or I/O operation exists here. */
bool woa_observe(woa_observation *s, const woa_record *r);
#endif