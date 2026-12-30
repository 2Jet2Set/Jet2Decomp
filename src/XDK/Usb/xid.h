/* The input devices' class driver: what it knows of each type of device, its node for each
   device that is plugged in and the device that an application has opened. The names are those
   of the XDK 4361's debug library, whose driver keeps a pointer to the type's information where
   this one has the type's number. */
#ifndef JSRF_XID_H
#define JSRF_XID_H
#include "usbd.h"

typedef struct _XID_OPEN_DEVICE XID_OPEN_DEVICE, *PXID_OPEN_DEVICE;

/* ---- What the devices send and take ---- */

/* An interface that tells an XID descriptor answers these requests; the wValue of a report's
   request has the kind of report in its high byte. */
#define USB_VENDOR_COMMAND              0x40
#define XID_COMMAND_GET_REPORT          1
#define XID_REPORT_TYPE_INPUT           0x0100
#define XID_REPORT_TYPE_OUTPUT          0x0200
/* the report's number and its size, before its data */
#define XID_REPORT_HEADER               2

typedef struct _XID_DESCRIPTOR {
    UCHAR bLength;
    UCHAR bDescriptorType;
    USHORT bcdXid;
    UCHAR bType;
    UCHAR bSubType;
    UCHAR bMaxInputReportSize;
    UCHAR bMaxOutputReportSize;
    USHORT wAlternateProductIds[4];
} XID_DESCRIPTOR;

typedef struct _XINPUT_KEYBOARD {
    UCHAR Modifiers;
    UCHAR Reserved;
    UCHAR Keys[6];
} XINPUT_KEYBOARD;

typedef struct _XINPUT_KEYBOARD_LEDS {
    UCHAR LedStates;
} XINPUT_KEYBOARD_LEDS;

typedef struct _XINPUT_IR_REMOTE {
    USHORT wKeyCode;
    USHORT wTimeDelta;
} XINPUT_IR_REMOTE;

/* ---- The types of devices ---- */

#pragma pack(push, 1)
typedef struct _XID_REPORT_TYPE_INFO {
    UCHAR bCurrentSize;
    PVOID pDefaultValues;
} XID_REPORT_TYPE_INFO;
#pragma pack(pop)

typedef void (__fastcall *PFN_PROCESS_NEWDATA)(XID_OPEN_DEVICE *OpenDevice);

typedef struct _XID_TYPE_INFORMATION {
    /* how many of this type may still be opened */
    UCHAR bRemainingHandles;
    UCHAR unused_0x01;
    UCHAR unused_0x02;
    UCHAR unused_0x03;
    XID_REPORT_TYPE_INFO *pInputReportInfoList;
    XID_REPORT_TYPE_INFO *pOutputReportInfoList;
    XINPUT_POLLING_PARAMETERS *DefaultPollingParameters;
    PFN_PROCESS_NEWDATA pfnProcessNewData;
    ULONG ulFlags;
} XID_TYPE_INFORMATION;

/* ulFlags: the device's capabilities are not to be read */
#define XID_TYPE_NO_CAPABILITIES        0x1
/* its output report goes out without the header */
#define XID_TYPE_NO_OUTPUT_HEADER       0x2

/* TypeIndex, in this table */
#define XID_DEVTYPE_GAMEPAD             0
#define XID_DEVTYPE_KEYBOARD            1
#define XID_DEVTYPE_IRREMOTE            2
#define XID_DEVTYPE_COUNT               3
extern XID_TYPE_INFORMATION XID_TypeTable[XID_DEVTYPE_COUNT];

extern "C" XPP_DEVICE_TYPE g_DeviceType_Keyboard;
extern "C" XPP_DEVICE_TYPE g_DeviceType_IRDongle;

/* ---- The devices ---- */

#pragma pack(push, 1)
typedef struct _XID_DEVICE_NODE {
    IUsbDevice *Device;
    UCHAR InUse : 1;
    UCHAR PendingRemove : 1;
    UCHAR Opened : 1;
    UCHAR Ready : 1;                    /* its enumeration is done */
    UCHAR Padding : 4;
    UCHAR InterfaceNumber;
    UCHAR MaxPacketIn;
    UCHAR MaxPacketOut;
    UCHAR EndpointAddressIn;
    UCHAR EndpointAddressOut;           /* 0: none, reports go out over the default endpoint */
    UCHAR TypeIndex;
    UCHAR SubType;
    UCHAR bMaxInputReportSize;
    UCHAR bMaxOutputReportSize;
    XID_OPEN_DEVICE *OpenDevice;
} XID_DEVICE_NODE, *PXID_DEVICE_NODE;

/* What XInputOpen's handle is */
struct _XID_OPEN_DEVICE {
    XID_DEVICE_NODE *XidNode;           /* NULL once the device is gone */
    LONG OutstandingPoll;
    ULONG PacketNumber;
    PVOID InterruptInEndpointHandle;
    PVOID InterruptOutEndpointHandle;
    UCHAR Report[30];                   /* the last one, without its header */
    UCHAR ReportForUrb[32];
    URB Urb;
    URB_CLOSE_ENDPOINT CloseUrb;
    KEVENT *CloseEvent;
    UCHAR ClosePending : 1;
    UCHAR ControlEndpointOpen : 1;
    UCHAR EndpointsPendingClose : 1;
    UCHAR AutoPoll : 1;
    UCHAR Pad : 4;
    UCHAR TypeIndex;
    XID_OPEN_DEVICE *NextOpenDevice;    /* in the list of the free ones */
};
#pragma pack(pop)

/* XINPUT_FEEDBACK as the driver sees it: the rest of its header is the driver's */
typedef struct _XINPUT_FEEDBACK_HEADER_INTERNAL {
    XID_OPEN_DEVICE *OpenDevice;
    KEVENT *CompletionEvent;
    URB Urb;
    UCHAR bReportId;
    UCHAR bSize;
} XINPUT_FEEDBACK_HEADER_INTERNAL;

typedef struct _XINPUT_FEEDBACK_INTERNAL {
    ULONG dwStatus;
    PVOID hEvent;
    XINPUT_FEEDBACK_HEADER_INTERNAL Internal;
} XINPUT_FEEDBACK_INTERNAL, *PXINPUT_FEEDBACK_INTERNAL;

/* The keyboard library's functions, if the title is linked with it */
typedef struct _XID_KEYBOARD_SERVICES {
    void (__stdcall *pfnOpen)(PVOID);
    void (__stdcall *pfnClose)(PVOID);
    void (__stdcall *pfnRemove)(PVOID);
    void (__stdcall *pfnNewData)(PVOID, PVOID);
} XID_KEYBOARD_SERVICES;
extern XID_KEYBOARD_SERVICES *XID_pKeyboardServices;

typedef struct _XID_GLOBALS {
    USHORT DeviceNodeCount;
    USHORT DeviceNodeInUseCount;
    XID_DEVICE_NODE *DeviceNodes;
    XID_OPEN_DEVICE *DeviceHandles;     /* the list of the free ones */
    /* the enumeration, of one device at a time */
    union {
        XID_DESCRIPTOR EnumXidDescriptor;
        USB_DEVICE_DESCRIPTOR EnumDeviceDescriptor;
    };
    URB EnumUrb;
    UCHAR EnumNode;
    KTIMER EnumWatchdogTimer;
    KDPC EnumWatchdogTimerDpc;
} XID_GLOBALS;
extern XID_GLOBALS XID_Globals;

__inline
PXID_OPEN_DEVICE
XID_AllocateHandle()
{
    PXID_OPEN_DEVICE retVal = XID_Globals.DeviceHandles;
    XID_Globals.DeviceHandles = retVal->NextOpenDevice;
    return retVal;
}

__inline
VOID
XID_FreeHandle(PXID_OPEN_DEVICE DeviceHandle)
{
    DeviceHandle->NextOpenDevice = XID_Globals.DeviceHandles;
    XID_Globals.DeviceHandles = DeviceHandle;
}

void __fastcall XID_ProcessGamepadData(PXID_OPEN_DEVICE OpenDevice);
void __fastcall XID_ProcessNewKeyboardData(PXID_OPEN_DEVICE OpenDevice);
void __fastcall XID_ProcessIRRemoteData(PXID_OPEN_DEVICE OpenDevice);
void __stdcall XID_SyncComplete(PURB Urb, PKEVENT SyncEvent);
DWORD __fastcall XID_fOpenDevice(UCHAR XidType, ULONG Port, PXID_OPEN_DEVICE *OpenDevice, PXINPUT_POLLING_PARAMETERS PollingParameters);
void __fastcall XID_fCloseDevice(PXID_OPEN_DEVICE OpenDevice);
DWORD __fastcall XID_fSendDeviceReport(PXID_OPEN_DEVICE OpenDevice, PXINPUT_FEEDBACK_INTERNAL OutputReport);

#endif
