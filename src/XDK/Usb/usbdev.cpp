// CompileFlags: /O1giy /Gz /Gy
/* USBD usbdev.c: IUsbDevice request submission, default endpoint sharing among the
   interfaces of a composite device, child links, status translation and the
   external (front panel) port number.
   Hand decompiled from the 4134 XBE; names and signatures from the XDK 4361 debug
   library. */
#include "segments.h"
#include "usbd.h"

// Folded with 0x001BDF3C (xid.cpp's XID_SyncComplete) by identical-code folding
void __stdcall USBD_SubmitSynchronousRequestComplete(URB *Urb, KEVENT *Event)
{
    KeSetEvent(Event, IO_NO_INCREMENT, FALSE);
}

// Address: 0x001C07BE
// Status: matching
LONG IUsbDevice::SubmitRequest(URB *Urb)
{
    UCHAR block = FALSE;
    KEVENT SyncEvent;
    LONG status;

    if ((Urb->Header.Function & URB_FUNCTION_ASYNCHRONOUS) && Urb->Header.CompleteProc == NULL) {
        block = TRUE;
        SyncEvent.Header.Type = 0;
        SyncEvent.Header.Size = 4;
        SyncEvent.Header.SignalState = 0;
        SyncEvent.Header.WaitListHead.Flink = SyncEvent.Header.WaitListHead.Blink = &SyncEvent.Header.WaitListHead;
        Urb->Header.CompleteProc = (void (__stdcall *)(URB *, PVOID))USBD_SubmitSynchronousRequestComplete;
        Urb->Header.CompleteContext = &SyncEvent;
    }
    switch (Urb->Header.Function) {
    case 2:
        Urb->OpenEndpoint.FunctionAddress = m_Address;
        Urb->OpenEndpoint.DataToggleBits = &m_DataToggleBits;
        Urb->OpenEndpoint.LowSpeed = GetLowSpeed();
        break;
    case 9:
        Urb->IsochOpenEndpoint.FunctionAddress = m_Address;
        break;
    case URB_FUNCTION_CONTROL_TRANSFER:
        if (Urb->ControlTransfer.EndpointHandle == NULL) {
            Urb->ControlTransfer.EndpointHandle = m_DefaultEndpoint;
        }
        if (Urb->ControlTransfer.SetupPacket.bRequest == 9) {
            m_DataToggleBits = 0;
        }
        break;
    case URB_FUNCTION_CLOSE_ENDPOINT:
        Urb->CloseEndpoint.DataToggleBits = &m_DataToggleBits;
        break;
    case URB_FUNCTION_OPEN_DEFAULT_ENDPOINT:
        status = OpenDefaultEndpoint(Urb);
        goto done;
    case URB_FUNCTION_CLOSE_DEFAULT_ENDPOINT:
        status = CloseDefaultEndpoint(Urb);
        goto done;
    }
    status = HCD_SubmitRequest(m_HostController->HcdExtension, Urb);
done:
    if (block) {
        if ((status & 0xC0000000) == 0x40000000) {
            KeWaitForSingleObject(&SyncEvent, Executive, KernelMode, FALSE, NULL);
            status = Urb->Header.Status;
        }
        Urb->Header.CompleteProc = NULL;
        Urb->Header.CompleteContext = NULL;
    }
    return status;
}

// Address: 0x001C0404
// Status: matching
LONG IUsbDevice::CancelRequest(URB *Urb)
{
    return HCD_CancelRequest(m_HostController->HcdExtension, Urb);
}

// Address: 0x001C0417
// Status: matching
void *IUsbDevice::GetExtension() const
{
    return m_ClassDriverExtension;
}

// Address: 0x001C041B
// Status: matching
void *IUsbDevice::SetExtension(void *Extension)
{
    void *old = m_ClassDriverExtension;

    m_ClassDriverExtension = Extension;
    return old;
}

// Not in the image: unused, dropped by /OPT:REF (in xapilib's usbdev.obj).
UCHAR IUsbDevice::IsHardwareConnected() const
{
    const IUsbDevice *device = this;

    if (m_Type == UDN_TYPE_INTERFACE) {
        device = GetParent();
    }
    return device->GetParent() ? TRUE : FALSE;
}

// Address: 0x001C0428
// Status: matching
UCHAR IUsbDevice::GetInterfaceNumber() const
{
    return m_bInterfaceNumber;
}

// Address: 0x001C042C
// Status: matching
void IUsbDevice::SetClassSpecificType(UCHAR ClassSpecificType)
{
    m_ClassSpecificType = ClassSpecificType;
}

// Address: 0x001C0436
// Status: matching
// The original compare tree (pivot 0xC000000F, then a range test) is what the compiler builds for a
// switch whose cases include the whole run 0xC0000000..0xC000000E; an if chain gives a linear tree.
ULONG __stdcall IUsbDevice::Win32FromUsbdStatus(LONG UsbdStatus)
{
    ULONG result;

    switch (UsbdStatus) {
    default:
        result = ERROR_GEN_FAILURE;
        break;
    case USBD_STATUS_CANCELED:
        result = ERROR_CANCELLED;
        break;
    case USBD_STATUS_ERROR:
    case USBD_STATUS_HALTED:
    case USBD_STATUS_CRC:
    case USBD_STATUS_BTSTUFF:
    case USBD_STATUS_DATA_TOGGLE_MISMATCH:
    case USBD_STATUS_STALL_PID:
    case USBD_STATUS_DEV_NOT_RESPONDING:
    case USBD_STATUS_PID_CHECK_FAILURE:
    case USBD_STATUS_UNEXPECTED_PID:
    case USBD_STATUS_DATA_OVERRUN:
    case USBD_STATUS_DATA_UNDERRUN:
    case USBD_STATUS_RESERVED1:
    case USBD_STATUS_RESERVED2:
    case USBD_STATUS_BUFFER_OVERRUN:
    case USBD_STATUS_BUFFER_UNDERRUN:
    case USBD_STATUS_NOT_ACCESSED:
    case USBD_STATUS_FIFO:
        result = ERROR_IO_DEVICE;
        break;
    case USBD_STATUS_NO_MEMORY:
        result = ERROR_OUTOFMEMORY;
        break;
    case USBD_STATUS_NO_BANDWIDTH:
        result = ERROR_NO_SYSTEM_RESOURCES;
        break;
    case 0:
        result = 0;
        break;
    case USBD_STATUS_PENDING:
        result = ERROR_IO_PENDING;
        break;
    }
    return result;
}

// Address: 0x001C04A4
// Status: matching
LONG __stdcall IUsbDevice::NtStatusFromUsbdStatus(LONG UsbdStatus)
{
    LONG result;

    switch (UsbdStatus) {
    case USBD_STATUS_CANCELED:
        result = STATUS_CANCELLED;
        break;
    case USBD_STATUS_ERROR:
    case USBD_STATUS_HALTED:
    case USBD_STATUS_CRC:
    case USBD_STATUS_BTSTUFF:
    case USBD_STATUS_DATA_TOGGLE_MISMATCH:
    case USBD_STATUS_STALL_PID:
    case USBD_STATUS_DEV_NOT_RESPONDING:
    case USBD_STATUS_PID_CHECK_FAILURE:
    case USBD_STATUS_UNEXPECTED_PID:
    case USBD_STATUS_DATA_OVERRUN:
    case USBD_STATUS_DATA_UNDERRUN:
    case USBD_STATUS_RESERVED1:
    case USBD_STATUS_RESERVED2:
    case USBD_STATUS_BUFFER_OVERRUN:
    case USBD_STATUS_BUFFER_UNDERRUN:
    case USBD_STATUS_NOT_ACCESSED:
    case USBD_STATUS_FIFO:
        result = STATUS_IO_DEVICE_ERROR;
        break;
    case USBD_STATUS_NO_MEMORY:
    case USBD_STATUS_NO_BANDWIDTH:
        result = STATUS_INSUFFICIENT_RESOURCES;
        break;
    case 0:
        result = 0;
        break;
    case USBD_STATUS_PENDING:
        result = STATUS_PENDING;
        break;
    default:
        result = STATUS_UNSUCCESSFUL;
        break;
    }
    return result;
}

// Not in the image: unused, dropped by /OPT:REF (in xapilib's usbdev.obj).
const USB_DEVICE_DESCRIPTOR8 *IUsbDevice::GetDeviceDescriptor() const
{
    return &g_DeviceTree.m_DeviceDescriptor;
}

// Not in the image: unused, dropped by /OPT:REF (in xapilib's usbdev.obj).
const USB_CONFIGURATION_DESCRIPTOR *IUsbDevice::GetConfigurationDescriptor() const
{
    return (USB_CONFIGURATION_DESCRIPTOR *)g_DeviceTree.m_ConfigurationDescriptorBuffer;
}

// Address: 0x001C0510
// Status: matching
const USB_INTERFACE_DESCRIPTOR *IUsbDevice::GetInterfaceDescriptor() const
{
    return g_DeviceTree.m_InterfaceDescriptor;
}

// Address: 0x001C0516
// Status: matching
const USB_ENDPOINT_DESCRIPTOR *IUsbDevice::GetEndpointDescriptor(UCHAR EndpointType, UCHAR InDirection, UCHAR Index) const
{
    const UCHAR *descriptor = (const UCHAR *)g_DeviceTree.m_InterfaceDescriptor;
    const UCHAR *end = g_DeviceTree.m_ConfigurationDescriptorBuffer + *(USHORT *)&g_DeviceTree.m_ConfigurationDescriptorBuffer[2];
    const USB_ENDPOINT_DESCRIPTOR *found = NULL;
    UCHAR type;

    do {
        if (descriptor[0] == 0) {
            break;
        }
        descriptor += descriptor[0];
        if (descriptor >= end) {
            break;
        }
        type = descriptor[1];
        if (type == 5 && (descriptor[3] & 3) == EndpointType && EndpointType != 0
            && ((~(descriptor[2] >> 7)) & 1) == (InDirection == 0)) {
            if (Index-- == 0) {
                found = (const USB_ENDPOINT_DESCRIPTOR *)descriptor;
                break;
            }
        }
    } while (descriptor[1] != 4);
    return found;
}

// Address: 0x001C058C
// Status: matching
ULONG IUsbDevice::GetPort() const
{
    return m_ExternalPort;
}

// Address: 0x001C0590
// Status: matching
LONG IUsbDevice::OpenDefaultEndpoint(URB *Urb)
{
    IUsbDevice *parent = NULL;
    LONG status;

    if (m_Type == 5) {
        parent = GetParent();
        if (parent->m_DefaultEndpoint) {
            m_DefaultEndpoint = parent->m_DefaultEndpoint;
            Urb->Header.Status = 0;
            USBD_CompleteRequest(Urb);
            return 0;
        }
    }
    Urb->OpenEndpoint.FunctionAddress = m_Address;
    Urb->OpenEndpoint.EndpointAddress = 0;
    Urb->OpenEndpoint.EndpointType = 0;
    Urb->OpenEndpoint.MaxPacketSize = m_MaxPacket0;
    UCHAR lowSpeed = GetLowSpeed();
    Urb->OpenEndpoint.DataToggleBits = NULL;
    Urb->OpenEndpoint.LowSpeed = lowSpeed;
    Urb->Header.Function = URB_FUNCTION_OPEN_ENDPOINT;
    status = HCD_SubmitRequest(m_HostController->HcdExtension, Urb);
    if (status >= 0) {
        m_DefaultEndpoint = Urb->OpenEndpoint.EndpointHandle;
        if (parent) {
            parent->m_DefaultEndpoint = Urb->OpenEndpoint.EndpointHandle;
        }
    }
    Urb->OpenEndpoint.EndpointHandle = NULL;
    return status;
}

// Address: 0x001C0616
// Status: matching
LONG IUsbDevice::CloseDefaultEndpoint(URB *Urb)
{
    PVOID endpoint = m_DefaultEndpoint;

    m_DefaultEndpoint = NULL;
    if (m_Type == 5) {
        IUsbDevice *sibling = GetParent()->GetFirstChild();
        while (sibling) {
            if (sibling->m_DefaultEndpoint == endpoint) {
                Urb->Header.Status = 0;
                USBD_CompleteRequest(Urb);
                return 0;
            }
            sibling = sibling->GetSibling();
        }
        GetParent()->m_DefaultEndpoint = NULL;
    }
    Urb->CloseEndpoint.DataToggleBits = NULL;
    Urb->Header.Function = URB_FUNCTION_CLOSE_ENDPOINT;
    Urb->CloseEndpoint.EndpointHandle = endpoint;
    return HCD_SubmitRequest(m_HostController->HcdExtension, Urb);
}

// Address: 0x001C0682
// Status: matching
IUsbDevice *IUsbDevice::FindChild(UCHAR PortNumber) const
{
    IUsbDevice *child = GetFirstChild();

    while (child) {
        if ((child->m_PortNumber & ~UDN_LOWSPEED_PORT) == (PortNumber & ~UDN_LOWSPEED_PORT)) {
            break;
        }
        child = child->GetSibling();
    }
    return child;
}

// Address: 0x001C06B3
// Status: matching
void IUsbDevice::InsertChild(IUsbDevice *child)
{
    UCHAR nodeIndex = (UCHAR)(child - g_DeviceTree.m_Devices);
    IUsbDevice *last;

    child->m_Sibling = 0x80;
    child->m_Parent = (UCHAR)(this - g_DeviceTree.m_Devices);
    last = GetFirstChild();
    if (last == NULL) {
        m_FirstChild = nodeIndex;
    } else {
        while (last->m_Sibling != 0x80) {
            last = last->GetSibling();
        }
        last->m_Sibling = nodeIndex;
    }
}

// Address: 0x001C06FB
// Status: matching
UCHAR IUsbDevice::RemoveChild(IUsbDevice *child)
{
    IUsbDevice *previous = GetFirstChild();
    UCHAR moreChildren = TRUE;

    if (previous == child) {
        UCHAR next = child->m_Sibling;
        m_FirstChild = next;
        if (next == 0x80) {
            moreChildren = FALSE;
        }
    } else {
        for (; previous != NULL; previous = previous->GetSibling()) {
            if (previous->GetSibling() == child) {
                break;
            }
        }
        if (previous) {
            previous->m_Sibling = child->m_Sibling;
        }
    }
    child->m_Sibling = 0x80;
    child->m_Parent = 0x80;
    return moreChildren;
}

// Not in the image: unused, dropped by /OPT:REF (in xapilib's usbdev.obj).
PNP_CLASS_ID IUsbDevice::GetClassId() const
{
    PNP_CLASS_ID classId;

    if (m_ClassSpecificType != 0xFF) {
        classId = m_ClassDriver->ClassId;
        classId.USB.bClassSpecificType = m_ClassSpecificType;
    } else {
        classId.AsLong = -1;
    }
    return classId;
}

// Address: 0x001C08ED
// Status: matching
// Collects the chain of parents up to the root hub (index 5 is the device, lower
// indices its ancestors) and lets the console-specific routine derive the external
// port. The two calls share their arguments through locals: the original pushes
// them once before the branch.
void IUsbDevice::SetExternalPort()
{
    IUsbDevice *pParentArrayBuffer[6];
    int i = 5;

    pParentArrayBuffer[5] = this;
    do {
        i--;
        pParentArrayBuffer[i] = pParentArrayBuffer[i + 1]->GetParent();
    } while (pParentArrayBuffer[i]->m_Type != 0);
    {
        unsigned int deviceIndex = 5 - i;
        IUsbDevice **parents = &pParentArrayBuffer[i];

        if (XboxHardwareInfo->Flags & 1) {
            SetExternalPortWithHub(parents, deviceIndex);
        } else {
            SetExternalPortWithoutHub(parents, deviceIndex);
        }
    }
}

// Address: 0x001C08AB
// Status: matching
// The hub test is negated with the 0x20 store as its then-arm (BOOL form): VC7 then places that
// block right after the second test, as the original does.
void IUsbDevice::SetExternalPortWithHub(IUsbDevice **pParentArray, unsigned int DeviceIndex)
{
    IUsbDevice **top = &pParentArray[1];

    BOOL external = !((*top)->m_Type == 1 && (*top)->GetHubPort() == 1);
    if (external) {
        m_ExternalPort = 0x20;
    } else {
        if (DeviceIndex == 1) {
            m_ExternalPort = 0;
        } else {
            *top = pParentArray[0];
            SetExternalPortWithoutHub(top, DeviceIndex - 1);
        }
    }
}

// Address: 0x001C0757
// Status: matching
void IUsbDevice::SetExternalPortWithoutHub(IUsbDevice **pParentArray, unsigned int DeviceIndex)
{
    LONG port = pParentArray[1]->GetHubPort() - 1;

    m_ExternalPort = port;
    if (port >= 4) {
        m_ExternalPort = 0x20;
        return;
    }
    m_ExternalPort = port ^ 2;
    if (pParentArray[DeviceIndex]->m_Type == 1) {
        if (DeviceIndex != 1) {
            m_ExternalPort = 0x20;
        }
    } else if (DeviceIndex > 1) {
        unsigned int hubPort = pParentArray[2]->GetHubPort() - 1;
        if (hubPort > 3) {
            m_ExternalPort = 0x20;
        } else if (hubPort == 2) {
            m_ExternalPort = (port ^ 2) + 0x10;
        }
    }
}
