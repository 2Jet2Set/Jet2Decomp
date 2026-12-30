/* The USB bus driver, as its class drivers and the host controller's driver see it: the
   descriptors that a device tells, the requests, the tree of the devices and the enumeration.
   The names of the structures and their members are those of the XDK 4361's debug library; the
   status codes, functions, macros and request types are those of usb.h and usb100.h. */
#ifndef JSRF_USBD_H
#define JSRF_USBD_H

#include "../ntos.h"
#include <xtl.h>

typedef struct _USB_DEVICE_DESCRIPTOR8 {
    UCHAR bLength;
    UCHAR bDescriptorType;
    USHORT bcdUSB;
    UCHAR bDeviceClass;
    UCHAR bDeviceSubClass;
    UCHAR bDeviceProtocol;
    UCHAR bMaxPacketSize0;
} USB_DEVICE_DESCRIPTOR8;

typedef struct _USB_DEVICE_DESCRIPTOR {
    UCHAR bLength;
    UCHAR bDescriptorType;
    USHORT bcdUSB;
    UCHAR bDeviceClass;
    UCHAR bDeviceSubClass;
    UCHAR bDeviceProtocol;
    UCHAR bMaxPacketSize0;
    USHORT idVendor;
    USHORT idProduct;
    USHORT bcdDevice;
    UCHAR iManufacturer;
    UCHAR iProduct;
    UCHAR iSerialNumber;
    UCHAR bNumConfigurations;
} USB_DEVICE_DESCRIPTOR;

typedef struct _USB_CONFIGURATION_DESCRIPTOR {
    UCHAR bLength;
    UCHAR bDescriptorType;
    USHORT wTotalLength;
    UCHAR bNumInterfaces;
    UCHAR bConfigurationValue;
    UCHAR iConfiguration;
    UCHAR bmAttributes;
    UCHAR MaxPower;
} USB_CONFIGURATION_DESCRIPTOR;

typedef struct _USB_INTERFACE_DESCRIPTOR {
    UCHAR bLength;
    UCHAR bDescriptorType;
    UCHAR bInterfaceNumber;
    UCHAR bAlternateSetting;
    UCHAR bNumEndpoints;
    UCHAR bInterfaceClass;
    UCHAR bInterfaceSubClass;
    UCHAR bInterfaceProtocol;
    UCHAR iInterface;
} USB_INTERFACE_DESCRIPTOR;

#pragma pack(push, 1)
typedef struct _USB_ENDPOINT_DESCRIPTOR {
    UCHAR bLength;
    UCHAR bDescriptorType;
    UCHAR bEndpointAddress;
    UCHAR bmAttributes;
    USHORT wMaxPacketSize;
    UCHAR bInterval;
} USB_ENDPOINT_DESCRIPTOR;

typedef struct _USB_CONTROL_SETUP_PACKET {
    UCHAR bmRequestType;
    UCHAR bRequest;
    USHORT wValue;
    USHORT wIndex;
    USHORT wLength;
} USB_CONTROL_SETUP_PACKET;
#pragma pack(pop)

typedef union _PNP_CLASS_ID {
    LONG AsLong;
    struct {
        UCHAR bClassSpecificType;
        UCHAR bClass;
        UCHAR bSubClass;
        UCHAR bProtocol;
    } USB;
} PNP_CLASS_ID;

/* usb100.h */
#define USB_DEVICE_DESCRIPTOR_TYPE                0x01
#define USB_CONFIGURATION_DESCRIPTOR_TYPE         0x02
#define USB_INTERFACE_DESCRIPTOR_TYPE             0x04
#define USB_DEVICE_CLASS_HUB                      0x09
#define USB_ENDPOINT_TYPE_CONTROL                 0x00
#define USB_ENDPOINT_TYPE_ISOCHRONOUS             0x01
#define USB_ENDPOINT_TYPE_BULK                    0x02
#define USB_ENDPOINT_TYPE_INTERRUPT               0x03
/* the bit of an endpoint's address that is set for IN */
#define USB_ENDPOINT_DIRECTION_MASK               0x80
#define USB_REQUEST_GET_STATUS                    0x00
#define USB_REQUEST_CLEAR_FEATURE                 0x01
#define USB_REQUEST_SET_FEATURE                   0x03
#define USB_REQUEST_SET_ADDRESS                   0x05
#define USB_REQUEST_GET_DESCRIPTOR                0x06
#define USB_REQUEST_SET_CONFIGURATION             0x09
#define USB_FEATURE_ENDPOINT_STALL                0x0000

typedef LONG USBD_STATUS;

/* A status: the top bit is an error, the bit under it a request that is not done or an endpoint that stands still. */
#define USBD_SUCCESS(Status) ((USBD_STATUS)(Status) >= 0)
#define USBD_ERROR(Status) ((USBD_STATUS)(Status) < 0)

#define USBD_STATUS_SUCCESS                  ((USBD_STATUS)0x00000000L)
#define USBD_STATUS_PENDING                  ((USBD_STATUS)0x40000000L)
#define USBD_STATUS_HALTED                   ((USBD_STATUS)0xC0000000L)
#define USBD_STATUS_ERROR                    ((USBD_STATUS)0x80000000L)

/* From the controller: its condition codes, with the endpoint halted */
#define USBD_STATUS_CRC                      ((USBD_STATUS)0xC0000001L)
#define USBD_STATUS_BTSTUFF                  ((USBD_STATUS)0xC0000002L)
#define USBD_STATUS_DATA_TOGGLE_MISMATCH     ((USBD_STATUS)0xC0000003L)
#define USBD_STATUS_STALL_PID                ((USBD_STATUS)0xC0000004L)
#define USBD_STATUS_DEV_NOT_RESPONDING       ((USBD_STATUS)0xC0000005L)
#define USBD_STATUS_PID_CHECK_FAILURE        ((USBD_STATUS)0xC0000006L)
#define USBD_STATUS_UNEXPECTED_PID           ((USBD_STATUS)0xC0000007L)
#define USBD_STATUS_DATA_OVERRUN             ((USBD_STATUS)0xC0000008L)
#define USBD_STATUS_DATA_UNDERRUN            ((USBD_STATUS)0xC0000009L)
#define USBD_STATUS_RESERVED1                ((USBD_STATUS)0xC000000AL)
#define USBD_STATUS_RESERVED2                ((USBD_STATUS)0xC000000BL)
#define USBD_STATUS_BUFFER_OVERRUN           ((USBD_STATUS)0xC000000CL)
#define USBD_STATUS_BUFFER_UNDERRUN          ((USBD_STATUS)0xC000000DL)
#define USBD_STATUS_NOT_ACCESSED             ((USBD_STATUS)0xC000000EL)
#define USBD_STATUS_FIFO                     ((USBD_STATUS)0xC0000010L)

/* From the drivers */
#define USBD_STATUS_NO_MEMORY                ((USBD_STATUS)0x80000100L)
#define USBD_STATUS_INVALID_URB_FUNCTION     ((USBD_STATUS)0x80000200L)
#define USBD_STATUS_INVALID_PARAMETER        ((USBD_STATUS)0x80000300L)
#define USBD_STATUS_UNSUPPORTED_DEVICE       ((USBD_STATUS)0x80000400L)
#define USBD_STATUS_TRANSFER_TOO_LONG        ((USBD_STATUS)0x80000500L)
#define USBD_STATUS_REQUEST_FAILED           ((USBD_STATUS)0x80000600L)
#define USBD_STATUS_NO_DEVICE                ((USBD_STATUS)0x80000700L)
#define USBD_STATUS_NO_BANDWIDTH             ((USBD_STATUS)0x80000800L)
#define USBD_STATUS_BAD_START_FRAME          ((USBD_STATUS)0xC0000B00L)
#define USBD_STATUS_ISOCH_TOO_MANY_BUFFERS   ((USBD_STATUS)0xC0000D00L)
#define USBD_STATUS_ISOCH_ALREADY_STARTED    ((USBD_STATUS)0xC0000E00L)
#define USBD_STATUS_ISOCH_NOT_STARTED        ((USBD_STATUS)0xC0000F00L)
#define USBD_STATUS_ISOCH_ATTACH_MORE_BUFFERS ((USBD_STATUS)0xC0001000L)
#define USBD_STATUS_CANCELED                 ((USBD_STATUS)0xC000000FL)
#define USBD_STATUS_CANCELING                ((USBD_STATUS)0x40020000L)
#define USBD_STATUS_LOWSPEED                 ((USBD_STATUS)0x01000000L)

/* The function of a request, with a bit for the ones the bus driver takes itself and one for the ones that finish later */
#define URB_FUNCTION_USBD_PROCESSED                 0x80
#define URB_FUNCTION_ASYNCHRONOUS                   0x40
#define URB_FUNCTION_CONTROL_TRANSFER               (0x00 | URB_FUNCTION_ASYNCHRONOUS)
#define URB_FUNCTION_BULK_OR_INTERRUPT_TRANSFER     (0x01 | URB_FUNCTION_ASYNCHRONOUS)
#define URB_FUNCTION_OPEN_ENDPOINT                  0x02
#define URB_FUNCTION_CLOSE_ENDPOINT                 (0x03 | URB_FUNCTION_ASYNCHRONOUS)
#define URB_FUNCTION_GET_ENDPOINT_STATE             0x04
#define URB_FUNCTION_SET_ENDPOINT_STATE             0x05
#define URB_FUNCTION_ABORT_ENDPOINT                 (0x06 | URB_FUNCTION_ASYNCHRONOUS)
#define URB_FUNCTION_GET_FRAME_NUMBER               0x07
#define URB_FUNCTION_OPEN_DEFAULT_ENDPOINT          (URB_FUNCTION_USBD_PROCESSED | URB_FUNCTION_OPEN_ENDPOINT)
#define URB_FUNCTION_CLOSE_DEFAULT_ENDPOINT         (URB_FUNCTION_USBD_PROCESSED | URB_FUNCTION_CLOSE_ENDPOINT)
#define URB_FUNCTION_ISOCH_OPEN_ENDPOINT            0x09
#define URB_FUNCTION_ISOCH_CLOSE_ENDPOINT           (0x0A | URB_FUNCTION_ASYNCHRONOUS)
#define URB_FUNCTION_ISOCH_ATTACH_BUFFER            0x0B
#define URB_FUNCTION_ISOCH_START_TRANSFER           0x0C
#define URB_FUNCTION_ISOCH_STOP_TRANSFER            0x0D

// As the host controller has them in a transfer descriptor (OHCI, the PID of the packet)
#define USB_TRANSFER_DIRECTION_SETUP            0x00
#define USB_TRANSFER_DIRECTION_OUT              0x01
#define USB_TRANSFER_DIRECTION_IN               0x02

/* The state of an endpoint: the first two are what URB_FUNCTION_GET_ENDPOINT_STATE answers, and
   URB_FUNCTION_SET_ENDPOINT_STATE clears the halt unless the first is given */
#define USBD_ENDPOINT_HALTED                    0x00000001
#define USBD_ENDPOINT_TRANSFERS_QUEUED          0x00000002
#define USBD_ENDPOINT_RESET_DATA_TOGGLE         0x00000004
#define USBD_ENDPOINT_SET_DATA_TOGGLE           0x00000008

#define USBD_DELAY_INTERRUPT_0_MS        0

typedef union _URB URB, *PURB;
typedef VOID (__stdcall *PURB_COMPLETE_PROC)(PURB Urb, PVOID Context);

typedef struct _URB_HEADER {
    UCHAR Length;
    UCHAR Function;
    LONG Status;
    void (__stdcall *CompleteProc)(URB *, PVOID);
    PVOID CompleteContext;
} URB_HEADER;

typedef struct _URB_HCD_AREA {
    union {
        USHORT HcdTDCount;
        USHORT HcdOriginalLength;
    };
    USHORT HcdUrbFlags;
    URB *HcdUrbLink;
} URB_HCD_AREA;

typedef struct _URB_CONTROL_TRANSFER {
    URB_HEADER Hdr;
    PVOID EndpointHandle;
    ULONG TransferBufferLength;
    PVOID TransferBuffer;
    UCHAR TransferDirection;
    UCHAR ShortTransferOK;
    UCHAR InterruptDelay;
    UCHAR Padding;
    URB_HCD_AREA Hca;
    USB_CONTROL_SETUP_PACKET SetupPacket;
} URB_CONTROL_TRANSFER, *PURB_CONTROL_TRANSFER;

typedef struct _URB_BULK_OR_INTERRUPT_TRANSFER {
    URB_HEADER Hdr;
    PVOID EndpointHandle;
    ULONG TransferBufferLength;
    PVOID TransferBuffer;
    UCHAR TransferDirection;
    UCHAR ShortTransferOK;
    UCHAR InterruptDelay;
    UCHAR Padding;
    URB_HCD_AREA Hca;
} URB_BULK_OR_INTERRUPT_TRANSFER, *PURB_BULK_OR_INTERRUPT_TRANSFER;

typedef struct _URB_OPEN_ENDPOINT {
    URB_HEADER Hdr;
    PVOID EndpointHandle;
    UCHAR FunctionAddress;
    UCHAR EndpointAddress;
    UCHAR EndpointType;
    UCHAR Interval;
    ULONG *DataToggleBits;
    USHORT MaxPacketSize;
    UCHAR LowSpeed;
} URB_OPEN_ENDPOINT, *PURB_OPEN_ENDPOINT;

typedef struct _URB_CLOSE_ENDPOINT {
    URB_HEADER Hdr;
    PVOID EndpointHandle;
    URB *HcdNextClose;
    ULONG *DataToggleBits;
} URB_CLOSE_ENDPOINT, *PURB_CLOSE_ENDPOINT;

typedef struct _URB_GET_SET_ENDPOINT_STATE {
    URB_HEADER Hdr;
    PVOID EndpointHandle;
    ULONG EndpointState;
} URB_GET_SET_ENDPOINT_STATE, *PURB_GET_SET_ENDPOINT_STATE;

typedef struct _URB_ABORT_ENDPOINT {
    URB_HEADER Hdr;
    PVOID EndpointHandle;
    URB *HcdNextAbort;
} URB_ABORT_ENDPOINT, *PURB_ABORT_ENDPOINT;

typedef struct _URB_RESET_PORT {
    URB_HEADER Hdr;
    UCHAR DeviceNode;
    UCHAR PortNumber;
} URB_RESET_PORT, *PURB_RESET_PORT;

typedef struct _URB_GET_FRAME_NUMBER {
    URB_HEADER Hdr;
    UCHAR DeviceNode;
    ULONG FrameNumber;
} URB_GET_FRAME_NUMBER, *PURB_GET_FRAME_NUMBER;

typedef struct _URB_ISOCH_OPEN_ENDPOINT {
    URB_HEADER Hdr;
    PVOID EndpointHandle;
    UCHAR FunctionAddress;
    UCHAR EndpointAddress;
    USHORT MaxPacketSize;
    USHORT Flags;
    USHORT Pad;
} URB_ISOCH_OPEN_ENDPOINT, *PURB_ISOCH_OPEN_ENDPOINT;

typedef struct _URB_ISOCH_START_TRANSFER {
    URB_HEADER Hdr;
    PVOID EndpointHandle;
    ULONG FrameNumber;
    ULONG Flags;
} URB_ISOCH_START_TRANSFER, *PURB_ISOCH_START_TRANSFER;

typedef struct _URB_ISOCH_STOP_TRANSFER {
    URB_HEADER Hdr;
    PVOID EndpointHandle;
} URB_ISOCH_STOP_TRANSFER, *PURB_ISOCH_STOP_TRANSFER;

typedef struct _USBD_ISOCH_PACKET_STATUS_WORD {
    USHORT BytesRead : 12;
    USHORT ConditionCode : 4;
} USBD_ISOCH_PACKET_STATUS_WORD, *PUSBD_ISOCH_PACKET_STATUS_WORD;

typedef struct _USBD_ISOCH_TRANSFER_STATUS {
    USBD_STATUS Status;
    ULONG FrameCount;
    USBD_ISOCH_PACKET_STATUS_WORD PacketStatus[8];
} USBD_ISOCH_TRANSFER_STATUS, *PUSBD_ISOCH_TRANSFER_STATUS;

typedef VOID (__stdcall *PFNUSBD_ISOCH_TRANSFER_COMPLETE)(PUSBD_ISOCH_TRANSFER_STATUS Status, PVOID Context);

typedef struct _USBD_ISOCH_BUFFER_DESCRIPTOR {
    ULONG FrameCount;
    PVOID TransferBuffer;
    USHORT Pattern[8];
    PFNUSBD_ISOCH_TRANSFER_COMPLETE TransferComplete;
    PVOID Context;
} USBD_ISOCH_BUFFER_DESCRIPTOR, *PUSBD_ISOCH_BUFFER_DESCRIPTOR;

typedef struct _URB_ISOCH_ATTACH_BUFFER {
    URB_HEADER Hdr;
    PVOID EndpointHandle;
    UCHAR InterruptDelay;
    USBD_ISOCH_BUFFER_DESCRIPTOR *BufferDescriptor;
} URB_ISOCH_ATTACH_BUFFER, *PURB_ISOCH_ATTACH_BUFFER;

union _URB {
    URB_HEADER Header;
    URB_CONTROL_TRANSFER ControlTransfer;
    URB_BULK_OR_INTERRUPT_TRANSFER BulkOrInterruptTransfer;
    URB_BULK_OR_INTERRUPT_TRANSFER CommonTransfer;
    URB_OPEN_ENDPOINT OpenEndpoint;
    URB_CLOSE_ENDPOINT CloseEndpoint;
    URB_GET_SET_ENDPOINT_STATE GetSetEndpointState;
    URB_ABORT_ENDPOINT AbortEndpoint;
    URB_RESET_PORT ResetPort;
    URB_GET_FRAME_NUMBER GetFrame;
    URB_ISOCH_ATTACH_BUFFER IsochAttachBuffer;
    URB_ISOCH_START_TRANSFER IsochStartTransfer;
    URB_ISOCH_STOP_TRANSFER IsochStopTransfer;
    URB_ISOCH_OPEN_ENDPOINT IsochOpenEndpoint;
    URB_CLOSE_ENDPOINT IsochCloseEndpoint;
};

typedef struct _URB_CLOSE_ENDPOINT URB_ISOCH_CLOSE_ENDPOINT, *PURB_ISOCH_CLOSE_ENDPOINT;

#define USB_BUILD_CONTROL_TRANSFER(\
                        _UrbControlTransfer_,\
                        _EndpointHandle_,\
                        _TransferBuffer_,\
                        _TransferBufferLength_,\
                        _TransferDirection_,\
                        _CompleteProc_,\
                        _CompleteContext_,\
                        _ShortTransferOK_,\
                        _bmRequestType_,\
                        _bRequest_,\
                        _wValue_,\
                        _wIndex_,\
                        _wLength_\
    )\
    {\
        (_UrbControlTransfer_)->Hdr.Length                  =   sizeof(URB_CONTROL_TRANSFER);\
        (_UrbControlTransfer_)->Hdr.Function                =   URB_FUNCTION_CONTROL_TRANSFER;\
        (_UrbControlTransfer_)->Hdr.CompleteProc            =   (_CompleteProc_);\
        (_UrbControlTransfer_)->Hdr.CompleteContext         =   (_CompleteContext_);\
        (_UrbControlTransfer_)->EndpointHandle              =   (_EndpointHandle_);\
        (_UrbControlTransfer_)->TransferBuffer              =   (_TransferBuffer_);\
        (_UrbControlTransfer_)->TransferBufferLength        =   (_TransferBufferLength_);\
        (_UrbControlTransfer_)->TransferDirection           =   (_TransferDirection_);\
        (_UrbControlTransfer_)->ShortTransferOK             =   (_ShortTransferOK_);\
        (_UrbControlTransfer_)->InterruptDelay              =   USBD_DELAY_INTERRUPT_0_MS;\
        (_UrbControlTransfer_)->SetupPacket.bmRequestType   =   (_bmRequestType_);\
        (_UrbControlTransfer_)->SetupPacket.bRequest        =   (_bRequest_);\
        (_UrbControlTransfer_)->SetupPacket.wValue          =   (_wValue_);\
        (_UrbControlTransfer_)->SetupPacket.wIndex          =   (_wIndex_);\
        (_UrbControlTransfer_)->SetupPacket.wLength         =   (_wLength_);\
    }

#define USB_BUILD_BULK_OR_INTERRUPT_TRANSFER(\
                        _UrbBulkOrInterruptTransfer_,\
                        _EndpointHandle_,\
                        _TransferBuffer_,\
                        _TransferBufferLength_,\
                        _TransferDirection_,\
                        _CompleteProc_,\
                        _CompleteContext_,\
                        _ShortTransferOK_\
    )\
    {\
        (_UrbBulkOrInterruptTransfer_)->Hdr.Length          =   sizeof(URB_BULK_OR_INTERRUPT_TRANSFER);\
        (_UrbBulkOrInterruptTransfer_)->Hdr.Function        =   URB_FUNCTION_BULK_OR_INTERRUPT_TRANSFER;\
        (_UrbBulkOrInterruptTransfer_)->Hdr.CompleteProc    =   (_CompleteProc_);\
        (_UrbBulkOrInterruptTransfer_)->Hdr.CompleteContext =   (_CompleteContext_);\
        (_UrbBulkOrInterruptTransfer_)->EndpointHandle      =   (_EndpointHandle_);\
        (_UrbBulkOrInterruptTransfer_)->TransferBuffer      =   (_TransferBuffer_);\
        (_UrbBulkOrInterruptTransfer_)->TransferBufferLength=   (_TransferBufferLength_);\
        (_UrbBulkOrInterruptTransfer_)->TransferDirection   =   (_TransferDirection_);\
        (_UrbBulkOrInterruptTransfer_)->ShortTransferOK     =   (_ShortTransferOK_);\
        (_UrbBulkOrInterruptTransfer_)->InterruptDelay      =   USBD_DELAY_INTERRUPT_0_MS;\
    }

#define USB_BUILD_OPEN_ENDPOINT(\
                        _UrbOpenEndpoint_,\
                        _EndpointAddress_,\
                        _EndpointType_,\
                        _MaxPacketSize_,\
                        _Interval_\
    )\
    {\
        (_UrbOpenEndpoint_)->Hdr.Length         =   sizeof(URB_OPEN_ENDPOINT);\
        (_UrbOpenEndpoint_)->Hdr.Function       =   URB_FUNCTION_OPEN_ENDPOINT;\
        (_UrbOpenEndpoint_)->Hdr.CompleteProc   =   NULL;\
        (_UrbOpenEndpoint_)->EndpointAddress    =   (_EndpointAddress_);\
        (_UrbOpenEndpoint_)->EndpointType       =   (_EndpointType_);\
        (_UrbOpenEndpoint_)->Interval           =   (_Interval_);\
        (_UrbOpenEndpoint_)->MaxPacketSize      =   (_MaxPacketSize_);\
    }

#define USB_HOST_TO_DEVICE              0x00
#define USB_DEVICE_TO_HOST              0x80

#define USB_CLASS_COMMAND               0x20

#define USB_COMMAND_TO_DEVICE           0x00
#define USB_COMMAND_TO_INTERFACE        0x01
#define USB_COMMAND_TO_ENDPOINT         0x02
#define USB_COMMAND_TO_OTHER            0x03

typedef struct _USB_RESOURCE_REQUIREMENTS {
    UCHAR ConnectorType;
    UCHAR MaxDevices;
    UCHAR MaxCompositeInterfaces;
    UCHAR MaxControlEndpoints;
    UCHAR MaxBulkEndpoints;
    UCHAR MaxInterruptEndpoints;
    UCHAR MaxControlTDperTransfer;
    UCHAR MaxBulkTDperTransfer;
    UCHAR MaxIsochEndpoints;
    UCHAR MaxIsochMaxBuffers;
} USB_RESOURCE_REQUIREMENTS;

typedef struct _HCD_RESOURCE_REQUIREMENTS {
    ULONG EndpointCount;
    ULONG IsochEndpointCount;
    ULONG TDCount;
    UCHAR ControlTDQuota;
    UCHAR BulkTDQuota;
    UCHAR IsochMaxBuffers;
} HCD_RESOURCE_REQUIREMENTS, *PHCD_RESOURCE_REQUIREMENTS;

class IUsbDevice;
class IUsbInit;
typedef VOID (__stdcall *PFNINIT_USB_DRIVER)(IUsbInit *UsbInit);
typedef VOID (__stdcall *PFNADD_USB_DEVICE)(IUsbDevice *Device);
typedef VOID (__stdcall *PFNREMOVE_USB_DEVICE)(IUsbDevice *Device);
typedef struct _USB_CLASS_DRIVER_DESCRIPTION {
    PNP_CLASS_ID ClassId;
    PFNINIT_USB_DRIVER Init;
    PFNADD_USB_DEVICE AddDevice;
    PFNREMOVE_USB_DEVICE RemoveDevice;
    ULONG DeviceTypeCount;
    PXPP_DEVICE_TYPE *DeviceTypes;
} USB_CLASS_DRIVER_DESCRIPTION, *PUSB_CLASS_DRIVER_DESCRIPTION;

typedef struct _USBD_HOST_CONTROLLER {
    ULONG ControllerNumber;
    IUsbDevice *RootHub;
    ULONG AddressList[4];
    ULONG HcdExtension[1];
} USBD_HOST_CONTROLLER, *PUSBD_HOST_CONTROLLER;
#define USBD_HostControllerFromHCDExtension(_HcdExtension_) \
    CONTAINING_RECORD(_HcdExtension_, USBD_HOST_CONTROLLER, HcdExtension)

/* IUsbDevice::m_Type */
#define UDN_TYPE_ROOT_HUB               0
#define UDN_TYPE_HUB                    1
#define UDN_TYPE_FUNCTION               2
#define UDN_TYPE_INTERFACE_FUNCTION     3
#define UDN_TYPE_COMPOSITE_FUNCTION     4
#define UDN_TYPE_INTERFACE              5
#define UDN_TYPE_ENUMERATING            0xFD
#define UDN_TYPE_PENDING_ENUM           0xFE
#define UDN_TYPE_UNUSED                 0xFF
/* m_Parent, m_FirstChild and m_Sibling index g_DeviceTree.m_Devices */
#define UDN_INVALID_NODE_INDEX          0x80
/* the top bit of m_PortNumber */
#define UDN_LOWSPEED_PORT               0x80
/* m_ExternalPort of a device behind no port of the console */
#define UDN_NO_EXTERNAL_PORT            0x20
/* where the numbers of the bottom slots begin among the ports that GetPort tells */
#define USB_BOTTOM_SLOT_PORTS           16

/* CDeviceTree::m_EnumStage: how far the enumeration of the current device got.
   The stages ahead of a timer wait have the top bit set. */
#define USBD_ENUM_STAGE_0               0
#define USBD_ENUM_STAGE_1               1
#define USBD_ENUM_STAGE_2               2
#define USBD_ENUM_STAGE_3               3
#define USBD_ENUM_STAGE_4               4
#define USBD_ENUM_STAGE_5               5
#define USBD_ENUM_STAGE_6               6
#define USBD_ENUM_STAGE_ADD_COMPLETE    7
#define USBD_ENUM_STAGE_ABORT           8
#define USBD_ENUM_STAGE_DISABLE_COMPLETE 9
#define USBD_ENUM_STAGE_ABORT2          10
#define USBD_ENUM_STAGE_PRE0            0x80
#define USBD_ENUM_STAGE_PRE1            0x81
#define USBD_ENUM_STAGE_PRE4            0x84

/* CDeviceTree::m_TimerReason: what the enumeration timer does when it fires. */
#define USBD_TIMER_REASON_STAGE0            0
#define USBD_TIMER_REASON_WATCHDOG          1
#define USBD_TIMER_REASON_CONTINUE_STAGE1   2
#define USBD_TIMER_REASON_CONTINUE_STAGE4   3

class IUsbInit {
public:
    ULONG GetMaxDeviceTypeCount(XPP_DEVICE_TYPE *XppDeviceType);
    void RegisterResources(USB_RESOURCE_REQUIREMENTS *pResourceRequirements);
    int UseDefaultCount();
    IUsbInit(ULONG NumDeviceTypes, XDEVICE_PREALLOC_TYPE *DeviceTypes)
    {
        m_NodeCount = 0;
        m_MaxCompositeInterfaces = 0;
        m_NumDeviceTypes = NumDeviceTypes;
        m_pDeviceTypes = DeviceTypes;
        memset(m_Direct, 0, sizeof(m_Direct));
        memset(m_TopSlots, 0, sizeof(m_TopSlots));
        memset(m_BottomSlots, 0, sizeof(m_BottomSlots));
        memset(&m_HcdResources, 0, sizeof(m_HcdResources));
    }
    void Process();
    UCHAR GetNodeCount() { return m_NodeCount; }
    UCHAR GetMaxCompositeInterfaces() { return m_MaxCompositeInterfaces; }
    HCD_RESOURCE_REQUIREMENTS *GetHcdResourcePtr() { return &m_HcdResources; }
private:
    USB_RESOURCE_REQUIREMENTS m_Direct[5];
    USB_RESOURCE_REQUIREMENTS m_TopSlots[5];
    USB_RESOURCE_REQUIREMENTS m_BottomSlots[5];
    ULONG m_NumDeviceTypes;
    XDEVICE_PREALLOC_TYPE *m_pDeviceTypes;
    UCHAR m_NodeCount;
    UCHAR m_MaxCompositeInterfaces;
    HCD_RESOURCE_REQUIREMENTS m_HcdResources;
};

class IUsbDevice {
public:
    LONG SubmitRequest(URB *Urb);
    LONG CancelRequest(URB *Urb);
    UCHAR IsHardwareConnected() const;
    void *GetExtension() const;
    void *SetExtension(void *Extension);
    UCHAR GetInterfaceNumber() const;
    void SetClassSpecificType(UCHAR ClassSpecificType);
    ULONG GetPort() const;
    void AddComplete(LONG status);
    void RemoveComplete();
    void DeviceNotResponding();
    const USB_DEVICE_DESCRIPTOR8 *GetDeviceDescriptor() const;
    const USB_CONFIGURATION_DESCRIPTOR *GetConfigurationDescriptor() const;
    const USB_INTERFACE_DESCRIPTOR *GetInterfaceDescriptor() const;
    const USB_ENDPOINT_DESCRIPTOR *GetEndpointDescriptor(UCHAR EndpointType, UCHAR InDirection, UCHAR Index) const;
    void DeviceConnected(UCHAR PortNumber, UCHAR RetryCount);
    void DeviceDisconnected(UCHAR PortNumber);
    void ResetComplete(LONG status, PVOID Context);
    void DisableComplete(LONG status, PVOID Context);
    static ULONG __stdcall Win32FromUsbdStatus(LONG UsbdStatus);
    static LONG __stdcall NtStatusFromUsbdStatus(LONG UsbdStatus);
    IUsbDevice();
    UCHAR GetIndex() const;
    UCHAR GetLowSpeed() const;
    UCHAR GetHubPort() const;
    IUsbDevice *GetParent() const;
    IUsbDevice *GetFirstChild() const;
    IUsbDevice *GetSibling() const;
    IUsbDevice *FindChild(UCHAR PortNumber) const;
    void InsertChild(IUsbDevice *child);
    UCHAR RemoveChild(IUsbDevice *child);
    UCHAR IsEnumTime() const;
    PNP_CLASS_ID GetClassId() const;
    void SetExternalPort();
    void SetExternalPortWithHub(IUsbDevice **pParentArray, unsigned int DeviceIndex);
    void SetExternalPortWithoutHub(IUsbDevice **pParentArray, unsigned int DeviceIndex);
private:
    LONG OpenDefaultEndpoint(URB *Urb);
    LONG CloseDefaultEndpoint(URB *Urb);

public:
    UCHAR m_Type;
    union {
        UCHAR m_Parent;
        UCHAR m_NextFree;
    };
    union {
        UCHAR m_FirstChild;
        UCHAR m_bInterfaceNumber;
    };
    UCHAR m_Sibling;
    UCHAR m_PortNumber;
    union {
        UCHAR m_Address;
        UCHAR m_RetryCount;
    };
    UCHAR m_MaxPacket0;
    UCHAR m_ClassSpecificType;
    PVOID m_DefaultEndpoint;
    USBD_HOST_CONTROLLER *m_HostController;
    union {
        USB_CLASS_DRIVER_DESCRIPTION *m_ClassDriver;
        IUsbDevice *m_NextPending;
    };
    LONG m_ExternalPort;
    union {
        LARGE_INTEGER m_EarliestEnumTime;
        struct {
            ULONG m_DataToggleBits;
            PVOID m_ClassDriverExtension;
        };
    };
};

class CDeviceTree {
public:
    void Init(ULONG NodeCount, ULONG MaxCompositeInterfaces);
    IUsbDevice *AllocDevice();
    void FreeDevice(IUsbDevice *Device);

    UCHAR m_InProgress;
    UCHAR m_DeviceRemoved;
    UCHAR m_RetryCount;
    UCHAR m_EnumStage;
    URB m_EnumUrb;
    KDPC m_EnumDpc;
    KTIMER m_EnumTimer;
    UCHAR m_TimerReason;
    UCHAR m_FirstFree;
    UCHAR m_NodeCount;
    UCHAR m_MaxCompositeInterfaces;
    IUsbDevice *m_FirstPendingEnum;
    IUsbDevice *m_CurrentEnum;
    USB_DEVICE_DESCRIPTOR8 m_DeviceDescriptor;
    UCHAR m_ConfigurationDescriptorBuffer[80];
    USB_INTERFACE_DESCRIPTOR *m_InterfaceDescriptor;
    IUsbDevice *m_Devices;
};
extern CDeviceTree g_DeviceTree;

inline IUsbDevice::IUsbDevice()
{
    m_Type = UDN_TYPE_UNUSED;
    m_Parent = UDN_INVALID_NODE_INDEX;
    m_FirstChild = UDN_INVALID_NODE_INDEX;
    m_Sibling = UDN_INVALID_NODE_INDEX;
}

inline IUsbDevice *CDeviceTree::AllocDevice()
{
    UCHAR index = m_FirstFree;

    m_FirstFree = m_Devices[index].m_NextFree;
    m_Devices[index].m_Parent = UDN_INVALID_NODE_INDEX;
    m_Devices[index].m_FirstChild = UDN_INVALID_NODE_INDEX;
    m_Devices[index].m_Sibling = UDN_INVALID_NODE_INDEX;
    m_Devices[index].m_ClassDriverExtension = NULL;
    m_Devices[index].m_ClassSpecificType = 0xFF;
    return &m_Devices[index];
}

inline void CDeviceTree::FreeDevice(IUsbDevice *Device)
{
    UCHAR index = (UCHAR)(Device - m_Devices);

    m_Devices[index].m_Type = UDN_TYPE_UNUSED;
    m_Devices[index].m_NextFree = m_FirstFree;
    m_FirstFree = index;
}

inline UCHAR IUsbDevice::GetLowSpeed() const
{
    return m_PortNumber >> 7;
}

inline UCHAR IUsbDevice::GetHubPort() const
{
    return m_PortNumber & ~UDN_LOWSPEED_PORT;
}

inline IUsbDevice *IUsbDevice::GetParent() const
{
    if (m_Parent != UDN_INVALID_NODE_INDEX) {
        return &g_DeviceTree.m_Devices[m_Parent];
    }
    return NULL;
}

inline IUsbDevice *IUsbDevice::GetFirstChild() const
{
    if (m_FirstChild != UDN_INVALID_NODE_INDEX) {
        return &g_DeviceTree.m_Devices[m_FirstChild];
    }
    return NULL;
}

inline IUsbDevice *IUsbDevice::GetSibling() const
{
    if (m_Sibling != UDN_INVALID_NODE_INDEX) {
        return &g_DeviceTree.m_Devices[m_Sibling];
    }
    return NULL;
}

/* The enumeration of the devices (tree) and the search for their class drivers (usbd). */
void __stdcall USBD_DeviceEnumTimerProc(PKDPC Dpc, PVOID Unused1, PVOID Unused2, PVOID Unused3);
void __stdcall USBD_DeviceEnumStage0(void);
void __stdcall USBD_DeviceEnumStagePre1(USBD_STATUS UsbdStatus, PVOID Context);
void __fastcall USBD_fDeviceEnumStage1(IUsbDevice *Device);
void __stdcall USBD_DeviceEnumStage2(PURB Urb, IUsbDevice *Device);
void __stdcall USBD_DeviceEnumStage3(PURB Urb, IUsbDevice *Device);
void __stdcall USBD_DeviceEnumStagePre4(PURB Urb, IUsbDevice *Device);
void __fastcall USBD_fDeviceEnumStage4(PURB Urb, IUsbDevice *Device);
void __stdcall USBD_DeviceEnumStage5(PURB Urb, IUsbDevice *Device);
void __stdcall USBD_DeviceEnumStage6(PURB Urb, IUsbDevice *Device);
void __stdcall USBD_DeviceAbortEnum(PURB Urb, IUsbDevice *Device);
void __fastcall USBD_fDeviceAbortEnum2(IUsbDevice *Device);
void __stdcall USBD_DeviceEnumNextPending(PURB Urb, IUsbDevice *Device);
void __stdcall USBD_CompleteDeviceDisconnected(IUsbDevice *Device);
UCHAR __fastcall USBD_AllocateUsbAddress(PUSBD_HOST_CONTROLLER HostController);
void __fastcall USBD_FreeUsbAddress(PUSBD_HOST_CONTROLLER HostController, UCHAR DeviceAddress);
void __fastcall USBD_LoadClassDriver(IUsbDevice *Device, PNP_CLASS_ID ClassId);
PUSB_CLASS_DRIVER_DESCRIPTION __stdcall USBD_FindClassDriver(PNP_CLASS_ID ClassId);
void __stdcall USBHUB_DisableResetPort(IUsbDevice *HubDevice, UCHAR PortNumber, PVOID Context, UCHAR Disable);

typedef VOID (__stdcall *PFNHCD_RESET_COMPLETE)(USBD_STATUS UsbdStatus, PVOID CompleteContext);

extern "C" {
/* What the host controller driver calls of the bus driver. */
void __stdcall USBD_NewHostController(PPCI_DEVICE_DESCRIPTOR PciDevice, ULONG HcdDeviceExtensionSize);
void __stdcall USBD_CompleteRequest(PURB Urb);
USHORT __stdcall USBD_CalculateUsbBandwidth(USHORT MaxPacketSize, UCHAR EndpointType, UCHAR LowSpeed);
void __stdcall USBD_DeviceConnected(PVOID HcdExtension, UCHAR PortNumber);
void __stdcall USBD_DeviceDisconnected(PVOID HcdExtension, UCHAR PortNumber);

/* What the bus driver calls of the host controller driver. */
void __stdcall HCD_DriverEntry(PHCD_RESOURCE_REQUIREMENTS ResourceRequirements);
void __stdcall HCD_EnumHardware(void);
USBD_STATUS __stdcall HCD_NewHostController(PVOID HcdExtension, UCHAR HostControllerNumber, PPCI_DEVICE_DESCRIPTOR PciDevice);
USBD_STATUS __stdcall HCD_SubmitRequest(PVOID HcdDeviceExtension, PURB Urb);
USBD_STATUS __stdcall HCD_CancelRequest(PVOID HcdDeviceExtension, PURB Urb);
void __stdcall HCD_ResetRootHubPort(PVOID HcdDeviceExtension, ULONG PortNumber, PFNHCD_RESET_COMPLETE ResetCompleteProc, PVOID CompleteContext);
void __stdcall HCD_DisableRootHubPort(PVOID HcdExtension, ULONG PortNumber);

/* XAPI's */
void __stdcall XdReportDeviceInsertionRemoval(PXPP_DEVICE_TYPE XppDeviceType, ULONG PortBit, BOOLEAN fInserted);
void __stdcall XAutoPowerDownResetTimer(void);
}

#endif
