// CompileFlags: /O1giy /Gz /Gy
/* USBD tree.c: the device tree and the device enumeration state machine.
   Hand decompiled from the 4134 XBE; names, layouts and signatures come from the
   XDK 4361 debug library (CodeView types, local names, decorated symbols).
   One device at a time is enumerated: reset the port (stage 0/Pre1/Pre4), read the
   first 8 bytes of the device descriptor (1), assign an address (2/3), read the
   full device descriptor and the configuration (4/5), SET_CONFIGURATION (6), then
   hand the device or its interfaces to a class driver (LoadClassDriver). Every
   stage runs from a URB completion or from the enumeration timer. */
#include "segments.h"
#include "usbd.h"

#define EnumUrb (g_DeviceTree.m_EnumUrb)

// The stack's own objects live in the kernel's pool.
static __inline void *__cdecl operator new(size_t memSize)
{
    return ExAllocatePool(memSize);
}

// Address: 0x00264858
CDeviceTree g_DeviceTree;

// Address: 0x001BD03B
// Status: matching
// Symbol: ??_H@YGXPAXIHP6EPAX0@Z@Z
// The vector constructor iterator the compiler writes for the array new below (`vector constructor iterator'), kept in this object.

#pragma code_seg(".XPPCINIT")
// Address: 0x001BD05D
// Status: matching
// Allocates the device node array from the pool, links the free list and sets up the timer.
void CDeviceTree::Init(ULONG NodeCount, ULONG MaxCompositeInterfaces)
{
    signed char index;

    m_NodeCount = (UCHAR)NodeCount;
    m_InProgress = 0;
    m_FirstFree = 0;
    m_FirstPendingEnum = NULL;
    m_CurrentEnum = NULL;
    m_Devices = new IUsbDevice[m_NodeCount];
    m_MaxCompositeInterfaces = (UCHAR)MaxCompositeInterfaces;
    for (index = 0; index < m_NodeCount - 1; index++) {
        m_Devices[index].m_NextFree = index + 1;
    }
    KeInitializeDpc(&m_EnumDpc, USBD_DeviceEnumTimerProc, NULL);
    KeInitializeTimerEx(&m_EnumTimer, NotificationTimer);
}
#pragma code_seg(".XPPCODE")

// Address: 0x001BF8F6
// Status: matching
extern "C" void __stdcall USBD_DeviceConnected(PVOID HcdExtension, UCHAR PortNumber)
{
    USBD_HOST_CONTROLLER *hostController = USBD_HostControllerFromHCDExtension(HcdExtension);

    hostController->RootHub->DeviceConnected((UCHAR)PortNumber, 5);
}

// Address: 0x001BF6A3
// Status: matching
// Symbol: ??0IUsbDevice@@QAE@XZ

// Address: 0x001BF6B5
// Status: matching
// Symbol: ?FreeDevice@CDeviceTree@@QAEXPAVIUsbDevice@@@Z

// Address: 0x001BF6E7
// Status: matching
// Symbol: ?GetParent@IUsbDevice@@QBEPAV1@XZ

// Address: 0x001BF6FE
// Status: matching
// Symbol: ?GetFirstChild@IUsbDevice@@QBEPAV1@XZ

// Address: 0x001BF715
// Status: matching
// Symbol: ?GetSibling@IUsbDevice@@QBEPAV1@XZ

// Address: 0x001BF72C
// Status: matching
void IUsbDevice::DeviceConnected(UCHAR PortNumber, UCHAR RetryCount)
{
    IUsbDevice *device = g_DeviceTree.AllocDevice();

    if (device) {
        device->m_Type = UDN_TYPE_PENDING_ENUM;
        device->m_PortNumber = PortNumber;
        device->m_NextPending = NULL;
        device->m_HostController = m_HostController;
        InsertChild(device);
        if (g_DeviceTree.m_InProgress) {
            device->m_RetryCount = RetryCount;
            device->m_EarliestEnumTime.QuadPart = KeQueryInterruptTime();
            device->m_NextPending = NULL;
            device->m_EarliestEnumTime.QuadPart += 100000;
            if (g_DeviceTree.m_FirstPendingEnum == NULL) {
                g_DeviceTree.m_FirstPendingEnum = device;
            } else {
                IUsbDevice *last = g_DeviceTree.m_FirstPendingEnum;
                while (last->m_NextPending != NULL) {
                    last = last->m_NextPending;
                }
                last->m_NextPending = device;
            }
        } else {
            LARGE_INTEGER due;
            device->m_Type = UDN_TYPE_ENUMERATING;
            g_DeviceTree.m_RetryCount = RetryCount;
            g_DeviceTree.m_InProgress = TRUE;
            g_DeviceTree.m_DeviceRemoved = FALSE;
            g_DeviceTree.m_CurrentEnum = device;
            g_DeviceTree.m_EnumStage = USBD_ENUM_STAGE_PRE0;
            device->m_Address = 0;
            g_DeviceTree.m_TimerReason = USBD_TIMER_REASON_STAGE0;
            due.QuadPart = -1000000;
            KeSetTimer(&g_DeviceTree.m_EnumTimer, due, &g_DeviceTree.m_EnumDpc);
        }
    }
}

// Address: 0x001BF7F3
// Status: matching
__inline void __stdcall USBD_SetEnumWatchDog(void)
{
    LARGE_INTEGER due;

    g_DeviceTree.m_TimerReason = USBD_TIMER_REASON_WATCHDOG;
    due.QuadPart = -50000000;
    KeSetTimer(&g_DeviceTree.m_EnumTimer, due, &g_DeviceTree.m_EnumDpc);
}

__inline void __stdcall USBD_ClearEnumWatchDog(void)
{
    KeCancelTimer(&g_DeviceTree.m_EnumTimer);
}

// Address: 0x001C03B0
// Status: matching
void __stdcall USBD_DeviceEnumTimerProc(KDPC *Dpc, PVOID Context, PVOID Arg1, PVOID Arg2)
{
    switch (g_DeviceTree.m_TimerReason) {
    case USBD_TIMER_REASON_STAGE0:
        USBD_DeviceEnumStage0();
        break;
    case USBD_TIMER_REASON_WATCHDOG:
        HCD_CancelRequest(g_DeviceTree.m_CurrentEnum->m_HostController->HcdExtension, &EnumUrb);
        break;
    case USBD_TIMER_REASON_CONTINUE_STAGE1:
        USBD_fDeviceEnumStage1(g_DeviceTree.m_CurrentEnum);
        break;
    case USBD_TIMER_REASON_CONTINUE_STAGE4:
        USBD_fDeviceEnumStage4(&EnumUrb, g_DeviceTree.m_CurrentEnum);
        break;
    }
}

// Address: 0x001BF90B
// Status: matching
void __stdcall USBD_DeviceEnumStage0(void)
{
    IUsbDevice *device = g_DeviceTree.m_CurrentEnum;
    PVOID hcd = device->m_HostController->HcdExtension;
    IUsbDevice *parent;

    if (g_DeviceTree.m_DeviceRemoved) {
        USBD_DeviceAbortEnum(NULL, device);
    } else {
        g_DeviceTree.m_EnumStage = USBD_ENUM_STAGE_0;
        parent = device->GetParent();
        if (parent->m_Type == UDN_TYPE_ROOT_HUB) {
            HCD_ResetRootHubPort(hcd, device->GetHubPort(), USBD_DeviceEnumStagePre1, device);
        } else {
            USBHUB_DisableResetPort(parent, device->GetHubPort(), device, FALSE);
        }
    }
}

// Address: 0x001BF96D
// Status: matching
// A tail call; the hub and the root hub finish a port reset here.
void IUsbDevice::ResetComplete(LONG status, PVOID Context)
{
    USBD_DeviceEnumStagePre1(status, Context);
}

// Address: 0x001BF815
// Status: matching
void __stdcall USBD_DeviceEnumStagePre1(LONG Status, PVOID Context)
{
    LARGE_INTEGER due;

    g_DeviceTree.m_EnumStage = USBD_ENUM_STAGE_PRE1;
    if (USBD_ERROR(Status)) {
        USBD_DeviceAbortEnum(NULL, (IUsbDevice *)Context);
    } else {
        if (Status == USBD_STATUS_LOWSPEED) {
            ((IUsbDevice *)Context)->m_PortNumber |= UDN_LOWSPEED_PORT;
        }
        g_DeviceTree.m_TimerReason = USBD_TIMER_REASON_CONTINUE_STAGE1;
        due.QuadPart = -100000;
        KeSetTimer(&g_DeviceTree.m_EnumTimer, due, &g_DeviceTree.m_EnumDpc);
    }
}

// Address: 0x001C00AF
// Status: matching
void __fastcall USBD_fDeviceEnumStage1(IUsbDevice *Device)
{
    PVOID hcd = Device->m_HostController->HcdExtension;

    g_DeviceTree.m_EnumStage = USBD_ENUM_STAGE_1;
    if (g_DeviceTree.m_DeviceRemoved) {
        USBD_DeviceAbortEnum(NULL, Device);
        return;
    }
    USB_BUILD_OPEN_ENDPOINT(&EnumUrb.OpenEndpoint, 0, USB_ENDPOINT_TYPE_CONTROL, 8, 0);
    EnumUrb.OpenEndpoint.LowSpeed = Device->GetLowSpeed();
    EnumUrb.OpenEndpoint.FunctionAddress = 0;
    HCD_SubmitRequest(hcd, &EnumUrb);
    Device->m_DefaultEndpoint = EnumUrb.OpenEndpoint.EndpointHandle;
    EnumUrb.Header.Length = sizeof(URB_CONTROL_TRANSFER);
    EnumUrb.Header.Function = URB_FUNCTION_CONTROL_TRANSFER;
    EnumUrb.Header.CompleteProc = (PURB_COMPLETE_PROC)USBD_DeviceEnumStage2;
    EnumUrb.Header.CompleteContext = Device;
    EnumUrb.ControlTransfer.EndpointHandle = Device->m_DefaultEndpoint;
    EnumUrb.ControlTransfer.TransferBuffer = &g_DeviceTree.m_DeviceDescriptor;
    EnumUrb.ControlTransfer.TransferBufferLength = sizeof(USB_DEVICE_DESCRIPTOR8);
    EnumUrb.ControlTransfer.TransferDirection = USB_TRANSFER_DIRECTION_IN;
    EnumUrb.ControlTransfer.ShortTransferOK = FALSE;
    EnumUrb.ControlTransfer.InterruptDelay = USBD_DELAY_INTERRUPT_0_MS;
    EnumUrb.ControlTransfer.SetupPacket.bmRequestType = USB_DEVICE_TO_HOST;
    EnumUrb.ControlTransfer.SetupPacket.bRequest = USB_REQUEST_GET_DESCRIPTOR;
    EnumUrb.ControlTransfer.SetupPacket.wValue = USB_DEVICE_DESCRIPTOR_TYPE << 8;
    EnumUrb.ControlTransfer.SetupPacket.wIndex = 0;
    EnumUrb.ControlTransfer.SetupPacket.wLength = sizeof(USB_DEVICE_DESCRIPTOR8);
    USBD_SetEnumWatchDog();
    HCD_SubmitRequest(hcd, &EnumUrb);
}

// Address: 0x001BFE97
// Status: matching
void __stdcall USBD_DeviceEnumStage2(URB *Urb, IUsbDevice *Device)
{
    USBD_ClearEnumWatchDog();
    g_DeviceTree.m_EnumStage = USBD_ENUM_STAGE_2;
    if (USBD_SUCCESS(Urb->Header.Status) && !g_DeviceTree.m_DeviceRemoved) {
        if (Urb->ControlTransfer.TransferBufferLength >= sizeof(USB_DEVICE_DESCRIPTOR8)
            && g_DeviceTree.m_DeviceDescriptor.bMaxPacketSize0 <= 0x40
            && g_DeviceTree.m_DeviceDescriptor.bDescriptorType == USB_DEVICE_DESCRIPTOR_TYPE
            && (g_DeviceTree.m_DeviceDescriptor.bLength == sizeof(USB_DEVICE_DESCRIPTOR8) || g_DeviceTree.m_DeviceDescriptor.bLength == 0x12)) {
            Device->m_MaxPacket0 = g_DeviceTree.m_DeviceDescriptor.bMaxPacketSize0;
            Device->m_Address = USBD_AllocateUsbAddress(Device->m_HostController);
            EnumUrb.Header.CompleteProc = (PURB_COMPLETE_PROC)USBD_DeviceEnumStage3;
            EnumUrb.ControlTransfer.TransferBuffer = NULL;
            EnumUrb.ControlTransfer.TransferBufferLength = 0;
            EnumUrb.ControlTransfer.SetupPacket.bmRequestType = USB_HOST_TO_DEVICE;
            EnumUrb.ControlTransfer.SetupPacket.bRequest = USB_REQUEST_SET_ADDRESS;
            EnumUrb.ControlTransfer.SetupPacket.wValue = Device->m_Address;
            EnumUrb.ControlTransfer.SetupPacket.wIndex = 0;
            EnumUrb.ControlTransfer.SetupPacket.wLength = 0;
            USBD_SetEnumWatchDog();
            HCD_SubmitRequest(Device->m_HostController->HcdExtension, &EnumUrb);
            return;
        }
        Urb->Header.Status = USBD_STATUS_REQUEST_FAILED;
    }
    USBD_DeviceEnumStage3(Urb, Device);
}

// Address: 0x001BFCCB
// Status: matching
void __stdcall USBD_DeviceEnumStage3(URB *Urb, IUsbDevice *Device)
{
    USBD_ClearEnumWatchDog();
    g_DeviceTree.m_EnumStage = USBD_ENUM_STAGE_3;
    if (USBD_ERROR(Urb->Header.Status) || g_DeviceTree.m_DeviceRemoved) {
        EnumUrb.Header.CompleteProc = (PURB_COMPLETE_PROC)USBD_DeviceAbortEnum;
    } else {
        EnumUrb.Header.CompleteProc = (PURB_COMPLETE_PROC)USBD_DeviceEnumStagePre4;
    }
    EnumUrb.Header.Length = sizeof(URB_CLOSE_ENDPOINT);
    EnumUrb.Header.Function = URB_FUNCTION_CLOSE_ENDPOINT;
    HCD_SubmitRequest(Device->m_HostController->HcdExtension, &EnumUrb);
    Device->m_DefaultEndpoint = NULL;
}

// Address: 0x001BF866
// Status: matching
void __stdcall USBD_DeviceEnumStagePre4(URB *Urb, IUsbDevice *Device)
{
    LARGE_INTEGER due;

    due.QuadPart = -20000;
    g_DeviceTree.m_EnumStage = USBD_ENUM_STAGE_PRE4;
    g_DeviceTree.m_TimerReason = USBD_TIMER_REASON_CONTINUE_STAGE4;
    KeSetTimer(&g_DeviceTree.m_EnumTimer, due, &g_DeviceTree.m_EnumDpc);
}

// Address: 0x001C0265
// Status: matching
void __fastcall USBD_fDeviceEnumStage4(URB *Urb, IUsbDevice *Device)
{
    PNP_CLASS_ID classId;
    PVOID hcd;

    g_DeviceTree.m_EnumStage = USBD_ENUM_STAGE_4;
    if (g_DeviceTree.m_DeviceRemoved) {
        USBD_DeviceAbortEnum(NULL, Device);
        return;
    }
    if (g_DeviceTree.m_DeviceDescriptor.bDeviceClass != 0) {
        Device->m_Type = (g_DeviceTree.m_DeviceDescriptor.bDeviceClass == USB_DEVICE_CLASS_HUB) ? UDN_TYPE_HUB : UDN_TYPE_FUNCTION;
        classId.USB.bClassSpecificType = 0x81;
        classId.USB.bClass = g_DeviceTree.m_DeviceDescriptor.bDeviceClass;
        classId.USB.bSubClass = g_DeviceTree.m_DeviceDescriptor.bDeviceSubClass;
        classId.USB.bProtocol = g_DeviceTree.m_DeviceDescriptor.bDeviceProtocol;
        USBD_LoadClassDriver(Device, classId);
        return;
    }
    USB_BUILD_OPEN_ENDPOINT(&EnumUrb.OpenEndpoint, 0, USB_ENDPOINT_TYPE_CONTROL, g_DeviceTree.m_DeviceDescriptor.bMaxPacketSize0, 0);
    EnumUrb.OpenEndpoint.LowSpeed = Device->GetLowSpeed();
    EnumUrb.OpenEndpoint.FunctionAddress = Device->m_Address;
    hcd = Device->m_HostController->HcdExtension;
    HCD_SubmitRequest(hcd, &EnumUrb);
    Device->m_DefaultEndpoint = EnumUrb.OpenEndpoint.EndpointHandle;
    EnumUrb.Header.Length = sizeof(URB_CONTROL_TRANSFER);
    EnumUrb.Header.Function = URB_FUNCTION_CONTROL_TRANSFER;
    EnumUrb.Header.CompleteProc = (PURB_COMPLETE_PROC)USBD_DeviceEnumStage5;
    EnumUrb.Header.CompleteContext = Device;
    EnumUrb.ControlTransfer.EndpointHandle = Device->m_DefaultEndpoint;
    EnumUrb.ControlTransfer.TransferBuffer = g_DeviceTree.m_ConfigurationDescriptorBuffer;
    EnumUrb.ControlTransfer.TransferBufferLength = sizeof(g_DeviceTree.m_ConfigurationDescriptorBuffer);
    EnumUrb.ControlTransfer.TransferDirection = USB_TRANSFER_DIRECTION_IN;
    EnumUrb.ControlTransfer.ShortTransferOK = TRUE;
    EnumUrb.ControlTransfer.InterruptDelay = USBD_DELAY_INTERRUPT_0_MS;
    EnumUrb.ControlTransfer.SetupPacket.bmRequestType = USB_DEVICE_TO_HOST;
    EnumUrb.ControlTransfer.SetupPacket.bRequest = USB_REQUEST_GET_DESCRIPTOR;
    EnumUrb.ControlTransfer.SetupPacket.wValue = USB_CONFIGURATION_DESCRIPTOR_TYPE << 8;
    EnumUrb.ControlTransfer.SetupPacket.wIndex = 0;
    EnumUrb.ControlTransfer.SetupPacket.wLength = sizeof(g_DeviceTree.m_ConfigurationDescriptorBuffer);
    USBD_SetEnumWatchDog();
    HCD_SubmitRequest(Device->m_HostController->HcdExtension, &EnumUrb);
}

// Address: 0x001C01AC
// Status: matching
// Each failure calls USBD_DeviceEnumStage3 and returns; VC7 merges the three calls into one,
// but the parameter references of the copies still make /O1 choose the ebp frame of the
// original (the frame without locals). The descriptor is read through a
// USB_CONFIGURATION_DESCRIPTOR view (wTotalLength twice: a 16-bit load, as in the original).
void __stdcall USBD_DeviceEnumStage5(URB *Urb, IUsbDevice *Device)
{
    USBD_ClearEnumWatchDog();
    g_DeviceTree.m_EnumStage = USBD_ENUM_STAGE_5;
    if (USBD_SUCCESS(Urb->Header.Status) && !g_DeviceTree.m_DeviceRemoved) {
        USB_CONFIGURATION_DESCRIPTOR *configurationDescriptor = (USB_CONFIGURATION_DESCRIPTOR *)g_DeviceTree.m_ConfigurationDescriptorBuffer;

        if (configurationDescriptor->wTotalLength > sizeof(g_DeviceTree.m_ConfigurationDescriptorBuffer)) {
            g_DeviceTree.m_RetryCount = 0;
            Urb->Header.Status = USBD_STATUS_UNSUPPORTED_DEVICE;
            USBD_DeviceEnumStage3(Urb, Device);
            return;
        } else if (configurationDescriptor->wTotalLength != Urb->ControlTransfer.TransferBufferLength) {
            Urb->Header.Status = USBD_STATUS_ERROR;
            USBD_DeviceEnumStage3(Urb, Device);
            return;
        } else {
            EnumUrb.Header.CompleteProc = (PURB_COMPLETE_PROC)USBD_DeviceEnumStage6;
            EnumUrb.ControlTransfer.TransferBuffer = NULL;
            EnumUrb.ControlTransfer.TransferBufferLength = 0;
            EnumUrb.ControlTransfer.SetupPacket.bmRequestType = USB_HOST_TO_DEVICE;
            EnumUrb.ControlTransfer.SetupPacket.bRequest = USB_REQUEST_SET_CONFIGURATION;
            EnumUrb.ControlTransfer.SetupPacket.wValue = configurationDescriptor->bConfigurationValue;

            EnumUrb.ControlTransfer.SetupPacket.wIndex = 0;
            EnumUrb.ControlTransfer.SetupPacket.wLength = 0;
            USBD_SetEnumWatchDog();
            HCD_SubmitRequest(Device->m_HostController->HcdExtension, &EnumUrb);
            return;
        }
    }
    USBD_DeviceEnumStage3(Urb, Device);
}

// Address: 0x001BFF72
// Status: matching
// SET_CONFIGURATION completed: find the first interface descriptor; a composite
// device (several interfaces, composite nodes available) gets one child node per
// interface and the first child is loaded; otherwise the device itself
// is handed to its class driver. The child loop checks the composite
// limit at the top of each pass, as the original does (cmp against i in ebx).
void __stdcall USBD_DeviceEnumStage6(URB *Urb, IUsbDevice *Device)
{
    USBD_ClearEnumWatchDog();
    g_DeviceTree.m_EnumStage = USBD_ENUM_STAGE_6;
    if (USBD_SUCCESS(Urb->Header.Status) && !g_DeviceTree.m_DeviceRemoved) {
        USB_CONFIGURATION_DESCRIPTOR *configurationDescriptor = (USB_CONFIGURATION_DESCRIPTOR *)g_DeviceTree.m_ConfigurationDescriptorBuffer;
        UCHAR *currentParseLocation;
        PNP_CLASS_ID classId;
        ULONG i;

        Device->m_DataToggleBits = 0;
        currentParseLocation = g_DeviceTree.m_ConfigurationDescriptorBuffer;
        do {
            currentParseLocation += ((USB_INTERFACE_DESCRIPTOR *)currentParseLocation)->bLength;
            if (currentParseLocation >= g_DeviceTree.m_ConfigurationDescriptorBuffer + sizeof(g_DeviceTree.m_ConfigurationDescriptorBuffer)
                || ((USB_INTERFACE_DESCRIPTOR *)currentParseLocation)->bLength == 0) {
                g_DeviceTree.m_RetryCount = 0;
                Urb->Header.Status = USBD_STATUS_UNSUPPORTED_DEVICE;
                USBD_DeviceEnumStage3(Urb, Device);
                return;
            }
        } while (((USB_INTERFACE_DESCRIPTOR *)currentParseLocation)->bDescriptorType != USB_INTERFACE_DESCRIPTOR_TYPE);
        g_DeviceTree.m_InterfaceDescriptor = (USB_INTERFACE_DESCRIPTOR *)currentParseLocation;
        if (configurationDescriptor->bNumInterfaces != 1 && g_DeviceTree.m_MaxCompositeInterfaces != 0) {
            Device->m_Type = UDN_TYPE_COMPOSITE_FUNCTION;
            Device->m_FirstChild = UDN_INVALID_NODE_INDEX;
            for (i = 0; i < configurationDescriptor->bNumInterfaces; i++) {
                IUsbDevice *child;

                if (g_DeviceTree.m_MaxCompositeInterfaces <= i) {
                    break;
                }
                child = g_DeviceTree.AllocDevice();
                if (!child) {
                    break;
                }
                child->m_Type = UDN_TYPE_INTERFACE;
                child->m_PortNumber = (Device->m_PortNumber & UDN_LOWSPEED_PORT) | (UCHAR)(i + 1);
                child->m_Address = Device->m_Address;
                child->m_DefaultEndpoint = Device->m_DefaultEndpoint;
                child->m_HostController = Device->m_HostController;
                child->m_MaxPacket0 = Device->m_MaxPacket0;
                Device->InsertChild(child);
            }
            Device->m_DefaultEndpoint = NULL;
            Device = Device->GetFirstChild();
        } else {
            Device->m_Type = UDN_TYPE_INTERFACE_FUNCTION;
        }
        Device->m_bInterfaceNumber = g_DeviceTree.m_InterfaceDescriptor->bInterfaceNumber;
        classId.USB.bClassSpecificType = 0x82;
        classId.USB.bClass = g_DeviceTree.m_InterfaceDescriptor->bInterfaceClass;
        classId.USB.bSubClass = g_DeviceTree.m_InterfaceDescriptor->bInterfaceSubClass;
        classId.USB.bProtocol = g_DeviceTree.m_InterfaceDescriptor->bInterfaceProtocol;
        USBD_LoadClassDriver(Device, classId);
    } else {
        USBD_DeviceEnumStage3(Urb, Device);
    }
}

// Address: 0x001BFD30
// Status: matching
// Statement structure from the line table of the retail tree.obj (XDK 4361 xapilib.lib,
// CodeView): device = this and CompleteProc = USBD_DeviceEnumNextPending are set before
// the type 5 test (CompleteProc is a frame local of the debug build, ebx in retail), the
// failing non-hub case only replaces CompleteProc, and the interface fields are read
// through g_DeviceTree.m_InterfaceDescriptor (reloaded after the sibling store).
void IUsbDevice::AddComplete(LONG Status)
{
    g_DeviceTree.m_EnumStage = USBD_ENUM_STAGE_ADD_COMPLETE;
    if (Status == USBD_STATUS_UNSUPPORTED_DEVICE) {
        m_ClassDriver = NULL;
    } else if (m_ClassSpecificType != 0xFF) {
        XPP_DEVICE_TYPE *type = m_ClassDriver->DeviceTypes[m_ClassSpecificType];
        if (type) {
            XdReportDeviceInsertionRemoval(type, m_ExternalPort, TRUE);
        }
    }
    if (m_Type == UDN_TYPE_FUNCTION || m_Type == UDN_TYPE_HUB) {
        if (USBD_ERROR(Status)) {
            if (!m_ClassDriver) g_DeviceTree.m_RetryCount = 0;
            USBD_DeviceAbortEnum(NULL, this);
        } else {
            USBD_DeviceEnumNextPending(NULL, this);
        }
    } else {
        PVOID endpointHandle = m_DefaultEndpoint;
        IUsbDevice *device;
        void (__stdcall *CompleteProc)(URB *, IUsbDevice *);

        m_DefaultEndpoint = NULL;
        device = this;
        CompleteProc = USBD_DeviceEnumNextPending;
        if (m_Type == UDN_TYPE_INTERFACE) {
            IUsbDevice *sibling = GetSibling();
            if (sibling) {
                UCHAR *currentParseLocation = (UCHAR *)g_DeviceTree.m_InterfaceDescriptor;
                PNP_CLASS_ID classId;

                do {
                    currentParseLocation += currentParseLocation[0];
                } while (((USB_INTERFACE_DESCRIPTOR *)currentParseLocation)->bDescriptorType != USB_INTERFACE_DESCRIPTOR_TYPE);
                g_DeviceTree.m_InterfaceDescriptor = (USB_INTERFACE_DESCRIPTOR *)currentParseLocation;
                sibling->m_bInterfaceNumber = g_DeviceTree.m_InterfaceDescriptor->bInterfaceNumber;
                classId.USB.bClass = g_DeviceTree.m_InterfaceDescriptor->bInterfaceClass;
                classId.USB.bSubClass = g_DeviceTree.m_InterfaceDescriptor->bInterfaceSubClass;
                classId.USB.bProtocol = g_DeviceTree.m_InterfaceDescriptor->bInterfaceProtocol;
                classId.USB.bClassSpecificType = 0x82;
                USBD_LoadClassDriver(sibling, classId);
                return;
            }
            device = GetParent();
        } else if (USBD_ERROR(Status)) {
            if (!m_ClassDriver) g_DeviceTree.m_RetryCount = 0;
            CompleteProc = USBD_DeviceAbortEnum;
        }
        EnumUrb.Header.CompleteContext = device;
        EnumUrb.Header.Length = sizeof(URB_CLOSE_ENDPOINT);
        EnumUrb.Header.Function = URB_FUNCTION_CLOSE_ENDPOINT;
        EnumUrb.Header.CompleteProc = (PURB_COMPLETE_PROC)CompleteProc;
        EnumUrb.CloseEndpoint.EndpointHandle = endpointHandle;
        HCD_SubmitRequest(device->m_HostController->HcdExtension, &EnumUrb);
    }
}

// Address: 0x001BFC5E
// Status: matching
void __stdcall USBD_DeviceAbortEnum(URB *Urb, IUsbDevice *Device)
{
    IUsbDevice *parent;

    g_DeviceTree.m_EnumStage = USBD_ENUM_STAGE_ABORT;
    if (!g_DeviceTree.m_DeviceRemoved) {
        parent = Device->GetParent();
        if (parent->m_Type == UDN_TYPE_ROOT_HUB) {
            HCD_DisableRootHubPort(Device->m_HostController->HcdExtension, Device->GetHubPort());
            Device->DisableComplete(USBD_STATUS_SUCCESS, Device);
        } else {
            USBHUB_DisableResetPort(parent, Device->GetHubPort(), Device, TRUE);
        }
    } else {
        g_DeviceTree.m_RetryCount = 0;
        USBD_fDeviceAbortEnum2(Device);
    }
}

// Address: 0x001BFC2B
// Status: matching
void IUsbDevice::DisableComplete(LONG status, PVOID Context)
{
    IUsbDevice *device = (IUsbDevice *)Context;

    g_DeviceTree.m_EnumStage = USBD_ENUM_STAGE_DISABLE_COMPLETE;
    if (USBD_ERROR(status)) {
        if (!g_DeviceTree.m_DeviceRemoved) {
            device->m_Address = 0;
        }
    }
    if (g_DeviceTree.m_DeviceRemoved) {
        g_DeviceTree.m_RetryCount = 0;
    }
    USBD_fDeviceAbortEnum2(device);
}

// Address: 0x001BFB97
// Status: matching
void __fastcall USBD_fDeviceAbortEnum2(IUsbDevice *Device)
{
    UCHAR retry = 0;
    UCHAR port = 0;
    IUsbDevice *parent = NULL;

    g_DeviceTree.m_EnumStage = USBD_ENUM_STAGE_ABORT2;
    if (!g_DeviceTree.m_DeviceRemoved) {
        parent = Device->GetParent();
        parent->RemoveChild(Device);
        if (g_DeviceTree.m_RetryCount) {
            retry = g_DeviceTree.m_RetryCount;
            port = Device->GetHubPort();
        }
    }
    if (Device->m_Address) {
        USBD_FreeUsbAddress(Device->m_HostController, Device->m_Address);
    }
    g_DeviceTree.FreeDevice(Device);
    if (retry) {
        retry--;
        parent->DeviceConnected(port, retry);
    }
    g_DeviceTree.m_DeviceRemoved = FALSE;
    USBD_DeviceEnumNextPending(NULL, Device);
}

// Address: 0x001BFA3A
// Status: matching
void __stdcall USBD_DeviceEnumNextPending(URB *Urb, IUsbDevice *Device)
{
    IUsbDevice *next;

    if (g_DeviceTree.m_DeviceRemoved) {
        USBD_CompleteDeviceDisconnected(Device);
    }
    next = g_DeviceTree.m_FirstPendingEnum;
    g_DeviceTree.m_DeviceRemoved = FALSE;
    if (next == NULL) {
        g_DeviceTree.m_CurrentEnum = NULL;
        g_DeviceTree.m_InProgress = FALSE;
    } else {
        g_DeviceTree.m_CurrentEnum = next;
        g_DeviceTree.m_FirstPendingEnum = next->m_NextPending;
        g_DeviceTree.m_RetryCount = next->m_Address;
        g_DeviceTree.m_EnumStage = USBD_ENUM_STAGE_PRE0;
        next->m_Type = UDN_TYPE_ENUMERATING;
        g_DeviceTree.m_CurrentEnum->m_NextPending = NULL;
        g_DeviceTree.m_CurrentEnum->m_Address = 0;
        LARGE_INTEGER now;
        now.QuadPart = KeQueryInterruptTime();
        if (now.QuadPart > g_DeviceTree.m_CurrentEnum->m_EarliestEnumTime.QuadPart) {
            USBD_DeviceEnumStage0();
        } else {
            g_DeviceTree.m_TimerReason = USBD_TIMER_REASON_STAGE0;
            KeSetTimer(&g_DeviceTree.m_EnumTimer, g_DeviceTree.m_CurrentEnum->m_EarliestEnumTime, &g_DeviceTree.m_EnumDpc);
        }
    }
}

// Address: 0x001BFC18
// Status: matching
extern "C" void __stdcall USBD_DeviceDisconnected(PVOID HcdExtension, UCHAR PortNumber)
{
    USBD_HOST_CONTROLLER *hostController = USBD_HostControllerFromHCDExtension(HcdExtension);

    hostController->RootHub->DeviceDisconnected((UCHAR)PortNumber);
}

// Address: 0x001BFADB
// Status: matching
void IUsbDevice::DeviceDisconnected(UCHAR PortNumber)
{
    IUsbDevice *child = FindChild(PortNumber);

    if (child) {
        RemoveChild(child);
        if (child->m_Type == UDN_TYPE_PENDING_ENUM) {
            IUsbDevice *p = g_DeviceTree.m_FirstPendingEnum;
            if (p == child) {
                g_DeviceTree.m_FirstPendingEnum = child->m_NextPending;
            } else {
                while (child != p->m_NextPending) {
                    p = p->m_NextPending;
                }
                p->m_NextPending = child->m_NextPending;
            }
            child->m_NextPending = NULL;
            g_DeviceTree.FreeDevice(child);
        } else if (g_DeviceTree.m_InProgress && g_DeviceTree.m_CurrentEnum == child) {
            g_DeviceTree.m_DeviceRemoved = TRUE;
        } else {
            USBD_CompleteDeviceDisconnected(child);
        }
    }
}

// Address: 0x001BF9E8
// Status: matching
void __stdcall USBD_CompleteDeviceDisconnected(IUsbDevice *Device)
{
    if (Device->m_Type == UDN_TYPE_COMPOSITE_FUNCTION) {
        IUsbDevice *child = Device->GetFirstChild();
        while (child) {
            IUsbDevice *next = child->GetSibling();
            if (child->m_ClassDriver) {
                child->m_ClassDriver->RemoveDevice(child);
            } else {
                child->RemoveComplete();
            }
            child = next;
        }
    } else if (Device->m_ClassDriver) {
        Device->m_ClassDriver->RemoveDevice(Device);
    } else {
        Device->RemoveComplete();
    }
}

// Address: 0x001BF972
// Status: matching
void IUsbDevice::RemoveComplete()
{
    IUsbDevice *parent;

    if (m_ClassSpecificType != 0xFF) {
        XPP_DEVICE_TYPE *type = m_ClassDriver->DeviceTypes[m_ClassSpecificType];
        if (type) {
            XdReportDeviceInsertionRemoval(type, m_ExternalPort, FALSE);
        }
    }
    if (m_Type == UDN_TYPE_INTERFACE) {
        parent = GetParent();
        if (!parent->RemoveChild(this)) {
            USBD_FreeUsbAddress(parent->m_HostController, parent->m_Address);
            g_DeviceTree.FreeDevice(parent);
        }
    } else if (m_Address) {
        USBD_FreeUsbAddress(m_HostController, m_Address);
    }
    g_DeviceTree.FreeDevice(this);
}

// Address: 0x001BFB52
// Status: matching
void IUsbDevice::DeviceNotResponding()
{
    IUsbDevice *device;
    IUsbDevice *parent;
    UCHAR port;

    if (m_Type == UDN_TYPE_INTERFACE) {
        device = GetParent();
    } else {
        device = this;
    }
    parent = device->GetParent();
    if (parent) {
        port = device->GetHubPort();
        parent->DeviceDisconnected(port);
        parent->DeviceConnected(port, 5);
    }
}

// Address: 0x001BFE63
// Status: matching
void __fastcall USBD_LoadClassDriver(IUsbDevice *Device, PNP_CLASS_ID ClassId)
{
    Device->SetExternalPort();
    if (Device->m_ExternalPort != UDN_NO_EXTERNAL_PORT) {
        Device->m_ClassDriver = USBD_FindClassDriver(ClassId);
        if (Device->m_ClassDriver) {
            Device->m_ClassDriver->AddDevice(Device);
        } else {
            Device->AddComplete(USBD_STATUS_UNSUPPORTED_DEVICE);
        }
    } else {
        Device->AddComplete(USBD_STATUS_UNSUPPORTED_DEVICE);
    }
}

// Address: 0x001BF891
// Status: matching
UCHAR __fastcall USBD_AllocateUsbAddress(USBD_HOST_CONTROLLER *HostController)
{
    UCHAR address;
    UCHAR index = 0;
    ULONG mask = 1;

    for (address = 1; address < 0x80; address++) {
        if (!(HostController->AddressList[index] & mask)) {
            HostController->AddressList[index] |= mask;
            break;
        }
        mask <<= 1;
        if (mask == 0) {
            index++;
            mask = 1;
        }
    }
    address &= 0x7F;
    return address;
}

// Address: 0x001BF8C2
// Status: matching
void __fastcall USBD_FreeUsbAddress(USBD_HOST_CONTROLLER *HostController, UCHAR Address)
{
    UCHAR index = 0;

    Address--;
    while (Address > 0x1F) {
        index++;
        Address -= 0x20;
    }
    HostController->AddressList[index] &= ~(1 << Address);
}
