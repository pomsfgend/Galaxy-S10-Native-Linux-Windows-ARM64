/* SPDX-License-Identifier: MIT */
#include "woa_pnp_lifecycle_contract.h"
bool woa_observe(woa_observation *s,const woa_record *r) {
 if (!s || !r || s->state==WOA_REMOVED) return false;
 switch(r->event) {
 case WOA_ENUMERATE:
  if(s->state!=WOA_DETACHED || r->context!=WOA_PASSIVE || r->epoch==0) return false;
  s->epoch=r->epoch; s->state=WOA_ENUMERATED; return true;
 case WOA_PLATFORM_READY_EVENT:
  if(s->state!=WOA_ENUMERATED || r->epoch!=s->epoch || r->context!=WOA_PASSIVE || !r->independentProviderProof) return false;
  s->state=WOA_PLATFORM_READY; return true;
 case WOA_INITIALIZE_EVENT:
  if(s->state!=WOA_PLATFORM_READY || r->epoch!=s->epoch || r->context!=WOA_PASSIVE || !r->independentProviderProof || !r->freshOsQueues) return false;
  s->state=WOA_INITIALIZED; return true;
 case WOA_IO_OBSERVED:
  return s->state==WOA_INITIALIZED && r->epoch==s->epoch && r->independentProviderProof && r->freshOsQueues;
 case WOA_QUIESCE_EVENT:
  if(s->state!=WOA_INITIALIZED || r->epoch!=s->epoch || r->context!=WOA_PASSIVE || !r->drained) return false;
  s->state=WOA_QUIESCED; return true;
 case WOA_STOP_EVENT:
  if(s->state!=WOA_QUIESCED || r->epoch!=s->epoch || r->context!=WOA_INTERRUPT || !r->drained || !r->noHardwareTouch) return false;
  s->state=WOA_STOPPED; return true;
 case WOA_RESTART_EVENT:
  if(s->state!=WOA_STOPPED || r->context!=WOA_INTERRUPT || !r->noHardwareTouch || r->epoch<=s->epoch) return false;
  s->epoch=r->epoch; s->state=WOA_ENUMERATED; return true;
 case WOA_SURPRISE_REMOVE_EVENT:
  if(r->epoch!=s->epoch || s->state==WOA_DETACHED || !r->noHardwareTouch) return false;
  s->state=WOA_REMOVED; return true;
 default:return false;
 }
}