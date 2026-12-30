// CompileFlags: /O1giy /Gz /Gy
/* The isochronous endpoints and their transfer descriptors, one for each buffer a
   caller may have attached. An endpoint and its ring of descriptors are one block of
   the pool, the descriptors first. */
#include "segments.h"
#include "ohcd.h"

/* OHCI's isochronous transfer descriptor */
typedef struct _OHCI_ISOCHRONOUS_TRANSFER_DESCRIPTOR {
	ULONG StartingFrame : 16;
	ULONG Format : 1;
	ULONG FutureSoftwareUse : 4;
	ULONG DelayInterrupt : 3;
	ULONG FrameCount : 3;           /* one less than the number of frames */
	ULONG FutureSoftwareUse2 : 1;
	ULONG ConditionCode : 4;
	ULONG BufferPage0;
	ULONG NextTD;
	ULONG BufferEnd;
	USHORT Offset_PSW[8];           /* a packet's status once it is done */
} OHCI_ISOCHRONOUS_TRANSFER_DESCRIPTOR;

typedef struct _OHCD_ISOCH_TRANSFER_DESCRIPTOR {
	OHCI_ISOCHRONOUS_TRANSFER_DESCRIPTOR IsochTransferDescriptor;
	struct _OHCD_ISOCH_ENDPOINT *Endpoint;
	PFNUSBD_ISOCH_TRANSFER_COMPLETE TransferComplete;
	PVOID Context;
	UCHAR TdIndex;
	UCHAR TdIndexPrev;
	USHORT Pad;
	USHORT Offsets[8];              /* what a circular buffer is sent with again */
} OHCD_ISOCH_TRANSFER_DESCRIPTOR, *POHCD_ISOCH_TRANSFER_DESCRIPTOR;

/* Begins as OHCD_ENDPOINT does, for the schedule. */
typedef struct _OHCD_ISOCH_ENDPOINT {
	OHCI_ENDPOINT_DESCRIPTOR HcEndpointDescriptor;
	UCHAR Flags;
	UCHAR EndpointType;
	UCHAR ScheduleIndex;
	UCHAR PollingInterval;
	ULONG PhysicalAddress;
	OHCD_ENDPOINT *Next;
	ULONG PauseFrame;
	UCHAR PendingPauseCount;
	UCHAR Padding;
	USHORT Bandwidth;
	UCHAR MaxAttachedBuffers;
	UCHAR AttachedBuffers;
	UCHAR NextFreeTD;
	UCHAR Alignment;
	ULONG NextUnusedFrame;
	OHCD_ISOCH_TRANSFER_DESCRIPTOR *TransferDescriptors;
} OHCD_ISOCH_ENDPOINT, *POHCD_ISOCH_ENDPOINT;

/* the first is also the flag of the request that opens the endpoint */
#define OHCD_ISOCH_FLAG_CIRCULAR        0x01
#define OHCD_ISOCH_FLAG_STARTED         0x02
#define OHCD_ISOCH_FLAG_STOPPED         0x04

#define USBD_START_ISOCH_TRANSFER_ASAP  0x01

#define ENDPOINT_TYPE_ISOCHRONOUS       1
#define OHCI_DIRECTION_OUT              1
#define OHCI_DIRECTION_IN               2
#define OHCI_PSW_NOT_ACCESSED           0xE000
#define OHCI_PAGE_MASK                  0xFFFFF000
#define MAXIMUM_START_FRAMES_AHEAD      1024
#define ONE_MILLISECOND                 (-10000)

// Address: 0x001C2F5E
// Status: matching
// Symbol: _OHCD_IsochPoolAllocateEndpoint@0
/* ohcd.h's inline function, which the compiler emits here for the call below */

// Address: 0x001C2F70
// Status: matching
extern "C" LONG __fastcall OHCD_fIsochOpenEndpoint(OHCD_DEVICE_EXTENSION *DeviceExtension, URB *Urb)
{
	ULONG maxBuffers = OHCD_IsochPoolGetMaxBuffers();
	ULONG_PTR memory;
	POHCD_ISOCH_TRANSFER_DESCRIPTOR transferDescriptors;
	POHCD_ISOCH_ENDPOINT endpoint;
	USBD_STATUS status;
	ULONG physicalAddress;
	UCHAR i;
	KIRQL oldIrql;

	memory = OHCD_IsochPoolAllocateEndpoint();
	if (memory == 0) {
		status = USBD_STATUS_NO_MEMORY;
	} else {
		memset((PVOID)memory, 0, maxBuffers * sizeof(OHCD_ISOCH_TRANSFER_DESCRIPTOR) + sizeof(OHCD_ISOCH_ENDPOINT));
		transferDescriptors = (POHCD_ISOCH_TRANSFER_DESCRIPTOR)memory;
		endpoint = (POHCD_ISOCH_ENDPOINT)(transferDescriptors + maxBuffers);
		endpoint->TransferDescriptors = transferDescriptors;
		endpoint->PhysicalAddress = OHCD_PoolGetPhysicalAddress(endpoint);
		endpoint->EndpointType = ENDPOINT_TYPE_ISOCHRONOUS;
		endpoint->PollingInterval = 1;
		endpoint->Bandwidth = USBD_CalculateUsbBandwidth(Urb->IsochOpenEndpoint.MaxPacketSize, ENDPOINT_TYPE_ISOCHRONOUS, FALSE);
		endpoint->MaxAttachedBuffers = (UCHAR)maxBuffers;
		endpoint->Flags = Urb->IsochOpenEndpoint.Flags & OHCD_ISOCH_FLAG_CIRCULAR;

		endpoint->HcEndpointDescriptor.Control.FunctionAddress = Urb->IsochOpenEndpoint.FunctionAddress;
		endpoint->HcEndpointDescriptor.Control.EndpointAddress = Urb->IsochOpenEndpoint.EndpointAddress;
		endpoint->HcEndpointDescriptor.Control.Direction = (Urb->IsochOpenEndpoint.EndpointAddress & 0x80) ? OHCI_DIRECTION_IN : OHCI_DIRECTION_OUT;
		endpoint->HcEndpointDescriptor.Control.Speed = 0;
		endpoint->HcEndpointDescriptor.Control.Skip = 1;
		endpoint->HcEndpointDescriptor.Control.Format = 1;
		endpoint->HcEndpointDescriptor.Control.MaximumPacketSize = Urb->IsochOpenEndpoint.MaxPacketSize;

		physicalAddress = OHCD_PoolGetPhysicalAddress(endpoint->TransferDescriptors);
		WRITE_HEADP(&endpoint->HcEndpointDescriptor, physicalAddress);
		endpoint->HcEndpointDescriptor.TailP = physicalAddress;

		for (i = 0; i < maxBuffers; i++) {
			physicalAddress = OHCD_PoolGetPhysicalAddress(&endpoint->TransferDescriptors[i + 1]);
			endpoint->TransferDescriptors[i].TdIndexPrev = i - 1;
			endpoint->TransferDescriptors[i].TdIndex = i;
			endpoint->TransferDescriptors[i].Endpoint = endpoint;
			endpoint->TransferDescriptors[i].Context = NULL;
			endpoint->TransferDescriptors[i].TransferComplete = NULL;
			endpoint->TransferDescriptors[i].IsochTransferDescriptor.Format = 1;
			endpoint->TransferDescriptors[i].IsochTransferDescriptor.NextTD = physicalAddress;
		}
		/* close the ring at the last one */
		endpoint->TransferDescriptors[i - 1].IsochTransferDescriptor.NextTD = 0;
		endpoint->TransferDescriptors[0].TdIndexPrev = i - 1;

		oldIrql = KeRaiseIrqlToDpcLevel();
		status = OHCD_ScheduleAddEndpointPeriodic(DeviceExtension, (POHCD_ENDPOINT)endpoint);
		KeLowerIrql(oldIrql);

		if (USBD_SUCCESS(status)) {
			Urb->IsochOpenEndpoint.EndpointHandle = endpoint;
		} else {
			Urb->IsochOpenEndpoint.EndpointHandle = NULL;
			OHCD_IsochPoolFreeEndpoint(memory);
		}
	}
	Urb->Header.Status = status;
	return status;
}

// Address: 0x001C311D
// Status: matching
extern "C" LONG __fastcall OHCD_fIsochCloseEndpoint(OHCD_DEVICE_EXTENSION *DeviceExtension, URB *Urb)
{
	POHCD_ENDPOINT endpoint = (POHCD_ENDPOINT)Urb->IsochCloseEndpoint.EndpointHandle;
	KIRQL oldIrql = KeRaiseIrqlToDpcLevel();

	OHCD_ScheduleRemoveEndpointPeriodic(DeviceExtension, endpoint);
	OHCD_fPauseEndpoint(DeviceExtension, endpoint);
	Urb->IsochCloseEndpoint.HcdNextClose = DeviceExtension->PendingCloses;
	DeviceExtension->PendingCloses = Urb;
	KeLowerIrql(oldIrql);
	return USBD_STATUS_PENDING;
}

// Address: 0x001C3161
// Status: matching
extern "C" void __fastcall OHCD_fIsochCompleteCloseEndpoint(POHCD_DEVICE_EXTENSION DeviceExtension, PURB_CLOSE_ENDPOINT Urb)
{
	POHCD_ISOCH_ENDPOINT endpoint = (POHCD_ISOCH_ENDPOINT)Urb->EndpointHandle;
	POHCD_ISOCH_TRANSFER_DESCRIPTOR transferDescriptor;
	ULONG index;

	/* unlock the buffers still attached, the oldest first */
	index = endpoint->NextFreeTD - endpoint->AttachedBuffers + endpoint->MaxAttachedBuffers;
	while (endpoint->AttachedBuffers--) {
		index %= endpoint->MaxAttachedBuffers;
		transferDescriptor = &endpoint->TransferDescriptors[index];
		index++;
		MmLockUnlockPhysicalPage(transferDescriptor->IsochTransferDescriptor.BufferPage0, TRUE);
		if ((transferDescriptor->IsochTransferDescriptor.BufferPage0 ^ transferDescriptor->IsochTransferDescriptor.BufferEnd) & OHCI_PAGE_MASK) {
			MmLockUnlockPhysicalPage(transferDescriptor->IsochTransferDescriptor.BufferEnd, TRUE);
		}
	}
	OHCD_IsochPoolFreeEndpoint((ULONG_PTR)((POHCD_ISOCH_TRANSFER_DESCRIPTOR)endpoint - endpoint->MaxAttachedBuffers));
	Urb->Hdr.Status = USBD_STATUS_SUCCESS;
	USBD_CompleteRequest((PURB)Urb);
}

// Address: 0x001C31EA
// Status: matching
extern "C" USBD_STATUS __fastcall OHCD_fIsochAttachBuffer(POHCD_DEVICE_EXTENSION DeviceExtension, PURB Urb)
{
	USBD_STATUS status = USBD_STATUS_SUCCESS;
	POHCD_ISOCH_ENDPOINT endpoint = (POHCD_ISOCH_ENDPOINT)Urb->IsochAttachBuffer.EndpointHandle;
	KIRQL oldIrql = KeRaiseIrqlToDpcLevel();

	if (endpoint->MaxAttachedBuffers == endpoint->AttachedBuffers) {
		status = USBD_STATUS_ISOCH_TOO_MANY_BUFFERS;
	} else {
		POHCD_ISOCH_TRANSFER_DESCRIPTOR transferDescriptor = &endpoint->TransferDescriptors[endpoint->NextFreeTD];
		PUSBD_ISOCH_BUFFER_DESCRIPTOR buffer;
		ULONG offset, start, length, i;

		buffer = Urb->IsochAttachBuffer.BufferDescriptor;
		endpoint->NextFreeTD = (endpoint->NextFreeTD + 1) % endpoint->MaxAttachedBuffers;
		transferDescriptor->TransferComplete = buffer->TransferComplete;
		transferDescriptor->Context = buffer->Context;
		transferDescriptor->Endpoint = endpoint;
		transferDescriptor->IsochTransferDescriptor.DelayInterrupt = Urb->IsochAttachBuffer.InterruptDelay;
		transferDescriptor->IsochTransferDescriptor.FrameCount = buffer->FrameCount - 1;

		start = offset = (ULONG)buffer->TransferBuffer & 0xFFF;
		for (i = 0; i < buffer->FrameCount; i++) {
			transferDescriptor->IsochTransferDescriptor.Offset_PSW[i] = (USHORT)(offset | OHCI_PSW_NOT_ACCESSED);
			offset += buffer->Pattern[i];
		}
		length = offset - start;

		MmLockUnlockBufferPages(buffer->TransferBuffer, length, FALSE);
		transferDescriptor->IsochTransferDescriptor.BufferPage0 = MmGetPhysicalAddress(buffer->TransferBuffer);
		transferDescriptor->IsochTransferDescriptor.BufferEnd = MmGetPhysicalAddress((PUCHAR)buffer->TransferBuffer + length - 1);

		if (endpoint->Flags & OHCD_ISOCH_FLAG_CIRCULAR) {
			memcpy(transferDescriptor->Offsets, transferDescriptor->IsochTransferDescriptor.Offset_PSW, sizeof(transferDescriptor->Offsets));
		}
		if (endpoint->Flags & OHCD_ISOCH_FLAG_STARTED) {
			ULONG frame = OHCD_Get32BitFrameNumber(DeviceExtension) + 1;

			if ((LONG)(endpoint->NextUnusedFrame - frame) > 0) {
				frame = endpoint->NextUnusedFrame;
			}
			transferDescriptor->IsochTransferDescriptor.StartingFrame = frame;
			endpoint->NextUnusedFrame = frame + buffer->FrameCount;
		}
		endpoint->AttachedBuffers++;
		if (endpoint->AttachedBuffers != endpoint->MaxAttachedBuffers) {
			endpoint->HcEndpointDescriptor.TailP = transferDescriptor->IsochTransferDescriptor.NextTD;
		}
	}
	KeLowerIrql(oldIrql);
	Urb->Header.Status = status;
	USBD_CompleteRequest(Urb);
	return status;
}

// Address: 0x001C3351
// Status: matching
extern "C" LONG __fastcall OHCD_fIsochStartTransfer(OHCD_DEVICE_EXTENSION *DeviceExtension, URB *Urb)
{
	USBD_STATUS status = USBD_STATUS_SUCCESS;
	POHCD_ISOCH_ENDPOINT endpoint = (POHCD_ISOCH_ENDPOINT)Urb->IsochStartTransfer.EndpointHandle;
	KIRQL oldIrql = KeRaiseIrqlToDpcLevel();

	if (endpoint->Flags & OHCD_ISOCH_FLAG_STARTED) {
		status = USBD_STATUS_ISOCH_ALREADY_STARTED;
	} else {
		ULONG frame = OHCD_Get32BitFrameNumber(DeviceExtension);

		if (endpoint->Flags & OHCD_ISOCH_FLAG_STOPPED) {
			endpoint->Flags &= ~OHCD_ISOCH_FLAG_STOPPED;
			/* the controller may still be in the frame it was stopped for */
			if (endpoint->PauseFrame == frame) {
				LARGE_INTEGER delay;

				KeLowerIrql(oldIrql);
				delay.QuadPart = ONE_MILLISECOND;
				KeDelayExecutionThread(KernelMode, FALSE, &delay);
				oldIrql = KeRaiseIrqlToDpcLevel();
			}
			frame = OHCD_Get32BitFrameNumber(DeviceExtension);
		}
		if ((endpoint->Flags & OHCD_ISOCH_FLAG_CIRCULAR) && endpoint->MaxAttachedBuffers != endpoint->AttachedBuffers) {
			status = USBD_STATUS_ISOCH_ATTACH_MORE_BUFFERS;
		} else {
			ULONG startFrame = frame + 1;
			UCHAR i;

			if (!(Urb->IsochStartTransfer.Flags & USBD_START_ISOCH_TRANSFER_ASAP)) {
				LONG delta = Urb->IsochStartTransfer.FrameNumber - startFrame;

				if (delta < 0 || delta > MAXIMUM_START_FRAMES_AHEAD) {
					status = USBD_STATUS_BAD_START_FRAME;
				} else {
					startFrame = Urb->IsochStartTransfer.FrameNumber;
				}
			}
			if (USBD_SUCCESS(status)) {
				/* give the attached buffers their frames, the oldest first */
				i = (UCHAR)(endpoint->MaxAttachedBuffers - endpoint->AttachedBuffers + endpoint->NextFreeTD) % endpoint->MaxAttachedBuffers;
				do {
					endpoint->TransferDescriptors[i].IsochTransferDescriptor.StartingFrame = startFrame;
					startFrame += endpoint->TransferDescriptors[i].IsochTransferDescriptor.FrameCount + 1;
					i = (i + 1) % endpoint->MaxAttachedBuffers;
				} while (i != endpoint->NextFreeTD);

				endpoint->HcEndpointDescriptor.Control.Skip = 0;
				endpoint->Flags |= OHCD_ISOCH_FLAG_STARTED;
				endpoint->NextUnusedFrame = startFrame;
			}
		}
	}
	KeLowerIrql(oldIrql);
	Urb->Header.Status = status;
	USBD_CompleteRequest(Urb);
	return status;
}

// Address: 0x001C3470
// Status: matching
extern "C" LONG __fastcall OHCD_fIsochStopTransfer(OHCD_DEVICE_EXTENSION *DeviceExtension, URB *Urb)
{
	USBD_STATUS status = USBD_STATUS_SUCCESS;
	POHCD_ISOCH_ENDPOINT endpoint = (POHCD_ISOCH_ENDPOINT)Urb->IsochStopTransfer.EndpointHandle;
	KIRQL oldIrql = KeRaiseIrqlToDpcLevel();

	if (endpoint->Flags & OHCD_ISOCH_FLAG_STARTED) {
		endpoint->HcEndpointDescriptor.Control.Skip = 1;
		endpoint->PauseFrame = OHCD_Get32BitFrameNumber(DeviceExtension) + 2;
		endpoint->Flags = (endpoint->Flags & ~OHCD_ISOCH_FLAG_STARTED) | OHCD_ISOCH_FLAG_STOPPED;
	} else {
		status = USBD_STATUS_ISOCH_NOT_STARTED;
	}
	KeLowerIrql(oldIrql);
	Urb->Header.Status = status;
	USBD_CompleteRequest(Urb);
	return status;
}

// Address: 0x001C34CA
// Status: matching
extern "C" void __fastcall OHCD_fIsochProcessTD(POHCD_DEVICE_EXTENSION DeviceExtension, POHCD_TRANSFER_DESCRIPTOR TransferDescriptor)
{
	POHCD_ISOCH_TRANSFER_DESCRIPTOR td = (POHCD_ISOCH_TRANSFER_DESCRIPTOR)TransferDescriptor;
	POHCD_ISOCH_ENDPOINT endpoint = td->Endpoint;
	USBD_ISOCH_TRANSFER_STATUS status;
	PFNUSBD_ISOCH_TRANSFER_COMPLETE transferComplete;
	PVOID context;
	ULONG physicalAddress;
	BOOLEAN full;

	status.Status = td->IsochTransferDescriptor.ConditionCode;
	status.FrameCount = td->IsochTransferDescriptor.FrameCount + 1;
	td->IsochTransferDescriptor.NextTD = 0;
	memcpy(status.PacketStatus, td->IsochTransferDescriptor.Offset_PSW, sizeof(status.PacketStatus));
	context = td->Context;
	transferComplete = td->TransferComplete;

	/* it is the end of the ring now */
	physicalAddress = OHCD_PoolGetPhysicalAddress(td);
	endpoint->TransferDescriptors[td->TdIndexPrev].IsochTransferDescriptor.NextTD = physicalAddress;

	if (endpoint->Flags & OHCD_ISOCH_FLAG_CIRCULAR) {
		/* send it again, after what is queued */
		ULONG frame = OHCD_Get32BitFrameNumber(DeviceExtension) + 1;

		if ((LONG)(endpoint->NextUnusedFrame - frame) >= 0) {
			frame = endpoint->NextUnusedFrame;
		}
		td->IsochTransferDescriptor.StartingFrame = frame;
		endpoint->NextUnusedFrame = frame + td->IsochTransferDescriptor.FrameCount + 1;
		memcpy(td->IsochTransferDescriptor.Offset_PSW, td->Offsets, sizeof(td->Offsets));
		endpoint->NextFreeTD = (endpoint->NextFreeTD + 1) % endpoint->MaxAttachedBuffers;
		full = TRUE;
	} else {
		MmLockUnlockPhysicalPage(td->IsochTransferDescriptor.BufferPage0, TRUE);
		if ((td->IsochTransferDescriptor.BufferPage0 ^ td->IsochTransferDescriptor.BufferEnd) & OHCI_PAGE_MASK) {
			MmLockUnlockPhysicalPage(td->IsochTransferDescriptor.BufferEnd, TRUE);
		}
		full = endpoint->AttachedBuffers == endpoint->MaxAttachedBuffers;
		endpoint->AttachedBuffers--;
	}
	/* the controller stops at it */
	if (full) {
		endpoint->HcEndpointDescriptor.TailP = physicalAddress;
	}
	transferComplete(&status, context);
}
