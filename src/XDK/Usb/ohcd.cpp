// CompileFlags: /O1giy /Gz /Gy
/* The requests as they come to the host controller driver: the controller is set up, and
   endpoints are opened, closed, aborted and asked for their state. An endpoint is paused
   before anything is taken back that the controller may be reading. */
#include "segments.h"
#include "ohcd.h"

/* Where the console has the controller */
#define USB_REGISTER_BASE               0xFED00000
#define USB_REGISTER_LENGTH             0x1000
#define USB_BUS_INTERRUPT_LEVEL         1

#define OHCD_INTERRUPTS                 (HC_INT_MASTER_INTERRUPT_ENABLE | HC_INT_SCHEDULING_OVERRUN | \
    HC_INT_WRITEBACK_DONE_HEAD | HC_INT_UNRECOVERABLE_ERROR | HC_INT_FRAME_NUMBER_OVERFLOW)

#pragma code_seg(".XPPCINIT")
// Address: 0x001BD0FC
// Status: matching
extern "C" void __stdcall HCD_DriverEntry(HCD_RESOURCE_REQUIREMENTS *ResourceRequirements)
{
    OHCD_fPoolInit(ResourceRequirements);
}

// Address: 0x001BD108
// Status: matching
extern "C" void __stdcall HCD_EnumHardware(void)
{
    PCI_DEVICE_DESCRIPTOR pciDevice;

    if (XboxHardwareInfo->McpRevision != 0xA1) {
        pciDevice.ResourceData.Address[0].Type = CmResourceTypeMemory;
        pciDevice.ResourceData.Address[0].u.Memory.Length = USB_REGISTER_LENGTH;
        pciDevice.ResourceData.Address[0].u.Memory.TranslatedAddress = (PVOID)USB_REGISTER_BASE;
        pciDevice.ResourceData.Interrupt.Vector = HalGetInterruptVector(USB_BUS_INTERRUPT_LEVEL, &pciDevice.ResourceData.Interrupt.Irql);
        USBD_NewHostController(&pciDevice, sizeof(OHCD_DEVICE_EXTENSION));
    }
}

// Address: 0x001BD14A
// Status: matching
extern "C" LONG __stdcall HCD_NewHostController(PVOID HcdExtension, UCHAR HostControllerNumber, PCI_DEVICE_DESCRIPTOR *PciDevice)
{
    OHCD_DEVICE_EXTENSION *deviceExtension = (OHCD_DEVICE_EXTENSION *)HcdExtension;
    volatile OHCI_OPERATIONAL_REGISTERS *registers;
    HC_COMMAND_STATUS HcCommandStatus;
    HC_FRAME_INTERVAL interval;
    KIRQL oldIrql;

    HostControllerNumber--;
    deviceExtension->HostControllerNumber = HostControllerNumber;
    deviceExtension->OperationalRegistersLength = PciDevice->ResourceData.Address[0].u.Memory.Length;
    deviceExtension->OperationalRegisters = (OHCI_OPERATIONAL_REGISTERS *)PciDevice->ResourceData.Address[0].u.Memory.TranslatedAddress;
    OHCD_DevSysCheckHardware(deviceExtension);
    OHCD_DevSysTakeControl(deviceExtension);
    registers = (volatile OHCI_OPERATIONAL_REGISTERS *)deviceExtension->OperationalRegisters;
    registers->HcRhDescriptorA.ul = HC_RHA_NO_POWER_SWITCH | HC_RHA_NO_OVER_CURRENT_PROTECTION;
    registers->HcRhDescriptorB.ul = 0;
    registers->HcRhStatus.ul = HC_RHS_CLEAR_REMOTE_WAKEUP_ENABLE;
    KeInitializeDpc(&deviceExtension->IsrDpc, OHCD_IsrDpc, deviceExtension);
    deviceExtension->HCCA = OHCD_PoolGetHcca((UCHAR)HostControllerNumber);
    HcCommandStatus.ul = registers->HcCommandStatus.ul;
    oldIrql = KeRaiseIrqlToDpcLevel();
    registers->HcCommandStatus.ul = HcCommandStatus.ul | HC_CMD_HOST_CONTROLLER_RESET;
    KeStallExecutionProcessor(10);
    OHCD_ScheduleInitialize(deviceExtension);
    registers->HcControl.ul = HC_CTL_USB_OPERATIONAL | HC_CTL_THREE_CONTROL_PER_BULK |
                              HC_CTL_PERIODIC_LIST_ENABLE | HC_CTL_ISOCHRONOUS_ENABLE |
                              HC_CTL_CONTROL_LIST_ENABLE | HC_CTL_BULK_LIST_ENABLE;
    interval.ul = registers->HcFmInterval.ul;
    interval.FrameInterval = FRAME_BIT_TIMES - 1;
    interval.FullSpeedMaximumPacketSize = TOTAL_BANDWIDTH;
    interval.FrameIntervalToggle ^= 1;
    registers->HcFmInterval.ul = interval.ul;
    KeLowerIrql(oldIrql);
    KeInitializeInterrupt(&OHCD_InterruptObject[HostControllerNumber], OHCD_InterruptService, deviceExtension,
                          PciDevice->ResourceData.Interrupt.Vector, PciDevice->ResourceData.Interrupt.Irql, LevelSensitive, TRUE);
    KeConnectInterrupt(&OHCD_InterruptObject[HostControllerNumber]);
    deviceExtension->ShutdownRegistration.NotificationRoutine = OHCD_ShutDown;
    deviceExtension->ShutdownRegistration.Priority = 1;
    deviceExtension->ShutdownRegistration.ListEntry.Blink = &deviceExtension->ShutdownRegistration.ListEntry;
    deviceExtension->ShutdownRegistration.ListEntry.Flink = &deviceExtension->ShutdownRegistration.ListEntry;
    HalRegisterShutdownNotification(&deviceExtension->ShutdownRegistration, TRUE);
    registers->HcInterruptEnable = OHCD_INTERRUPTS;
    OHCD_RootHubInitialize(deviceExtension);
    return USBD_STATUS_SUCCESS;
}
#pragma code_seg(".XPPCODE")

// Address: 0x001C1549
// Status: matching
extern "C" LONG __stdcall HCD_SubmitRequest(PVOID HcdDeviceExtension, URB *Urb)
{
    OHCD_DEVICE_EXTENSION *deviceExtension = (OHCD_DEVICE_EXTENSION *)HcdDeviceExtension;
    LONG status;

    switch (Urb->Header.Function) {
    case URB_FUNCTION_OPEN_ENDPOINT:
        status = OHCD_fOpenEndpoint(deviceExtension, Urb);
        break;
    case URB_FUNCTION_GET_ENDPOINT_STATE:
        status = OHCD_fGetEndpointState(deviceExtension, Urb);
        break;
    case URB_FUNCTION_SET_ENDPOINT_STATE:
        status = OHCD_fSetEndpointState(deviceExtension, Urb);
        break;
    case URB_FUNCTION_GET_FRAME_NUMBER:
        Urb->GetFrame.FrameNumber = OHCD_Get32BitFrameNumber(deviceExtension);
        status = 0;
        goto complete;
    case URB_FUNCTION_ISOCH_OPEN_ENDPOINT:
        status = OHCD_fIsochOpenEndpoint(deviceExtension, Urb);
        break;
    case URB_FUNCTION_ISOCH_ATTACH_BUFFER:
        status = OHCD_fIsochAttachBuffer(deviceExtension, Urb);
        break;
    case URB_FUNCTION_ISOCH_START_TRANSFER:
        status = OHCD_fIsochStartTransfer(deviceExtension, Urb);
        break;
    case URB_FUNCTION_ISOCH_STOP_TRANSFER:
        status = OHCD_fIsochStopTransfer(deviceExtension, Urb);
        break;
    case URB_FUNCTION_CONTROL_TRANSFER:
    case URB_FUNCTION_BULK_OR_INTERRUPT_TRANSFER:
        status = OHCD_fQueueTransferRequest(deviceExtension, Urb);
        break;
    case URB_FUNCTION_CLOSE_ENDPOINT:
        status = OHCD_fCloseEndpoint(deviceExtension, Urb);
        break;
    case URB_FUNCTION_ABORT_ENDPOINT:
        status = OHCD_fAbortEndpoint(deviceExtension, Urb);
        break;
    case URB_FUNCTION_ISOCH_CLOSE_ENDPOINT:
        status = OHCD_fIsochCloseEndpoint(deviceExtension, Urb);
        break;
    default:
        status = USBD_STATUS_INVALID_URB_FUNCTION;
        goto complete;
    }
complete:
    if ((status & 0xC0000000) != 0x40000000) {
        Urb->Header.Status = status;
        USBD_CompleteRequest(Urb);
    }
    return status;
}

// Address: 0x001C13D8
// Status: matching
extern "C" LONG __stdcall HCD_CancelRequest(PVOID HcdDeviceExtension, URB *Urb)
{
    OHCD_DEVICE_EXTENSION *deviceExtension = (OHCD_DEVICE_EXTENSION *)HcdDeviceExtension;
    OHCD_ENDPOINT *endpoint;
    LONG status;
    KIRQL oldIrql;

    if (Urb->CommonTransfer.Hca.HcdUrbFlags & OHCD_URB_FLAG_CANCELING) {
        return USBD_STATUS_CANCELING;
    }
    oldIrql = KeRaiseIrqlToDpcLevel();
    endpoint = (OHCD_ENDPOINT *)Urb->CommonTransfer.EndpointHandle;
    if (!(endpoint->Flags & OHCD_ENDPOINT_FLAG_CLOSING)) {
        if (Urb->CommonTransfer.Hca.HcdUrbFlags & OHCD_URB_FLAG_QUEUED) {
            switch (endpoint->EndpointType) {
            case USB_ENDPOINT_TYPE_CONTROL:
                OHCD_fDequeueControlTransfer(deviceExtension, Urb);
                break;
            case USB_ENDPOINT_TYPE_BULK:
                OHCD_fDequeueBulkTransfer(deviceExtension, Urb);
                break;
            case USB_ENDPOINT_TYPE_INTERRUPT:
                OHCD_fDequeueInterruptTransfer(endpoint, Urb);
                break;
            default:
                status = USBD_STATUS_REQUEST_FAILED;
                goto done;
            }
            endpoint->QueuedUrbCount--;
            Urb->CommonTransfer.Hca.HcdUrbFlags |= OHCD_URB_FLAG_CANCELING;
            Urb->Header.Status = USBD_STATUS_CANCELED;
            USBD_CompleteRequest(Urb);
            status = 0;
            goto done;
        }
        Urb->CommonTransfer.Hca.HcdUrbFlags |= OHCD_URB_FLAG_CANCELING;
        Urb->CommonTransfer.Hca.HcdUrbLink = deviceExtension->PendingCancels;
        deviceExtension->PendingCancels = Urb;
        OHCD_fPauseEndpoint(deviceExtension, endpoint);
    }
    status = USBD_STATUS_CANCELING;
done:
    KeLowerIrql(oldIrql);
    return status;
}

// Address: 0x001C1088
// Status: matching
// Symbol: _OHCD_PoolAllocateEndpoint@0

// Address: 0x001C109B
// Status: matching
extern "C" LONG __fastcall OHCD_fOpenEndpoint(OHCD_DEVICE_EXTENSION *DeviceExtension, URB *Urb)
{
    LONG status = 0;
    OHCD_ENDPOINT *endpoint;

    endpoint = OHCD_PoolAllocateEndpoint();
    if (endpoint == NULL) {
        status = USBD_STATUS_NO_MEMORY;
    } else {
        memset(endpoint, 0, sizeof(OHCD_ENDPOINT));
        endpoint->PhysicalAddress = OHCD_PoolGetPhysicalAddress(endpoint);
        endpoint->EndpointType = Urb->OpenEndpoint.EndpointType;
        endpoint->PollingInterval = Urb->OpenEndpoint.Interval;
        endpoint->Bandwidth = USBD_CalculateUsbBandwidth(Urb->OpenEndpoint.MaxPacketSize, endpoint->EndpointType, Urb->OpenEndpoint.LowSpeed);
        endpoint->HcEndpointDescriptor.Control.FunctionAddress = Urb->OpenEndpoint.FunctionAddress;
        endpoint->HcEndpointDescriptor.Control.EndpointAddress = Urb->OpenEndpoint.EndpointAddress;
        if (endpoint->EndpointType == USB_ENDPOINT_TYPE_CONTROL) {
            endpoint->HcEndpointDescriptor.Control.Direction = OHCI_DIRECTION_FROM_TD;
        } else {
            endpoint->HcEndpointDescriptor.Control.Direction = (Urb->OpenEndpoint.EndpointAddress & USB_ENDPOINT_DIRECTION_MASK) ? OHCI_DIRECTION_IN : OHCI_DIRECTION_OUT;
        }
        endpoint->HcEndpointDescriptor.Control.Speed = Urb->OpenEndpoint.LowSpeed & 1;
        endpoint->HcEndpointDescriptor.Control.Skip = 1;
        endpoint->HcEndpointDescriptor.Control.Format = 0;
        endpoint->HcEndpointDescriptor.Control.MaximumPacketSize = Urb->OpenEndpoint.MaxPacketSize;
        endpoint->HcEndpointDescriptor.NextED = 0;
        endpoint->HcEndpointDescriptor.HeadPHaltCarry = 0;
        endpoint->HcEndpointDescriptor.TailP = 0;
        if (Urb->OpenEndpoint.DataToggleBits != NULL) {
            ULONG mask = 1 << endpoint->HcEndpointDescriptor.Control.EndpointAddress;
            if (endpoint->HcEndpointDescriptor.Control.Direction == OHCI_DIRECTION_IN) {
                mask <<= 16;
            }
            if (*Urb->OpenEndpoint.DataToggleBits & mask) {
                endpoint->HcEndpointDescriptor.HeadPHaltCarry = OHCI_ED_TOGGLE_CARRY;
            }
        }
        if (endpoint->EndpointType != USB_ENDPOINT_TYPE_CONTROL && endpoint->EndpointType != USB_ENDPOINT_TYPE_BULK) {
            status = OHCD_ScheduleAddEndpointPeriodic(DeviceExtension, endpoint);
        } else {
            OHCD_ScheduleAddEndpointControlOrBulk(DeviceExtension, endpoint);
        }
        if (status >= 0) {
            Urb->OpenEndpoint.EndpointHandle = endpoint;
        } else {
            Urb->OpenEndpoint.EndpointHandle = NULL;
            OHCD_PoolFreeEndpoint(endpoint);
        }
    }
    Urb->Header.Status = status;
    return status;
}

// Address: 0x001C148F
// Status: matching
extern "C" LONG __fastcall OHCD_fCloseEndpoint(OHCD_DEVICE_EXTENSION *DeviceExtension, URB *Urb)
{
    OHCD_ENDPOINT *endpoint = (OHCD_ENDPOINT *)Urb->CloseEndpoint.EndpointHandle;
    KIRQL oldIrql;

    oldIrql = KeRaiseIrqlToDpcLevel();
    endpoint->Flags |= OHCD_ENDPOINT_FLAG_CLOSING;
    OHCD_fCancelQueuedUrbs(DeviceExtension, endpoint);
    if (endpoint->EndpointType != USB_ENDPOINT_TYPE_CONTROL && endpoint->EndpointType != USB_ENDPOINT_TYPE_BULK) {
        OHCD_ScheduleRemoveEndpointPeriodic(DeviceExtension, endpoint);
    } else {
        OHCD_ScheduleRemoveEndpointControlOrBulk(DeviceExtension, endpoint);
    }
    OHCD_fPauseEndpoint(DeviceExtension, endpoint);
    Urb->CloseEndpoint.HcdNextClose = DeviceExtension->PendingCloses;
    DeviceExtension->PendingCloses = Urb;
    KeLowerIrql(oldIrql);
    return USBD_STATUS_PENDING;
}

// Address: 0x001C11FA
// Status: matching
extern "C" LONG __fastcall OHCD_fGetEndpointState(OHCD_DEVICE_EXTENSION *DeviceExtension, URB *Urb)
{
    OHCD_ENDPOINT *endpoint = (OHCD_ENDPOINT *)Urb->GetSetEndpointState.EndpointHandle;
    ULONG state = endpoint->HcEndpointDescriptor.HeadPHaltCarry & OHCI_ED_HALTED;

    Urb->GetSetEndpointState.EndpointState = state;
    if (endpoint->QueuedUrbCount != 0 || endpoint->ProgrammedUrbCount != 0) {
        Urb->GetSetEndpointState.EndpointState = state | USBD_ENDPOINT_TRANSFERS_QUEUED;
    }
    return 0;
}

// Address: 0x001C121B
// Status: matching
extern "C" LONG __fastcall OHCD_fSetEndpointState(OHCD_DEVICE_EXTENSION *DeviceExtension, URB *Urb)
{
    OHCD_ENDPOINT *endpoint = (OHCD_ENDPOINT *)Urb->GetSetEndpointState.EndpointHandle;
    ULONG state = Urb->GetSetEndpointState.EndpointState;

    if (state & USBD_ENDPOINT_RESET_DATA_TOGGLE) {
        endpoint->HcEndpointDescriptor.HeadPHaltCarry &= ~OHCI_ED_TOGGLE_CARRY;
    }
    if (state & USBD_ENDPOINT_SET_DATA_TOGGLE) {
        endpoint->HcEndpointDescriptor.HeadPHaltCarry |= OHCI_ED_TOGGLE_CARRY;
    }
    if (!(state & USBD_ENDPOINT_HALTED)) {
        ULONG head = endpoint->HcEndpointDescriptor.HeadPHaltCarry;
        if (head & OHCI_ED_HALTED) {
            head &= ~OHCI_ED_HALTED;
            endpoint->HcEndpointDescriptor.HeadPHaltCarry = head;
        }
    }
    return 0;
}

// Address: 0x001C14F6
// Status: matching
extern "C" LONG __fastcall OHCD_fAbortEndpoint(OHCD_DEVICE_EXTENSION *DeviceExtension, URB *Urb)
{
    OHCD_ENDPOINT *endpoint = (OHCD_ENDPOINT *)Urb->AbortEndpoint.EndpointHandle;
    LONG status = 0;
    KIRQL oldIrql;

    oldIrql = KeRaiseIrqlToDpcLevel();
    OHCD_fCancelQueuedUrbs(DeviceExtension, endpoint);
    if (endpoint->ProgrammedUrbCount != 0) {
        Urb->AbortEndpoint.HcdNextAbort = DeviceExtension->PendingAborts;
        DeviceExtension->PendingAborts = Urb;
        OHCD_fPauseEndpoint(DeviceExtension, endpoint);
        status = USBD_STATUS_PENDING;
    }
    KeLowerIrql(oldIrql);
    return status;
}

// Address: 0x001C1249
// Status: matching
extern "C" void __fastcall OHCD_fDequeueControlTransfer(OHCD_DEVICE_EXTENSION *DeviceExtension, URB *Urb)
{
    URB *previous = NULL;
    URB *current = DeviceExtension->ControlUrbHeadP;

    while (current != Urb) {
        previous = current;
        current = current->CommonTransfer.Hca.HcdUrbLink;
    }
    if (previous == NULL) {
        DeviceExtension->ControlUrbHeadP = current->CommonTransfer.Hca.HcdUrbLink;
    } else {
        previous->CommonTransfer.Hca.HcdUrbLink = current->CommonTransfer.Hca.HcdUrbLink;
    }
    if (Urb == DeviceExtension->ControlUrbTailP) {
        DeviceExtension->ControlUrbTailP = previous;
    }
}

// Address: 0x001C1282
// Status: matching
extern "C" void __fastcall OHCD_fDequeueBulkTransfer(OHCD_DEVICE_EXTENSION *DeviceExtension, URB *Urb)
{
    URB *previous = NULL;
    URB *current = DeviceExtension->BulkUrbHeadP;

    while (current != Urb) {
        previous = current;
        current = current->CommonTransfer.Hca.HcdUrbLink;
    }
    if (previous == NULL) {
        DeviceExtension->BulkUrbHeadP = current->CommonTransfer.Hca.HcdUrbLink;
    } else {
        previous->CommonTransfer.Hca.HcdUrbLink = current->CommonTransfer.Hca.HcdUrbLink;
    }
    if (Urb == DeviceExtension->BulkUrbTailP) {
        DeviceExtension->BulkUrbTailP = previous;
    }
}

// Address: 0x001C12BB
// Status: matching
extern "C" void __fastcall OHCD_fDequeueInterruptTransfer(OHCD_ENDPOINT *Endpoint, URB *Urb)
{
    URB *previous = NULL;
    URB *current = Endpoint->PendingUrbHeadP;

    while (current != Urb) {
        previous = current;
        current = current->CommonTransfer.Hca.HcdUrbLink;
    }
    if (previous == NULL) {
        Endpoint->PendingUrbHeadP = current->CommonTransfer.Hca.HcdUrbLink;
    } else {
        previous->CommonTransfer.Hca.HcdUrbLink = current->CommonTransfer.Hca.HcdUrbLink;
    }
    if (Urb == Endpoint->PendingUrbTailP) {
        Endpoint->PendingUrbTailP = previous;
    }
}

// Address: 0x001C12EA
// Status: matching
// previousUrb is uninitialized when the first queued URB is the last one removed
// (original defect).
extern "C" void __fastcall OHCD_fCancelQueuedUrbs(OHCD_DEVICE_EXTENSION *DeviceExtension, OHCD_ENDPOINT *Endpoint)
{
    URB *previousUrb;
    URB **head;
    URB **tail;
    URB *urb;

    if (Endpoint->QueuedUrbCount != 0) {
        switch (Endpoint->EndpointType) {
        case USB_ENDPOINT_TYPE_CONTROL:
            head = &DeviceExtension->ControlUrbHeadP;
            tail = &DeviceExtension->ControlUrbTailP;
            break;
        case USB_ENDPOINT_TYPE_BULK:
            head = &DeviceExtension->BulkUrbHeadP;
            tail = &DeviceExtension->BulkUrbTailP;
            break;
        case USB_ENDPOINT_TYPE_INTERRUPT:
            head = &Endpoint->PendingUrbHeadP;
            tail = &Endpoint->PendingUrbTailP;
            break;
        default:
            return;
        }
        do {
            urb = *head;
            if (urb->CommonTransfer.EndpointHandle == Endpoint) {
                *head = urb->CommonTransfer.Hca.HcdUrbLink;
                urb->Header.Status = USBD_STATUS_CANCELED;
                Endpoint->QueuedUrbCount--;
                USBD_CompleteRequest(urb);
            } else {
                previousUrb = urb;
                head = &urb->CommonTransfer.Hca.HcdUrbLink;
            }
        } while (*tail != urb);
        *tail = previousUrb;
    }
}

// Address: 0x001C1360
// Status: matching
extern "C" void __fastcall OHCD_fPauseEndpoint(OHCD_DEVICE_EXTENSION *DeviceExtension, OHCD_ENDPOINT *Endpoint)
{
    Endpoint->PendingPauseCount++;
    if (!(Endpoint->Flags & OHCD_ENDPOINT_FLAG_PAUSING)) {
        Endpoint->HcEndpointDescriptor.Control.Skip = 1;
        Endpoint->PauseFrame = OHCD_Get32BitFrameNumber(DeviceExtension) + 1;
        if (DeviceExtension->IsrDpc_Context.InterruptsSignaled != 0) {
            Endpoint->Flags |= OHCD_ENDPOINT_FLAG_DELAY_PAUSE;
        }
        DeviceExtension->OperationalRegisters->HcInterruptStatus = HC_INT_START_OF_FRAME;
        DeviceExtension->OperationalRegisters->HcInterruptEnable = HC_INT_START_OF_FRAME;
        Endpoint->Flags |= OHCD_ENDPOINT_FLAG_PAUSING;
    }
}

// Address: 0x001C139D
// Status: matching
extern "C" void __stdcall OHCD_ShutDown(HAL_SHUTDOWN_REGISTRATION *ShutdownRegistration)
{
    OHCD_DEVICE_EXTENSION *deviceExtension = CONTAINING_RECORD(ShutdownRegistration, OHCD_DEVICE_EXTENSION, ShutdownRegistration);
    KIRQL oldIrql = KfRaiseIrql(OHCD_InterruptObject[deviceExtension->HostControllerNumber].Irql);

    deviceExtension->OperationalRegisters->HcInterruptDisable = OHCD_INTERRUPTS;
    /* every list stops, and the bus goes into reset */
    deviceExtension->OperationalRegisters->HcControl.ul = HC_CTL_THREE_CONTROL_PER_BULK;
    KeLowerIrql(oldIrql);
}
