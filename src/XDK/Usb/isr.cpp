// CompileFlags: /O1giy /Gz /Gy
/* The interrupt side of the host controller driver: the service routine and the
   deferred routine behind it, the 32 bit frame number, the transfer descriptors that
   come back on the done queue, and the requests that wait for their endpoint to be
   paused before they are cancelled, aborted or closed. */
#include "segments.h"
#include "ohcd.h"

/* The bits of HcInterruptStatus and HcInterruptEnable */
#define HC_INT_SCHEDULING_OVERRUN       0x00000001
#define HC_INT_WRITEBACK_DONE_HEAD      0x00000002
#define HC_INT_START_OF_FRAME           0x00000004
#define HC_INT_FRAME_NUMBER_OVERFLOW    0x00000020
#define HC_INT_ROOT_HUB_STATUS_CHANGE   0x00000040
#define HC_INT_MASTER_INTERRUPT_ENABLE  0x80000000

/* The bits of HcCommandStatus */
#define HC_CMD_CONTROL_LIST_FILLED      0x00000002
#define HC_CMD_BULK_LIST_FILLED         0x00000004

#define OHCI_CC_NO_ERROR                0x0
#define OHCI_CC_DATA_UNDERRUN           0x9

/* the two low bits of HeadPHaltCarry */
#define OHCI_ED_HALTED                  0x00000001
#define OHCI_ED_TOGGLE_CARRY            0x00000002

#define OHCI_DIRECTION_IN               2
#define OHCI_PAGE_SIZE                  0x1000
#define USB_ENDPOINT_TYPE_BULK          2

/* OHCD_TRANSFER_DESCRIPTOR's Type and Flags */
#define OHCD_TD_TYPE_SETUP              1
#define OHCD_TD_TYPE_STATUS             2
#define OHCD_TD_FLAG_LAST               0x02

/* HcdUrbFlags */
#define OHCD_URB_FLAG_CANCELING         0x01
#define OHCD_URB_FLAG_COMPLETED         0x08

/* Lets the controller have the endpoint again once nothing waits for it to stand still. */
#define RELEASE_PAUSE(Endpoint) \
	if (--(Endpoint)->PendingPauseCount == 0) { \
		(Endpoint)->Flags &= ~OHCD_ENDPOINT_FLAG_PAUSING; \
		(Endpoint)->HcEndpointDescriptor.Control.Skip = 0; \
	}

/* What a descriptor moved of its buffer. The controller clears the current pointer
   when it has used all of it. */
#define GET_BYTES_TRANSFERRED(TD, Bytes_) \
	if ((TD)->HcTransferDescriptor.CurrentBufferPointer != 0) { \
		LONG current = (TD)->HcTransferDescriptor.CurrentBufferPointer & (OHCI_PAGE_SIZE - 1); \
		LONG end = (TD)->HcTransferDescriptor.BufferEnd & (OHCI_PAGE_SIZE - 1); \
		(Bytes_) = ((end >= current) ? (TD)->Bytes - end + current : (TD)->Bytes - end + current - OHCI_PAGE_SIZE) - 1; \
	} else { \
		(Bytes_) = (TD)->Bytes; \
	}

/* how often the service routine has run */
// Address: 0x00264B78
ULONG IsrEntryCount;

// Address: 0x001C288F
// Status: matching
extern "C" BOOLEAN __stdcall OHCD_InterruptService(KINTERRUPT *Interrupt, PVOID ServiceContext)
{
	POHCD_DEVICE_EXTENSION DeviceExtension = (POHCD_DEVICE_EXTENSION)ServiceContext;
	OHCI_OPERATIONAL_REGISTERS *registers = DeviceExtension->OperationalRegisters;
	ULONG enable, status;

	IsrEntryCount++;
	enable = registers->HcInterruptEnable;
	status = registers->HcInterruptStatus & enable;
	if (status != 0 && (enable & HC_INT_MASTER_INTERRUPT_ENABLE)) {
		registers->HcInterruptDisable = HC_INT_MASTER_INTERRUPT_ENABLE;
		if (status & HC_INT_SCHEDULING_OVERRUN) {
			registers->HcInterruptStatus = HC_INT_SCHEDULING_OVERRUN;
			status &= ~HC_INT_SCHEDULING_OVERRUN;
		}
		if (status & HC_INT_FRAME_NUMBER_OVERFLOW) {
			DeviceExtension->FrameHighPart += 0x10000 - ((DeviceExtension->HCCA->FrameNumber ^ DeviceExtension->FrameHighPart) & 0x8000);
			registers->HcInterruptStatus = HC_INT_FRAME_NUMBER_OVERFLOW;
			status &= ~HC_INT_FRAME_NUMBER_OVERFLOW;
		}
		if (status != 0) {
			DeviceExtension->IsrDpc_Context.InterruptsSignaled = status;
			KeInsertQueueDpc(&DeviceExtension->IsrDpc, NULL, NULL);
		} else {
			DeviceExtension->OperationalRegisters->HcInterruptEnable = HC_INT_MASTER_INTERRUPT_ENABLE;
		}
		return TRUE;
	}
	return FALSE;
}

// Address: 0x001C2E50
// Status: matching
extern "C" void __stdcall OHCD_IsrDpc(KDPC *Dpc, PVOID DeviceExtensionPtr, PVOID Bogus1, PVOID Bogus2)
{
	POHCD_DEVICE_EXTENSION DeviceExtension = (POHCD_DEVICE_EXTENSION)DeviceExtensionPtr;
	OHCI_OPERATIONAL_REGISTERS *registers = DeviceExtension->OperationalRegisters;
	BOOLEAN stillPending = FALSE;
	POHCD_TRANSFER_DESCRIPTOR done = NULL;
	ULONG signaled, frame;

	signaled = DeviceExtension->IsrDpc_Context.InterruptsSignaled;
	DeviceExtension->IsrDpc_Context.InterruptsSignaled = 0;

	if (signaled & HC_INT_WRITEBACK_DONE_HEAD) {
		POHCD_TRANSFER_DESCRIPTOR td;
		ULONG physicalAddress = DeviceExtension->HCCA->DoneHead & 0xFFFFFFF0;

		DeviceExtension->HCCA->DoneHead = 0;
		/* the controller queues the latest first */
		while (physicalAddress != 0) {
			td = OHCD_PoolTDFromPhysicalAddress(physicalAddress);
			physicalAddress = td->HcTransferDescriptor.NextTD;
			td->HcTransferDescriptor.NextTDVirtual = &done->HcTransferDescriptor;
			done = td;
		}
		while (done != NULL) {
			td = done;
			done = (POHCD_TRANSFER_DESCRIPTOR)done->HcTransferDescriptor.NextTDVirtual;
			if (td->HcTransferDescriptor.Format) {
				OHCD_fIsochProcessTD(DeviceExtension, td);
			} else {
				OHCD_fProcessDoneTD(DeviceExtension, td);
			}
		}
		signaled &= ~HC_INT_WRITEBACK_DONE_HEAD;
		registers->HcInterruptStatus = HC_INT_WRITEBACK_DONE_HEAD;
		DeviceExtension->OperationalRegisters->HcCommandStatus.ul = HC_CMD_CONTROL_LIST_FILLED | HC_CMD_BULK_LIST_FILLED;
	}
	if (signaled & HC_INT_START_OF_FRAME) {
		signaled &= ~HC_INT_START_OF_FRAME;
		registers->HcInterruptStatus = HC_INT_START_OF_FRAME;
		registers->HcInterruptDisable = HC_INT_START_OF_FRAME;
	}

	frame = OHCD_Get32BitFrameNumber(DeviceExtension);
	if (OHCD_fProcessCancelPendingList(DeviceExtension, frame)) {
		stillPending = TRUE;
	}
	if (OHCD_fProcessAbortPendingList(DeviceExtension, frame)) {
		stillPending = TRUE;
	}
	if (OHCD_fProcessClosePendingList(DeviceExtension, frame)) {
		stillPending = TRUE;
	}
	if (stillPending) {
		/* look again at the next frame */
		DeviceExtension->OperationalRegisters->HcInterruptStatus = HC_INT_START_OF_FRAME;
		DeviceExtension->OperationalRegisters->HcInterruptEnable = HC_INT_START_OF_FRAME;
	}

	if (signaled & HC_INT_ROOT_HUB_STATUS_CHANGE) {
		OHCD_RootHubProcessInterrupt(DeviceExtension);
		signaled &= ~HC_INT_ROOT_HUB_STATUS_CHANGE;
		registers->HcInterruptStatus = HC_INT_ROOT_HUB_STATUS_CHANGE;
	}
	if (signaled != 0) {
		registers->HcInterruptStatus = signaled;
	}
	registers->HcInterruptEnable = HC_INT_MASTER_INTERRUPT_ENABLE;
}

// Address: 0x001C2925
// Status: matching
extern "C" ULONG __fastcall OHCD_Get32BitFrameNumber(OHCD_DEVICE_EXTENSION *DeviceExtension)
{
	ULONG highPart = DeviceExtension->FrameHighPart;
	ULONG frame = DeviceExtension->HCCA->FrameNumber;

	/* bit 15 differs while the overflow has not been counted yet */
	return ((frame & 0x7FFF) | highPart) + ((frame ^ highPart) & 0x8000);
}

// Address: 0x001C2AEB
// Status: matching
extern "C" void __fastcall OHCD_fProcessDoneTD(OHCD_DEVICE_EXTENSION *DeviceExtension, OHCD_TRANSFER_DESCRIPTOR *TD)
{
	POHCD_ENDPOINT endpoint = TD->Endpoint;
	URB *urb = TD->Urb;
	BOOLEAN last;
	ULONG bytes;

	if (TD->Type == OHCD_TD_TYPE_SETUP) {
		/* the setup packet was in a descriptor of its own */
		OHCD_PoolFreeTD(OHCD_PoolTDFromPhysicalAddress(TD->HcTransferDescriptor.BufferEnd - (sizeof(USB_CONTROL_SETUP_PACKET) - 1)));
		OHCD_PoolCreditControlTDQuota(1);
	}
	if (TD->HcTransferDescriptor.ConditionCode != OHCI_CC_NO_ERROR) {
		OHCD_fProcessFailedTD(DeviceExtension, TD);
	} else {
		GET_BYTES_TRANSFERRED(TD, bytes);
		urb->CommonTransfer.TransferBufferLength += bytes;
		last = TD->Flags & OHCD_TD_FLAG_LAST;
		OHCD_PoolFreeTD(TD);
		OHCD_fCreditTDQuota(DeviceExtension, endpoint);
		if (last) {
			urb->Header.Status = USBD_STATUS_SUCCESS;
			OHCD_fCompleteRequest(DeviceExtension, endpoint, urb);
		}
	}
}

// Address: 0x001C29F7
// Status: matching
extern "C" void __fastcall OHCD_fProcessFailedTD(OHCD_DEVICE_EXTENSION *DeviceExtension, OHCD_TRANSFER_DESCRIPTOR *TD)
{
	POHCD_ENDPOINT endpoint = TD->Endpoint;
	URB *urb = TD->Urb;
	BOOLEAN failed = TRUE;
	BOOLEAN last;
	ULONG nextTD, bytes;

	if (TD->HcTransferDescriptor.ConditionCode == OHCI_CC_DATA_UNDERRUN && urb->CommonTransfer.ShortTransferOK) {
		GET_BYTES_TRANSFERRED(TD, bytes);
		urb->CommonTransfer.TransferBufferLength += bytes;
		urb->Header.Status = USBD_STATUS_SUCCESS;
		failed = FALSE;
	} else {
		if (TD->HcTransferDescriptor.ConditionCode == OHCI_CC_NOT_ACCESSED2) {
			urb->Header.Status = USBD_STATUS_CANCELED;
		}
		/* which the condition code then replaces (original defect) */
		urb->Header.Status = TD->HcTransferDescriptor.ConditionCode | USBD_STATUS_HALTED;
	}

	/* drop what is left of the request, but a short transfer still has its status stage */
	nextTD = READ_HEADP(&endpoint->HcEndpointDescriptor);
	do {
		last = TD->Flags & OHCD_TD_FLAG_LAST;
		OHCD_PoolFreeTD(TD);
		OHCD_fCreditTDQuota(DeviceExtension, endpoint);
		TD = OHCD_PoolTDFromPhysicalAddress(nextTD);
		nextTD = TD->HcTransferDescriptor.NextTD;
		if (TD->Type == OHCD_TD_TYPE_STATUS && !failed) {
			break;
		}
	} while (!last);
	WRITE_HEADP(&endpoint->HcEndpointDescriptor, TD->PhysicalAddress);

	if (last) {
		OHCD_fCompleteRequest(DeviceExtension, endpoint, urb);
	}
	if (endpoint->EndpointType == USB_ENDPOINT_TYPE_CONTROL || !failed) {
		endpoint->HcEndpointDescriptor.HeadPHaltCarry &= ~OHCI_ED_HALTED;
	}
}

// Address: 0x001C2949
// Status: matching
extern "C" void __fastcall OHCD_fCompleteRequest(OHCD_DEVICE_EXTENSION *DeviceExtension, OHCD_ENDPOINT *Endpoint, URB *Urb)
{
	Endpoint->ProgrammedUrbCount--;
	if (Urb->CommonTransfer.TransferBuffer != NULL) {
		MmLockUnlockBufferPages(Urb->CommonTransfer.TransferBuffer, Urb->CommonTransfer.Hca.HcdOriginalLength, TRUE);
	}
	/* it is too late to cancel it */
	if (Urb->CommonTransfer.Hca.HcdUrbFlags & OHCD_URB_FLAG_CANCELING) {
		URB *current = DeviceExtension->PendingCancels;
		URB *previous = NULL;

		while (current != NULL) {
			if (Urb == current) {
				break;
			}
			previous = current;
			current = current->CommonTransfer.Hca.HcdUrbLink;
		}
		if (current != NULL) {
			if (previous == NULL) {
				DeviceExtension->PendingCancels = current->CommonTransfer.Hca.HcdUrbLink;
			} else {
				previous->CommonTransfer.Hca.HcdUrbLink = current->CommonTransfer.Hca.HcdUrbLink;
			}
			current->CommonTransfer.Hca.HcdUrbLink = NULL;
			RELEASE_PAUSE(Endpoint);
		}
	}
	Urb->CommonTransfer.Hca.HcdUrbFlags |= OHCD_URB_FLAG_COMPLETED;
	USBD_CompleteRequest(Urb);
}

// Address: 0x001C29C5
// Status: matching
extern "C" void __fastcall OHCD_fCreditTDQuota(OHCD_DEVICE_EXTENSION *DeviceExtension, OHCD_ENDPOINT *Endpoint)
{
	switch (Endpoint->EndpointType) {
	case USB_ENDPOINT_TYPE_INTERRUPT:
		Endpoint->TDInUseCount--;
		OHCD_fProgramInterruptTransfer(DeviceExtension, Endpoint);
		break;
	case USB_ENDPOINT_TYPE_BULK:
		OHCD_PoolCreditBulkTDQuota(1);
		OHCD_fProgramBulkTransfer(DeviceExtension);
		break;
	case USB_ENDPOINT_TYPE_CONTROL:
		OHCD_PoolCreditControlTDQuota(1);
		OHCD_fProgramControlTransfer(DeviceExtension);
		break;
	}
}

// Address: 0x001C2B97
// Status: matching
extern "C" BOOLEAN __fastcall OHCD_fProcessCancelPendingList(POHCD_DEVICE_EXTENSION DeviceExtension, ULONG CurrentFrame)
{
	URB *stillPending = NULL;

	while (DeviceExtension->PendingCancels != NULL) {
		URB *urb = DeviceExtension->PendingCancels;
		POHCD_ENDPOINT endpoint;

		DeviceExtension->PendingCancels = urb->CommonTransfer.Hca.HcdUrbLink;
		endpoint = (POHCD_ENDPOINT)urb->CommonTransfer.EndpointHandle;
		if (CurrentFrame < endpoint->PauseFrame) {
			urb->CommonTransfer.Hca.HcdUrbLink = stillPending;
			stillPending = urb;
		} else if (endpoint->Flags & OHCD_ENDPOINT_FLAG_DELAY_PAUSE) {
			endpoint->PauseFrame = CurrentFrame + 1;
			endpoint->Flags &= ~OHCD_ENDPOINT_FLAG_DELAY_PAUSE;
			urb->CommonTransfer.Hca.HcdUrbLink = stillPending;
			stillPending = urb;
		} else {
			ULONG currentP = READ_HEADP(&endpoint->HcEndpointDescriptor);
			ULONG previousP = 0;
			ULONG headP = currentP;
			POHCD_TRANSFER_DESCRIPTOR td = OHCD_PoolTDFromPhysicalAddress(currentP);

			while (urb != td->Urb && currentP != endpoint->HcEndpointDescriptor.TailP) {
				previousP = currentP;
				currentP = td->HcTransferDescriptor.NextTD;
				td = OHCD_PoolTDFromPhysicalAddress(currentP);
			}

			/* retire the request's descriptors as if the head stood at them */
			WRITE_HEADP(&endpoint->HcEndpointDescriptor, td->HcTransferDescriptor.NextTD);
			td->HcTransferDescriptor.ConditionCode = OHCI_CC_NOT_ACCESSED2;
			OHCD_fProcessDoneTD(DeviceExtension, td);
			if (previousP != 0) {
				OHCD_PoolTDFromPhysicalAddress(previousP)->HcTransferDescriptor.NextTD = READ_HEADP(&endpoint->HcEndpointDescriptor);
				WRITE_HEADP(&endpoint->HcEndpointDescriptor, headP);
			}
			RELEASE_PAUSE(endpoint);
		}
	}
	DeviceExtension->PendingCancels = stillPending;
	return stillPending ? TRUE : FALSE;
}

// Address: 0x001C2CEF
// Status: matching
extern "C" BOOLEAN __fastcall OHCD_fProcessAbortPendingList(OHCD_DEVICE_EXTENSION *DeviceExtension, ULONG CurrentFrame)
{
	URB *stillPending = NULL;

	while (DeviceExtension->PendingAborts != NULL) {
		URB *urb = DeviceExtension->PendingAborts;
		POHCD_ENDPOINT endpoint;

		/* the next is taken from the transfers' link (original defect) */
		DeviceExtension->PendingAborts = urb->CommonTransfer.Hca.HcdUrbLink;
		endpoint = (POHCD_ENDPOINT)urb->AbortEndpoint.EndpointHandle;
		if (CurrentFrame < endpoint->PauseFrame) {
			urb->AbortEndpoint.HcdNextAbort = stillPending;
			stillPending = urb;
		} else if (endpoint->Flags & OHCD_ENDPOINT_FLAG_DELAY_PAUSE) {
			endpoint->PauseFrame = CurrentFrame + 1;
			endpoint->Flags &= ~OHCD_ENDPOINT_FLAG_DELAY_PAUSE;
			urb->AbortEndpoint.HcdNextAbort = stillPending;
			stillPending = urb;
		} else {
			OHCD_fCleanEndpointTDs(DeviceExtension, endpoint);
			RELEASE_PAUSE(endpoint);
			urb->Header.Status = USBD_STATUS_SUCCESS;
			USBD_CompleteRequest(urb);
		}
	}
	DeviceExtension->PendingAborts = stillPending;
	return stillPending ? TRUE : FALSE;
}

// Address: 0x001C2D76
// Status: matching
extern "C" BOOLEAN __fastcall OHCD_fProcessClosePendingList(OHCD_DEVICE_EXTENSION *DeviceExtension, ULONG CurrentFrame)
{
	URB *stillPending = NULL;

	while (DeviceExtension->PendingCloses != NULL) {
		URB *urb = DeviceExtension->PendingCloses;
		POHCD_ENDPOINT endpoint;

		DeviceExtension->PendingCloses = urb->CloseEndpoint.HcdNextClose;
		endpoint = (POHCD_ENDPOINT)urb->CloseEndpoint.EndpointHandle;
		if (CurrentFrame < endpoint->PauseFrame) {
			urb->CloseEndpoint.HcdNextClose = stillPending;
			stillPending = urb;
		} else if (endpoint->Flags & OHCD_ENDPOINT_FLAG_DELAY_PAUSE) {
			endpoint->Flags &= ~OHCD_ENDPOINT_FLAG_DELAY_PAUSE;
			urb->CloseEndpoint.HcdNextClose = stillPending;
			stillPending = urb;
		} else {
			if (urb->Header.Function == URB_FUNCTION_ISOCH_CLOSE_ENDPOINT) {
				OHCD_fIsochCompleteCloseEndpoint(DeviceExtension, &urb->IsochCloseEndpoint);
			} else {
				OHCD_fCleanEndpointTDs(DeviceExtension, endpoint);
				/* leave the data toggle for whoever opens the endpoint next */
				if (urb->CloseEndpoint.DataToggleBits != NULL) {
					OHCI_ENDPOINT_CONTROL control = endpoint->HcEndpointDescriptor.Control;
					ULONG toggleBit = 1 << control.EndpointAddress;

					if (control.Direction == OHCI_DIRECTION_IN) {
						toggleBit <<= 16;
					}
					if (endpoint->HcEndpointDescriptor.HeadPHaltCarry & OHCI_ED_TOGGLE_CARRY) {
						*urb->CloseEndpoint.DataToggleBits |= toggleBit;
					} else {
						*urb->CloseEndpoint.DataToggleBits &= ~toggleBit;
					}
				}
				OHCD_PoolFreeEndpoint(endpoint);
				urb->Header.Status = USBD_STATUS_SUCCESS;
				USBD_CompleteRequest(urb);
			}
		}
	}
	DeviceExtension->PendingCloses = stillPending;
	return stillPending ? TRUE : FALSE;
}

// Address: 0x001C2C99
// Status: matching
extern "C" void __fastcall OHCD_fCleanEndpointTDs(OHCD_DEVICE_EXTENSION *DeviceExtension, OHCD_ENDPOINT *Endpoint)
{
	BOOLEAN done = FALSE;

	while (!done) {
		ULONG headP = READ_HEADP(&Endpoint->HcEndpointDescriptor);
		POHCD_TRANSFER_DESCRIPTOR td;

		if (headP == 0) {
			break;
		}
		td = OHCD_PoolTDFromPhysicalAddress(headP);
		if (headP != Endpoint->HcEndpointDescriptor.TailP) {
			td->HcTransferDescriptor.ConditionCode = OHCI_CC_NOT_ACCESSED2;
			WRITE_HEADP(&Endpoint->HcEndpointDescriptor, td->HcTransferDescriptor.NextTD);
			OHCD_fProcessDoneTD(DeviceExtension, td);
		} else {
			/* the queue's empty last descriptor */
			Endpoint->HcEndpointDescriptor.TailP = 0;
			WRITE_HEADP(&Endpoint->HcEndpointDescriptor, 0);
			OHCD_PoolFreeTD(td);
			done = TRUE;
		}
	}
}
