// CompileFlags: /O1giy /Gz /Gy
/* OHCD pool.c: endpoint and transfer-descriptor pool of the OHCI driver.
   Hand decompiled from the 4134 XBE; names and layouts from the XDK 4361 debug
   library. The pool is carved out of one contiguous, page-locked allocation:
   the HCCA page, then the isochronous and regular endpoints, then the TDs.
   OHCD_fPoolInit is in the XPP init code; the object also keeps the out-of-line copy
   of ohcd.h's OHCD_PoolFreeTD. */
#include "segments.h"
#include "ohcd.h"

// Address: 0x001C2403
// Status: matching
// Symbol: _OHCD_PoolFreeTD@4

#pragma code_seg(".XPPCINIT")
// Address: 0x001BD345
// Status: matching
// Carves the pool out of one contiguous, locked allocation: the HCCA page, each isochronous
// endpoint with its buffers and its regular endpoint, the other endpoints, and as many TDs as
// fit. TDs beyond TDCount raise the quotas: half to bulk if it has one, the rest to control.
// A defect: with no room for a single TD, LastTD would be an uninitialized local.
extern "C" void __fastcall OHCD_fPoolInit(HCD_RESOURCE_REQUIREMENTS *pResourceRequirements)
{
    ULONG isochEndpointSize = pResourceRequirements->IsochMaxBuffers * sizeof(OHCI_TRANSFER_DESCRIPTOR) * 4 + sizeof(OHCD_ENDPOINT);
    ULONG poolSize;
    ULONG pageCount;
    ULONG poolMemory;
    ULONG poolEnd;
    ULONG index;
    ULONG transferDescriptorsCount;
    OHCD_TRANSFER_DESCRIPTOR *transferDescriptor;

    if (pResourceRequirements->EndpointCount < pResourceRequirements->IsochEndpointCount) {
        pResourceRequirements->EndpointCount = pResourceRequirements->IsochEndpointCount;
    }
    poolSize = pResourceRequirements->IsochEndpointCount * isochEndpointSize
             + (pResourceRequirements->TDCount + 8) * sizeof(OHCD_TRANSFER_DESCRIPTOR)
             + pResourceRequirements->EndpointCount * sizeof(OHCD_ENDPOINT);
    pageCount = (poolSize + 0xFFF) >> 12;
    if ((pageCount << 12) < poolSize + pageCount * 16) {
        pageCount++;
    }
    poolSize = pageCount << 12;

    poolMemory = (ULONG)MmAllocateContiguousMemory(poolSize);
    MmLockUnlockBufferPages((PVOID)poolMemory, poolSize, FALSE);
    OHCD_GlobalPool.VirtualToPhysical = poolMemory - MmGetPhysicalAddress((PVOID)poolMemory);
    memset((PVOID)poolMemory, 0, poolSize);
    poolEnd = poolMemory + poolSize;
    OHCD_GlobalPool.Hcca[0] = (OHCI_HCCA *)poolMemory;
    poolMemory += 0x100;

    index = 0;
    OHCD_GlobalPool.FreeEndpoints = NULL;
    OHCD_GlobalPool.IsochMaxBuffers = pResourceRequirements->IsochMaxBuffers;
    OHCD_GlobalPool.IsochFreeEndpoints = 0;
    for (; index < pResourceRequirements->IsochEndpointCount; index++) {
        *(PULONG_PTR)poolMemory = OHCD_GlobalPool.IsochFreeEndpoints;
        OHCD_GlobalPool.IsochFreeEndpoints = poolMemory;
        poolMemory += isochEndpointSize;
        ((OHCD_ENDPOINT *)poolMemory)->Next = OHCD_GlobalPool.FreeEndpoints;
        OHCD_GlobalPool.FreeEndpoints = (OHCD_ENDPOINT *)poolMemory;
        poolMemory += sizeof(OHCD_ENDPOINT);
    }
    for (; index < pResourceRequirements->EndpointCount; index++) {
        ((OHCD_ENDPOINT *)poolMemory)->Next = OHCD_GlobalPool.FreeEndpoints;
        OHCD_GlobalPool.FreeEndpoints = (OHCD_ENDPOINT *)poolMemory;
        poolMemory += sizeof(OHCD_ENDPOINT);
    }

    transferDescriptorsCount = 0;
    OHCD_GlobalPool.FreeTDs = NULL;
    OHCD_GlobalPool.FirstTD = (OHCD_TRANSFER_DESCRIPTOR *)poolMemory;
    while (poolMemory + sizeof(OHCD_TRANSFER_DESCRIPTOR) <= poolEnd) {
        transferDescriptor = (OHCD_TRANSFER_DESCRIPTOR *)poolMemory;
        transferDescriptor->PhysicalAddress = OHCD_PoolGetPhysicalAddress(transferDescriptor);
        OHCD_PoolFreeTD(transferDescriptor);
        poolMemory += sizeof(OHCD_TRANSFER_DESCRIPTOR);
        transferDescriptorsCount++;
    }
    OHCD_GlobalPool.LastTD = transferDescriptor;
    OHCD_GlobalPool.LostDoneHeadCount = 0;
    OHCD_GlobalPool.LostMinimumDoneListLength = 1000;
    OHCD_GlobalPool.ControlQuota = pResourceRequirements->ControlTDQuota;
    OHCD_GlobalPool.BulkQuota = pResourceRequirements->BulkTDQuota;
    if (transferDescriptorsCount > pResourceRequirements->TDCount) {
        UCHAR extra = (UCHAR)(transferDescriptorsCount - pResourceRequirements->TDCount);
        if (OHCD_GlobalPool.BulkQuota != 0) {
            UCHAR half = extra >> 1;
            OHCD_GlobalPool.BulkQuota += half;
            extra -= half;
        }
        OHCD_GlobalPool.ControlQuota += extra;
        pResourceRequirements->TDCount = transferDescriptorsCount;
    }
    OHCD_GlobalPool.ControlQuotaRemaining = OHCD_GlobalPool.ControlQuota;
    OHCD_GlobalPool.BulkQuotaRemaining = OHCD_GlobalPool.BulkQuota;
}
#pragma code_seg(".XPPCODE")
