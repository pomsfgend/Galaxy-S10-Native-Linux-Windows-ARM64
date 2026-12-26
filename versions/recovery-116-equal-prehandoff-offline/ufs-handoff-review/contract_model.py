"""Pure data validator. No IO, UEFI protocol, hardware/memory access or driver entry."""
from dataclasses import dataclass
from enum import Enum
class Phase(Enum):
    FIRMWARE_ACTIVE=1
    FIRMWARE_QUIESCENT=2
    OS_DISCOVERY=3
    OS_ACTIVE=4
    RELEASED=5
@dataclass(frozen=True)
class Region:
    # Logical identifiers only: supplied to model by independent normal assignment.
    identity:str
    size:int
    reserved:bool
@dataclass(frozen=True)
class Facts:
    epoch:int
    phase:Phase
    assigned_resources:tuple[str,...]
    firmware_regions:tuple[Region,...]
    queue_drained:bool
    dma_stopped:bool
    firmware_released:bool
    os_queues_fresh:bool
    owner_verified:bool
    resource_provider_verified:bool
def validate(f:Facts, expected_resources:tuple[str,...], expected_epoch:int):
    if f.epoch!=expected_epoch or f.epoch<=0: return False
    if not expected_resources or len(set(expected_resources))!=len(expected_resources): return False
    if len(set(f.assigned_resources))!=len(f.assigned_resources): return False
    if set(f.assigned_resources)!=set(expected_resources): return False
    if not f.resource_provider_verified: return False
    ids=[r.identity for r in f.firmware_regions]
    if len(ids)!=len(set(ids)) or any(not r.identity or r.size<=0 or not r.reserved for r in f.firmware_regions): return False
    if f.phase==Phase.FIRMWARE_ACTIVE:
        return bool(f.firmware_regions) and not f.firmware_released and not f.os_queues_fresh
    if f.phase==Phase.FIRMWARE_QUIESCENT:
        return bool(f.firmware_regions) and f.queue_drained and f.dma_stopped and not f.firmware_released and not f.os_queues_fresh
    if f.phase==Phase.OS_DISCOVERY:
        return f.queue_drained and f.dma_stopped and f.firmware_released and not f.firmware_regions and not f.os_queues_fresh
    if f.phase==Phase.OS_ACTIVE:
        return f.queue_drained and f.dma_stopped and f.firmware_released and not f.firmware_regions and f.os_queues_fresh and f.owner_verified
    if f.phase==Phase.RELEASED:
        return f.queue_drained and f.dma_stopped and f.firmware_released and not f.firmware_regions and not f.os_queues_fresh
    return False
