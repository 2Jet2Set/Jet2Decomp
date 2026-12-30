// CompileFlags: /O1giy /Gz /Gy
/* The transfers: a request is queued, by its endpoint's type, until there are transfer
   descriptors for all of it, and is then laid out in them. A control transfer is the setup
   packet, the data and the status stage, any other the data alone. The endpoint's queue ends in
   an empty descriptor, and the next request begins in that one. */
#include "segments.h"
#include "ohcd.h"

/* An interrupt endpoint has no more descriptors than this in use. */
#define INTERRUPT_ENDPOINT_TDS          3
/* What a control transfer takes beside its data: the setup stage, a descriptor that is the buffer
   of the setup packet, and the status stage */
#define CONTROL_STAGE_TDS               3
/* HostControllerNumber of a descriptor that is a buffer */
#define SETUP_BUFFER_OWNER(HostControllerNumber)    (0xFE - (HostControllerNumber))

// Address: 0x001C3B1B
// Status: matching
extern "C" LONG __fastcall OHCD_fQueueTransferRequest(OHCD_DEVICE_EXTENSION *DeviceExtension, URB *Urb)
{
    OHCD_ENDPOINT *endpoint = (OHCD_ENDPOINT *)Urb->CommonTransfer.EndpointHandle;
    LONG status;
    KIRQL oldIrql;

    Urb->CommonTransfer.Hca.HcdTDCount = OHCD_fGetTDsRequired(Urb, endpoint);
    oldIrql = KeRaiseIrqlToDpcLevel();
    endpoint->QueuedUrbCount++;
    Urb->CommonTransfer.Hca.HcdUrbLink = NULL;
    Urb->CommonTransfer.Hca.HcdUrbFlags = OHCD_URB_FLAG_QUEUED;
    switch (endpoint->EndpointType) {
    case USB_ENDPOINT_TYPE_CONTROL:
        status = OHCD_fQueueControlTransfer(DeviceExtension, Urb);
        break;
    case USB_ENDPOINT_TYPE_BULK:
        status = OHCD_fQueueBulkTransfer(DeviceExtension, Urb);
        break;
    case USB_ENDPOINT_TYPE_INTERRUPT:
        status = OHCD_fQueueInterruptTransfer(DeviceExtension, endpoint, Urb);
        break;
    default:
        status = USBD_STATUS_REQUEST_FAILED;
        goto failed;
    }
    if (status < 0) {
failed:
        Urb->CommonTransfer.Hca.HcdUrbFlags = 0;
        endpoint->QueuedUrbCount--;
    }
    KeLowerIrql(oldIrql);
    return status;
}

// Address: 0x001C3A70
// Status: matching
extern "C" LONG __fastcall OHCD_fQueueInterruptTransfer(OHCD_DEVICE_EXTENSION *DeviceExtension, OHCD_ENDPOINT *Endpoint, URB *Urb)
{
    if (Urb->CommonTransfer.Hca.HcdTDCount > INTERRUPT_ENDPOINT_TDS) {
        return USBD_STATUS_TRANSFER_TOO_LONG;
    }
    if (Endpoint->PendingUrbTailP != NULL) {
        Endpoint->PendingUrbTailP->CommonTransfer.Hca.HcdUrbLink = Urb;
    } else {
        Endpoint->PendingUrbHeadP = Urb;
    }
    Endpoint->PendingUrbTailP = Urb;
    OHCD_fProgramInterruptTransfer(DeviceExtension, Endpoint);
    return USBD_STATUS_PENDING;
}

// Address: 0x001C3983
// Status: matching
extern "C" void __fastcall OHCD_fProgramInterruptTransfer(OHCD_DEVICE_EXTENSION *DeviceExtension, OHCD_ENDPOINT *Endpoint)
{
    while (Endpoint->PendingUrbHeadP != NULL) {
        URB *urb = Endpoint->PendingUrbHeadP;

        if (Endpoint->TDInUseCount + urb->CommonTransfer.Hca.HcdTDCount > INTERRUPT_ENDPOINT_TDS) {
            break;
        }
        Endpoint->PendingUrbHeadP = urb->CommonTransfer.Hca.HcdUrbLink;
        if (Endpoint->PendingUrbHeadP == NULL) {
            Endpoint->PendingUrbTailP = NULL;
        }
        Endpoint->TDInUseCount += urb->CommonTransfer.Hca.HcdTDCount;
        OHCD_fProgramTransfer(DeviceExtension, Endpoint, urb);
    }
}

// Address: 0x001C3AA3
// Status: matching
extern "C" LONG __fastcall OHCD_fQueueBulkTransfer(OHCD_DEVICE_EXTENSION *DeviceExtension, URB *Urb)
{
    if (Urb->CommonTransfer.Hca.HcdTDCount > OHCD_PoolGetBulkQuota()) {
        return USBD_STATUS_TRANSFER_TOO_LONG;
    }
    if (DeviceExtension->BulkUrbHeadP != NULL) {
        DeviceExtension->BulkUrbTailP->CommonTransfer.Hca.HcdUrbLink = Urb;
    } else {
        DeviceExtension->BulkUrbHeadP = Urb;
    }
    DeviceExtension->BulkUrbTailP = Urb;
    OHCD_fProgramBulkTransfer(DeviceExtension);
    return USBD_STATUS_PENDING;
}

// Address: 0x001C39D6
// Status: matching
// Programs queued bulk URBs while the bulk TD quota lasts.
extern "C" void __fastcall OHCD_fProgramBulkTransfer(OHCD_DEVICE_EXTENSION *DeviceExtension)
{
    while (DeviceExtension->BulkUrbHeadP != NULL) {
        URB *urb = DeviceExtension->BulkUrbHeadP;

        if (!(BOOLEAN)OHCD_PoolDebitBulkTDQuota(urb->CommonTransfer.Hca.HcdTDCount)) {
            break;
        }
        DeviceExtension->BulkUrbHeadP = urb->CommonTransfer.Hca.HcdUrbLink;
        if (DeviceExtension->BulkUrbHeadP == NULL) {
            DeviceExtension->BulkUrbTailP = NULL;
        }
        OHCD_fProgramTransfer(DeviceExtension, (OHCD_ENDPOINT *)urb->CommonTransfer.EndpointHandle, urb);
    }
}

// Address: 0x001C3ADF
// Status: matching
extern "C" LONG __fastcall OHCD_fQueueControlTransfer(OHCD_DEVICE_EXTENSION *DeviceExtension, URB *Urb)
{
    if (Urb->CommonTransfer.Hca.HcdTDCount > OHCD_PoolGetControlQuota()) {
        return USBD_STATUS_TRANSFER_TOO_LONG;
    }
    if (DeviceExtension->ControlUrbHeadP != NULL) {
        DeviceExtension->ControlUrbTailP->CommonTransfer.Hca.HcdUrbLink = Urb;
    } else {
        DeviceExtension->ControlUrbHeadP = Urb;
    }
    DeviceExtension->ControlUrbTailP = Urb;
    OHCD_fProgramControlTransfer(DeviceExtension);
    return USBD_STATUS_PENDING;
}

// Address: 0x001C3A23
// Status: matching
// Programs queued control URBs while the control TD quota lasts.
extern "C" void __fastcall OHCD_fProgramControlTransfer(OHCD_DEVICE_EXTENSION *DeviceExtension)
{
    while (DeviceExtension->ControlUrbHeadP != NULL) {
        URB *urb = DeviceExtension->ControlUrbHeadP;

        if (!(BOOLEAN)OHCD_PoolDebitControlTDQuota(urb->CommonTransfer.Hca.HcdTDCount)) {
            break;
        }
        DeviceExtension->ControlUrbHeadP = urb->CommonTransfer.Hca.HcdUrbLink;
        if (DeviceExtension->ControlUrbHeadP == NULL) {
            DeviceExtension->ControlUrbTailP = NULL;
        }
        OHCD_fProgramTransfer(DeviceExtension, (OHCD_ENDPOINT *)urb->CommonTransfer.EndpointHandle, urb);
    }
}

// Address: 0x001C35BA
// Status: matching
// Symbol: _OHCD_PoolAllocateTD@4

// Address: 0x001C35DA
// Status: matching
// Symbol: _OHCD_PoolDebitControlTDQuota@4

// Address: 0x001C35F9
// Status: matching
// Symbol: _OHCD_PoolDebitBulkTDQuota@4

// Address: 0x001C3618
// Status: matching
// One for each packet, and those of the other stages.
extern "C" USHORT __fastcall OHCD_fGetTDsRequired(URB *Urb, OHCD_ENDPOINT *Endpoint)
{
    USHORT numTDsRequired = 0;
    USHORT maxPacketSize = Endpoint->HcEndpointDescriptor.Control.MaximumPacketSize;

    if (Urb->CommonTransfer.TransferBufferLength != 0) {
        numTDsRequired = (USHORT)(Urb->CommonTransfer.TransferBufferLength / maxPacketSize);
        if (Urb->CommonTransfer.TransferBufferLength % maxPacketSize != 0) {
            numTDsRequired++;
        }
    }
    if (Endpoint->EndpointType == USB_ENDPOINT_TYPE_CONTROL) {
        numTDsRequired += CONTROL_STAGE_TDS;
    }
    return numTDsRequired;
}

// Address: 0x001C3685
// Status: matching
// The order of the statements shows in the code: a store through td is kept when the next
// statement may read it, and Direction_PID and ErrorCount share one mask.
// A defect that no caller meets: a transfer of no bytes that isn't a control transfer would
// go through a NULL previousTD.
extern "C" void __fastcall OHCD_fProgramTransfer(OHCD_DEVICE_EXTENSION *DeviceExtension, OHCD_ENDPOINT *Endpoint, URB *Urb)
{
    ULONG maxPacketSize = Endpoint->HcEndpointDescriptor.Control.MaximumPacketSize;
    ULONG bytesRemaining = Urb->CommonTransfer.TransferBufferLength;
    ULONG bytesMapped = 0;
    UCHAR hostControllerNumber = DeviceExtension->HostControllerNumber;
    UCHAR dataToggle = 0;
    ULONG prevPageResidualPa = 0;
    ULONG prevPageResidualBytes = 0;
    OHCD_TRANSFER_DESCRIPTOR *previousTD = NULL;
    OHCD_TRANSFER_DESCRIPTOR *td;
    PVOID currentVa;
    ULONG currentPa;

    Endpoint->QueuedUrbCount--;
    Endpoint->ProgrammedUrbCount++;
    Urb->CommonTransfer.Hca.HcdUrbFlags = (Urb->CommonTransfer.Hca.HcdUrbFlags & ~OHCD_URB_FLAG_QUEUED) | OHCD_URB_FLAG_PROGRAMMED;
    if (Endpoint->HcEndpointDescriptor.TailP != 0) {
        td = OHCD_PoolTDFromPhysicalAddress(Endpoint->HcEndpointDescriptor.TailP);
    } else {
        td = OHCD_PoolAllocateTD(hostControllerNumber);
        OHCI_SET_HEADP(&Endpoint->HcEndpointDescriptor, td->PhysicalAddress);
    }
    {
        OHCD_TRANSFER_DESCRIPTOR *firstTD = td;
        OHCD_TRANSFER_DESCRIPTOR *setupBuffer;

        if (Endpoint->EndpointType == USB_ENDPOINT_TYPE_CONTROL) {
            setupBuffer = OHCD_PoolAllocateTD(SETUP_BUFFER_OWNER(hostControllerNumber));
            ((ULONG *)setupBuffer)[0] = *(ULONG *)&Urb->ControlTransfer.SetupPacket;
            ((ULONG *)setupBuffer)[1] = *((ULONG *)&Urb->ControlTransfer.SetupPacket + 1);
            td = OHCD_PoolAllocateTD(hostControllerNumber);
            dataToggle = OHCI_TOGGLE_DATA0;
            firstTD->HcTransferDescriptor.ConditionCode = OHCI_CC_NOT_ACCESSED;
            firstTD->HcTransferDescriptor.ErrorCount = 0;
            firstTD->HcTransferDescriptor.DataToggle = OHCI_TOGGLE_DATA0;
            firstTD->HcTransferDescriptor.DelayInterrupt = OHCI_NO_INTERRUPT;
            firstTD->HcTransferDescriptor.Direction_PID = USB_TRANSFER_DIRECTION_SETUP;
            firstTD->HcTransferDescriptor.BufferRounding = 0;
            firstTD->HcTransferDescriptor.CurrentBufferPointer = setupBuffer->PhysicalAddress;
            firstTD->HcTransferDescriptor.NextTD = td->PhysicalAddress;
            firstTD->HcTransferDescriptor.BufferEnd = setupBuffer->PhysicalAddress + sizeof(USB_CONTROL_SETUP_PACKET) - 1;
            firstTD->Flags = 0;
            firstTD->Bytes = 0;
            firstTD->Endpoint = Endpoint;
            firstTD->Type = OHCD_TD_TYPE_SETUP;
            firstTD->Urb = Urb;
        }
    }
    if (bytesRemaining != 0) {
        MmLockUnlockBufferPages(Urb->CommonTransfer.TransferBuffer, bytesRemaining, FALSE);
        currentVa = Urb->CommonTransfer.TransferBuffer;
    } else {
        Urb->CommonTransfer.TransferDirection = USB_TRANSFER_DIRECTION_OUT;
    }
    if (bytesRemaining != 0) {
        do {
            currentPa = OHCD_fMapTransfer(&currentVa, &bytesRemaining, &bytesMapped);
            while (prevPageResidualBytes + bytesMapped >= maxPacketSize || (bytesMapped != 0 && bytesRemaining == 0)) {
                if (prevPageResidualBytes != 0) {
                    ULONG needed = maxPacketSize - prevPageResidualBytes;

                    td->HcTransferDescriptor.CurrentBufferPointer = prevPageResidualPa;
                    if (bytesMapped < needed) {
                        needed = bytesMapped;
                    }
                    currentPa += needed;
                    td->Bytes = (UCHAR)(prevPageResidualBytes + needed);
                    bytesMapped -= needed;
                    prevPageResidualBytes = 0;
                } else {
                    td->HcTransferDescriptor.CurrentBufferPointer = currentPa;
                    if (bytesMapped < maxPacketSize) {
                        currentPa += bytesMapped;
                        td->Bytes = (UCHAR)bytesMapped;
                        bytesMapped = 0;
                    } else {
                        currentPa += maxPacketSize;
                        td->Bytes = (UCHAR)maxPacketSize;
                        bytesMapped -= maxPacketSize;
                    }
                }
                td->HcTransferDescriptor.BufferEnd = currentPa - 1;
                td->Flags = 0;
                td->Type = OHCD_TD_TYPE_DATA;
                td->HcTransferDescriptor.BufferRounding = 0;
                td->HcTransferDescriptor.ConditionCode = OHCI_CC_NOT_ACCESSED;
                dataToggle ^= 1;
                td->HcTransferDescriptor.DataToggle = dataToggle;
                td->HcTransferDescriptor.DelayInterrupt = OHCI_NO_INTERRUPT;
                td->Endpoint = Endpoint;
                td->HcTransferDescriptor.Direction_PID = Urb->CommonTransfer.TransferDirection;
                td->HcTransferDescriptor.ErrorCount = 0;
                td->Urb = Urb;
                previousTD = td;
                td = OHCD_PoolAllocateTD(hostControllerNumber);
                previousTD->HcTransferDescriptor.NextTD = td->PhysicalAddress;
            }
            prevPageResidualPa = currentPa;
            prevPageResidualBytes = bytesMapped;
        } while (bytesRemaining != 0);
        if (previousTD != NULL && Urb->CommonTransfer.ShortTransferOK) {
            previousTD->HcTransferDescriptor.BufferRounding = 1;
        }
    }
    if (Endpoint->EndpointType == USB_ENDPOINT_TYPE_CONTROL) {
        td->HcTransferDescriptor.BufferRounding = 0;
        td->HcTransferDescriptor.Direction_PID = Urb->CommonTransfer.TransferDirection == USB_TRANSFER_DIRECTION_IN ?
            USB_TRANSFER_DIRECTION_OUT : USB_TRANSFER_DIRECTION_IN;
        td->HcTransferDescriptor.DelayInterrupt = Urb->CommonTransfer.InterruptDelay;
        td->HcTransferDescriptor.DataToggle = OHCI_TOGGLE_DATA1;
        td->HcTransferDescriptor.ConditionCode = OHCI_CC_NOT_ACCESSED;
        td->HcTransferDescriptor.ErrorCount = 0;
        td->HcTransferDescriptor.CurrentBufferPointer = 0;
        td->HcTransferDescriptor.BufferEnd = 0;
        previousTD = td;
        td->Endpoint = Endpoint;
        td->Flags = OHCD_TD_FLAG_LAST;
        td->Bytes = 0;
        td->Type = OHCD_TD_TYPE_STATUS;
        td->Urb = Urb;
        td = OHCD_PoolAllocateTD(hostControllerNumber);
        previousTD->HcTransferDescriptor.NextTD = td->PhysicalAddress;
    } else {
        previousTD->HcTransferDescriptor.DelayInterrupt = Urb->CommonTransfer.InterruptDelay;
        previousTD->Flags = OHCD_TD_FLAG_LAST;
    }
    td->Type = OHCD_TD_TYPE_DUMMY;
    Urb->CommonTransfer.Hca.HcdOriginalLength = (USHORT)Urb->CommonTransfer.TransferBufferLength;
    Urb->CommonTransfer.TransferBufferLength = 0;
    Endpoint->HcEndpointDescriptor.TailP = td->PhysicalAddress;
    if (Endpoint->PendingPauseCount == 0) {
        Endpoint->HcEndpointDescriptor.Control.Skip = 0;
    }
    if (Endpoint->EndpointType == USB_ENDPOINT_TYPE_CONTROL) {
        DeviceExtension->OperationalRegisters->HcCommandStatus.ul = HC_CMD_CONTROL_LIST_FILLED;
    } else if (Endpoint->EndpointType == USB_ENDPOINT_TYPE_BULK) {
        DeviceExtension->OperationalRegisters->HcCommandStatus.ul = HC_CMD_BULK_LIST_FILLED;
    }
}

// Address: 0x001C364B
// Status: matching
extern "C" ULONG __fastcall OHCD_fMapTransfer(PVOID *CurrentVa, ULONG *BytesRemaining, ULONG *BytesMapped)
{
    ULONG physical = MmGetPhysicalAddress(*CurrentVa);

    *BytesMapped = OHCI_PAGE_SIZE - ((ULONG)*CurrentVa & (OHCI_PAGE_SIZE - 1));
    if (*BytesMapped > *BytesRemaining) {
        *BytesMapped = *BytesRemaining;
    }
    *BytesRemaining -= *BytesMapped;
    *CurrentVa = (UCHAR *)*CurrentVa + *BytesMapped;
    return physical;
}
