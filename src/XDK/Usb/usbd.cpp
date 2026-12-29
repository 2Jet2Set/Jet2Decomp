// CompileFlags: /O1giy /Gz /Gy
/* USBD usbd.c: USB core entry points (host controller creation, URB completion,
   bandwidth calculation, class driver lookup).
   Hand decompiled from the 4134 XBE; names, layouts and signatures from the XDK
   4361 debug library. */
#include "segments.h"
#include "usbd.h"

// Address: 0x00264854
UCHAR GLOBAL_HostControllerCount;

// The class driver descriptions are collected by the linker between these two
// markers (one pointer per driver: MU, XID, XID_1 and the hub).
extern "C" USB_CLASS_DRIVER_DESCRIPTION *USBD_BeginClassDescriptionTable;
extern "C" USB_CLASS_DRIVER_DESCRIPTION *USBD_EndClassDescriptionTable[3];

// The stack's own objects live in the kernel's pool.
static __inline void *__cdecl operator new(size_t memSize)
{
    return ExAllocatePool(memSize);
}

static __inline void __cdecl operator delete(void *buffer)
{
    ExFreePool(buffer);
}

#pragma code_seg(".XPPCINIT")
// Address: 0x001BCBCC
// Status: matching
extern "C" void __stdcall USBD_Init(ULONG dwPreallocTypeCount, XDEVICE_PREALLOC_TYPE *PreallocTypes)
{
    IUsbInit *pUsbInit;
    USB_CLASS_DRIVER_DESCRIPTION **driver;

    pUsbInit = new IUsbInit(dwPreallocTypeCount, PreallocTypes);
    for (driver = &USBD_BeginClassDescriptionTable + 1; driver < USBD_EndClassDescriptionTable; driver++) {
        if (*driver != NULL) {
            (*driver)->Init(pUsbInit);
        }
    }
    pUsbInit->Process();
    HCD_DriverEntry(pUsbInit->GetHcdResourcePtr());
    g_DeviceTree.Init(pUsbInit->GetNodeCount(), pUsbInit->GetMaxCompositeInterfaces());
    delete pUsbInit;
    GLOBAL_HostControllerCount = 0;
    HCD_EnumHardware();
}

// Address: 0x001BCC5A
// Status: matching
extern "C" void __stdcall USBD_NewHostController(PCI_DEVICE_DESCRIPTOR *PciDevice, ULONG HcdDeviceExtensionSize)
{
    ULONG size = HcdDeviceExtensionSize + sizeof(USBD_HOST_CONTROLLER) - sizeof(ULONG);
    USBD_HOST_CONTROLLER *hostController = (USBD_HOST_CONTROLLER *)ExAllocatePool(size);

    if (hostController) {
        memset(hostController, 0, size);
        GLOBAL_HostControllerCount++;
        hostController->ControllerNumber = GLOBAL_HostControllerCount;
        hostController->RootHub = g_DeviceTree.AllocDevice();
        hostController->RootHub->m_Type = 0;
        hostController->RootHub->m_FirstChild = 0x80;
        hostController->RootHub->m_Parent = 0x80;
        hostController->RootHub->m_Sibling = 0x80;
        hostController->RootHub->m_HostController = hostController;
        HCD_NewHostController(hostController->HcdExtension, hostController->ControllerNumber, PciDevice);
    }
}
#pragma code_seg(".XPPCODE")

// Address: 0x001BE9D9
// Status: matching
// Symbol: ??0IUsbInit@@QAE@KPAU_XDEVICE_PREALLOC_TYPE@@@Z

// Address: 0x001BEA33
// Status: matching
// Symbol: ?AllocDevice@CDeviceTree@@QAEPAVIUsbDevice@@XZ

// Address: 0x001BEA83
// Status: matching
extern "C" void __stdcall USBD_CompleteRequest(URB *Urb)
{
    if (Urb->Header.CompleteProc) {
        Urb->Header.CompleteProc(Urb, Urb->Header.CompleteContext);
    }
}

// Address: 0x001BEA97
// Status: matching
extern "C" USHORT __stdcall USBD_CalculateUsbBandwidth(USHORT MaxPacketSize, UCHAR EndpointType, UCHAR LowSpeed)
{
    ULONG overhead[4] = { 0, 9, 0, 13 };
    ULONG bandwidth;

    bandwidth = (MaxPacketSize + overhead[EndpointType]) * 56 / 6;
    if (overhead[EndpointType] == 0) {
        bandwidth = 0;
    }
    if (LowSpeed) {
        bandwidth <<= 3;
    }
    return (USHORT)bandwidth;
}

// Address: 0x001BEAE0
// Status: matching
USB_CLASS_DRIVER_DESCRIPTION *__stdcall USBD_FindClassDriver(PNP_CLASS_ID ClassId)
{
    USB_CLASS_DRIVER_DESCRIPTION **entry;

    for (entry = &USBD_BeginClassDescriptionTable + 1; entry < USBD_EndClassDescriptionTable; entry++) {
        if (*entry && ClassId.USB.bClass == (*entry)->ClassId.USB.bClass
            && ClassId.USB.bClassSpecificType == (*entry)->ClassId.USB.bClassSpecificType) {
            return *entry;
        }
    }
    return NULL;
}

#pragma data_seg(".XPP$ClassA")
// Address: 0x001BC7C0
USB_CLASS_DRIVER_DESCRIPTION *USBD_BeginClassDescriptionTable = NULL;
#pragma data_seg(".XPP$ClassZ")
// Address: 0x001BC7D4
USB_CLASS_DRIVER_DESCRIPTION *USBD_EndClassDescriptionTable[3] = { NULL, NULL, NULL };
#pragma data_seg()
