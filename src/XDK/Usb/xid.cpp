// CompileFlags: /O1giy /Gz /Gy
/* The class driver of the Xbox input devices: a device is enumerated by its XID
   descriptor (a HID boot keyboard by a path of its own) and put on a node, the
   application opens it, its input reports come in on an interrupt endpoint,
   output reports go out, and closing frees the endpoints one by one. A watchdog
   timer stands over the enumeration. */
#include "segments.h"
#include "xid.h"

/* usb100.h and the HID class specification */
#define USB_INTERFACE_CLASS_HID             0x03
#define HID_PROTOCOL_KEYBOARD               0x01
#define HID_REQUEST_SET_REPORT              0x09
#define HID_REQUEST_SET_IDLE                0x0A
#define HID_REQUEST_SET_PROTOCOL            0x0B
#define HID_BOOT_PROTOCOL                   0
#define HID_BOOT_KEYBOARD_REPORT_SIZE       8
/* the report type, in the high byte of GET_REPORT's and SET_REPORT's wValue */
#define XID_REPORT_TYPE_INPUT               0x0100
#define XID_REPORT_TYPE_OUTPUT              0x0200

/* The XID descriptor, which a vendor request reads */
#define USB_VENDOR_COMMAND                  0x40
#define XID_DESCRIPTOR_TYPE                 0x42
#define XID_DESCRIPTOR_SIZE                 16
#define XID_MINIMUM_INPUT_REPORT_SIZE       2
#define XID_MAXIMUM_INPUT_REPORT_SIZE       32

/* In XID_TYPE_INFORMATION.ulFlags: an output report goes out without its two-byte header */
#define XID_TYPE_NO_OUTPUT_HEADER           0x2

#define XID_INTERRUPT_PACKET_SIZE           32
/* one node for each port of the console */
#define XID_MAXIMUM_DEVICES                 4
/* the buttons of XINPUT_GAMEPAD::wButtons that tell of a player: the pad, start and back */
#define XID_GAMEPAD_ACTIVITY_BUTTONS        (XINPUT_GAMEPAD_DPAD_UP | XINPUT_GAMEPAD_DPAD_DOWN | \
	XINPUT_GAMEPAD_DPAD_LEFT | XINPUT_GAMEPAD_DPAD_RIGHT | XINPUT_GAMEPAD_START | XINPUT_GAMEPAD_BACK)

/* in units of 100 ns, relative */
#define XID_ENUMERATION_TIMEOUT             (-50000000)

/* The XID descriptor */
typedef struct _XID_DESCRIPTOR {
	UCHAR bLength;
	UCHAR bDescriptorType;
	USHORT bcdXid;
	UCHAR bType;
	UCHAR bSubType;
	UCHAR bMaxInputReportSize;
	UCHAR bMaxOutputReportSize;
} XID_DESCRIPTOR;

/* the descriptor of the device that is being enumerated */
#define XID_ENUM_DESCRIPTOR                 ((XID_DESCRIPTOR *)XID_Globals.EnumXidDescriptor)

extern "C" void __stdcall XID_Init(IUsbInit *UsbInit);
__inline void XID_SetEnumWatchdog(void);
__inline void XID_ClearEnumWatchdog(void);
void __stdcall XID_WatchdogTimerProc(KDPC *Dpc, PVOID pvDevice, PVOID SystemArgument1, PVOID SystemArgument2);
extern "C" void __stdcall XID_AddDevice(IUsbDevice *Device);
void __stdcall XID_EnumStage1(URB *Urb, XID_DEVICE_NODE *XidNode);
extern "C" void __stdcall XID_RemoveDevice(IUsbDevice *Device);
void __fastcall XID_fRemoveDeviceComplete(XID_DEVICE_NODE *XidNode);
XID_DEVICE_NODE *__fastcall XID_fFindNode(UCHAR TypeIndex, ULONG Port);
LONG __fastcall XID_fOpenEndpoints(XID_OPEN_DEVICE *OpenDevice, XINPUT_POLLING_PARAMETERS *PollingParameters);
void __fastcall XID_fCloseEndpoints(XID_OPEN_DEVICE *OpenDevice);
void __stdcall XID_CloseEndpointStateMachine(URB_CLOSE_ENDPOINT *CloseUrb, XID_OPEN_DEVICE *OpenDevice);
void __stdcall XID_NewInterruptData(URB *Urb, XID_OPEN_DEVICE *OpenDevice);
void __stdcall XID_ClearInputStallComplete(URB *Urb, XID_OPEN_DEVICE *OpenDevice);
void __stdcall XID_OutputComplete(URB *Urb, XINPUT_FEEDBACK_INTERNAL *OutputReport);
void __fastcall XID_fOutputComplete1(URB *Urb, XINPUT_FEEDBACK_INTERNAL *OutputReport);
void __stdcall XID_ClearOutputStallComplete(URB *Urb, XINPUT_FEEDBACK_INTERNAL *OutputReport);
void __stdcall XID_EnumLegacy1(URB *Urb, XID_DEVICE_NODE *XidNode);
void __stdcall XID_EnumKeyboard(URB *Urb, XID_DEVICE_NODE *XidNode);
void __stdcall XID_EnumKeyboardComplete(URB *Urb, XID_DEVICE_NODE *XidNode);

#pragma data_seg(".XPP$Data")

// Address: 0x001BC85C
XID_KEYBOARD_SERVICES * XID_pKeyboardServices = NULL;

// Address: 0x001BC860
extern "C" XPP_DEVICE_TYPE XDEVICE_TYPE_GAMEPAD_TABLE = { { 0, 0, 0 } };

// Address: 0x001BC86C
extern "C" XPP_DEVICE_TYPE g_DeviceType_Keyboard = { { 0, 0, 0 } };

// Address: 0x001BC878
extern "C" XPP_DEVICE_TYPE g_DeviceType_IRDongle = { { 0, 0, 0 } };

// Address: 0x001BC884
extern "C" XPP_DEVICE_TYPE *XID_Types[3] = { &XDEVICE_TYPE_GAMEPAD_TABLE, &g_DeviceType_Keyboard, &g_DeviceType_IRDongle };

/* The class 0x58 is the input devices' own; the HID class takes in the keyboard
   and the older devices. */
// Address: 0x001BC890
extern "C" USB_CLASS_DRIVER_DESCRIPTION XID_Description = { 0xFFFF0382, XID_Init, XID_AddDevice, XID_RemoveDevice, 3, XID_Types };

// Address: 0x001BC8A8
extern "C" USB_CLASS_DRIVER_DESCRIPTION XID_1Description = { 0xFFFF5882, XID_Init, XID_AddDevice, XID_RemoveDevice, 3, XID_Types };

/* XID_Init fills in the number of devices */
// Address: 0x001BC8C0
USB_RESOURCE_REQUIREMENTS XID_gResourceRequirements = { 0, 0, 0, 1, 0, 2, 0xa, 0, 0, 0 };

// Address: 0x001BC8CC
int g_xidInitialized = 0;

#pragma data_seg(".XPP$ClassXID")

// Address: 0x001BC7CC
extern "C" USB_CLASS_DRIVER_DESCRIPTION *XID_DescriptionPointer = &XID_Description;

// Address: 0x001BC7D0
extern "C" USB_CLASS_DRIVER_DESCRIPTION *XID_1DescriptionPointer = &XID_1Description;

#pragma data_seg()

#pragma code_seg(".XPPCINIT")

// Address: 0x001BCAA3
// Status: matching
extern "C" void __stdcall XID_Init(IUsbInit *UsbInit)
{
	ULONG count;
	ULONG i;
	XID_OPEN_DEVICE *openDevice;

	if (!g_xidInitialized) {
		g_xidInitialized = 1;
		XID_Globals.DeviceNodeCount = XID_MAXIMUM_DEVICES;
		if (!UsbInit->UseDefaultCount()) {
			count = XID_TypeTable[XID_DEVTYPE_GAMEPAD].bRemainingHandles = (UCHAR)UsbInit->GetMaxDeviceTypeCount(XDEVICE_TYPE_GAMEPAD);
			count += XID_TypeTable[XID_DEVTYPE_KEYBOARD].bRemainingHandles = (UCHAR)UsbInit->GetMaxDeviceTypeCount(&g_DeviceType_Keyboard);
			count += XID_TypeTable[XID_DEVTYPE_IRREMOTE].bRemainingHandles = (UCHAR)UsbInit->GetMaxDeviceTypeCount(&g_DeviceType_IRDongle);
		} else {
			count = XID_TypeTable[XID_DEVTYPE_GAMEPAD].bRemainingHandles +
				XID_TypeTable[XID_DEVTYPE_KEYBOARD].bRemainingHandles +
				XID_TypeTable[XID_DEVTYPE_IRREMOTE].bRemainingHandles;
		}
		if (count > XID_Globals.DeviceNodeCount) {
			count = XID_Globals.DeviceNodeCount;
		}

		/* the open devices, and the nodes behind them */
		openDevice = (XID_OPEN_DEVICE *)ExAllocatePool(count * sizeof(XID_OPEN_DEVICE) +
			XID_Globals.DeviceNodeCount * sizeof(XID_DEVICE_NODE));
		XID_Globals.DeviceHandles = NULL;
		for (i = 0; i < count; i++) {
			XID_FreeHandle(openDevice++);
		}
		XID_Globals.DeviceNodeInUseCount = 0;
		XID_Globals.DeviceNodes = (XID_DEVICE_NODE *)openDevice;
		for (i = 0; i < XID_Globals.DeviceNodeCount; i++) {
			XID_Globals.DeviceNodes[i].InUse = FALSE;
		}

		XID_gResourceRequirements.MaxDevices = (UCHAR)count;
		UsbInit->RegisterResources(&XID_gResourceRequirements);
		KeInitializeTimer(&XID_Globals.EnumWatchdogTimer);
	}
}

#pragma code_seg(".XPPCODE")

// Address: 0x001BDAE1
// Status: matching
__inline void XID_SetEnumWatchdog(void)
{
	LARGE_INTEGER dueTime;

	dueTime.QuadPart = XID_ENUMERATION_TIMEOUT;
	KeSetTimer(&XID_Globals.EnumWatchdogTimer, dueTime, &XID_Globals.EnumWatchdogTimerDpc);
}

__inline void XID_ClearEnumWatchdog(void)
{
	KeCancelTimer(&XID_Globals.EnumWatchdogTimer);
}

// Address: 0x001BDAFC
// Status: matching
void __stdcall XID_WatchdogTimerProc(KDPC *Dpc, PVOID pvDevice, PVOID SystemArgument1, PVOID SystemArgument2)
{
	((IUsbDevice *)pvDevice)->CancelRequest(&XID_Globals.EnumUrb);
}

// Address: 0x001BE689
// Status: matching
extern "C" void __stdcall XID_AddDevice(IUsbDevice *Device)
{
	XID_DEVICE_NODE *node;
	const USB_ENDPOINT_DESCRIPTOR *endpoint;
	UCHAR index = 0;

	if (XID_Globals.DeviceNodeInUseCount < XID_Globals.DeviceNodeCount) {
		while (XID_Globals.DeviceNodes[index].InUse) {
			index++;
		}
		XID_Globals.DeviceNodeInUseCount++;
		XID_Globals.EnumNode = index;
		node = &XID_Globals.DeviceNodes[index];
		Device->SetExtension(node);
		node->Device = Device;
		node->InUse = TRUE;
		node->PendingRemove = FALSE;
		node->Opened = FALSE;
		node->Ready = FALSE;
		node->InterfaceNumber = Device->GetInterfaceNumber();
		node->OpenDevice = NULL;

		endpoint = Device->GetEndpointDescriptor(USB_ENDPOINT_TYPE_INTERRUPT, TRUE, 0);
		node->EndpointAddressIn = endpoint->bEndpointAddress;
		node->MaxPacketIn = (UCHAR)endpoint->wMaxPacketSize;
		endpoint = Device->GetEndpointDescriptor(USB_ENDPOINT_TYPE_INTERRUPT, FALSE, 0);
		if (endpoint) {
			node->EndpointAddressOut = endpoint->bEndpointAddress;
			node->MaxPacketOut = (UCHAR)endpoint->wMaxPacketSize;
		} else {
			node->EndpointAddressOut = 0;
			node->MaxPacketOut = 0;
		}

		USB_BUILD_CONTROL_TRANSFER(&XID_Globals.EnumUrb.ControlTransfer, NULL, XID_Globals.EnumXidDescriptor,
			XID_DESCRIPTOR_SIZE, USB_TRANSFER_DIRECTION_IN,
			(PURB_COMPLETE_PROC)XID_EnumStage1, node, TRUE,
			USB_DEVICE_TO_HOST | USB_VENDOR_COMMAND | USB_COMMAND_TO_INTERFACE,
			USB_REQUEST_GET_DESCRIPTOR, XID_DESCRIPTOR_TYPE << 8, node->InterfaceNumber, XID_DESCRIPTOR_SIZE);
		KeInitializeDpc(&XID_Globals.EnumWatchdogTimerDpc, XID_WatchdogTimerProc, Device);
		XID_SetEnumWatchdog();
		Device->SubmitRequest(&XID_Globals.EnumUrb);
	} else {
		Device->AddComplete(USBD_STATUS_NO_MEMORY);
	}
}

// Address: 0x001BE388
// Status: matching
void __stdcall XID_EnumStage1(URB *Urb, XID_DEVICE_NODE *XidNode)
{
	XID_ClearEnumWatchdog();
	if (USBD_ERROR(Urb->Header.Status)) {
		XID_EnumLegacy1(Urb, XidNode);
		return;
	}

	XidNode->TypeIndex = XID_ENUM_DESCRIPTOR->bType - 1;
	XidNode->SubType = XID_ENUM_DESCRIPTOR->bSubType;
	XidNode->bMaxInputReportSize = XID_ENUM_DESCRIPTOR->bMaxInputReportSize;
	XidNode->bMaxOutputReportSize = XID_ENUM_DESCRIPTOR->bMaxOutputReportSize;

	if (XidNode->TypeIndex < sizeof(XID_TypeTable) / sizeof(XID_TypeTable[0]) &&
		XID_ENUM_DESCRIPTOR->bMaxInputReportSize >= XID_MINIMUM_INPUT_REPORT_SIZE &&
		XID_ENUM_DESCRIPTOR->bMaxInputReportSize <= XID_MAXIMUM_INPUT_REPORT_SIZE &&
		XidNode->bMaxInputReportSize <= XidNode->MaxPacketIn &&
		(!XidNode->EndpointAddressOut || XidNode->bMaxOutputReportSize <= XidNode->MaxPacketOut)) {
		XidNode->Device->SetClassSpecificType(XidNode->TypeIndex);
		XidNode->Device->AddComplete(USBD_STATUS_SUCCESS);
		XidNode->Ready = TRUE;
	} else {
		XidNode->Device->SetExtension(NULL);
		XidNode->Device->AddComplete(USBD_STATUS_UNSUPPORTED_DEVICE);
		XidNode->InUse = FALSE;
		XidNode->Device = NULL;
		XID_Globals.DeviceNodeInUseCount--;
	}
}

// Address: 0x001BE0B4
// Status: matching
extern "C" void __stdcall XID_RemoveDevice(IUsbDevice *Device)
{
	XID_DEVICE_NODE *node = (XID_DEVICE_NODE *)Device->GetExtension();
	XID_OPEN_DEVICE *openDevice = node->OpenDevice;

	node->PendingRemove = TRUE;
	if (openDevice) {
		if (node->TypeIndex == XID_DEVTYPE_KEYBOARD && XID_pKeyboardServices) {
			XID_pKeyboardServices->pfnRemove(openDevice);
		}
		XID_fCloseEndpoints(node->OpenDevice);
	} else {
		XID_fRemoveDeviceComplete(node);
	}
}

// Address: 0x001BDB0D
// Status: matching
void __fastcall XID_fRemoveDeviceComplete(XID_DEVICE_NODE *XidNode)
{
	XidNode->Device->SetExtension(NULL);
	XidNode->Device->RemoveComplete();
	XidNode->Device = NULL;
	XidNode->InUse = FALSE;
	XID_Globals.DeviceNodeInUseCount--;
}

// Address: 0x001BDB30
// Status: matching
XID_DEVICE_NODE *__fastcall XID_fFindNode(UCHAR TypeIndex, ULONG Port)
{
	XID_DEVICE_NODE *node = NULL;
	UCHAR i;

	for (i = 0; i < XID_Globals.DeviceNodeCount; i++) {
		if (XID_Globals.DeviceNodes[i].InUse &&
			XID_Globals.DeviceNodes[i].Device->GetPort() == Port &&
			XID_Globals.DeviceNodes[i].TypeIndex == TypeIndex &&
			XID_Globals.DeviceNodes[i].Ready &&
			!XID_Globals.DeviceNodes[i].PendingRemove) {
			node = &XID_Globals.DeviceNodes[i];
		}
	}
	return node;
}

// Address: 0x001BE43B
// Status: matching
DWORD __fastcall XID_fOpenDevice(UCHAR XidType, ULONG Port, PXID_OPEN_DEVICE *OpenDevice, PXINPUT_POLLING_PARAMETERS PollingParameters)
{
	DWORD status = ERROR_SUCCESS;
	BOOL closeDevice = FALSE;
	KIRQL oldIrql;
	XID_DEVICE_NODE *node;
	XID_OPEN_DEVICE *openDevice;
	XID_REPORT_TYPE_INFO *reportInfo;
	LONG usbdStatus;

	*OpenDevice = NULL;
	oldIrql = KeRaiseIrqlToDpcLevel();

	node = XID_fFindNode(XidType, Port);
	if (!node) {
		status = ERROR_DEVICE_NOT_CONNECTED;
	} else if (node->OpenDevice) {
		status = ERROR_SHARING_VIOLATION;
	} else if (!XID_TypeTable[XidType].bRemainingHandles) {
		status = ERROR_OUTOFMEMORY;
	} else {
		XID_TypeTable[XidType].bRemainingHandles--;
		openDevice = XID_AllocateHandle();
		memset(openDevice, 0, sizeof(XID_OPEN_DEVICE));
		openDevice->TypeIndex = XidType;
		openDevice->XidNode = node;
		openDevice->AutoPoll = PollingParameters->fAutoPoll;
		node->OpenDevice = openDevice;
		closeDevice = TRUE;

		usbdStatus = XID_fOpenEndpoints(openDevice, PollingParameters);
		if (USBD_SUCCESS(usbdStatus)) {
			KEVENT event;
			ULONG reportSize;

			/* the report is the default one until the device sends its own */
			reportInfo = XID_TypeTable[node->TypeIndex].pInputReportInfoList;
			memcpy(&openDevice->ReportForUrb[XID_REPORT_HEADER], reportInfo->pDefaultValues, reportInfo->bCurrentSize);
			memcpy(openDevice->Report, &openDevice->ReportForUrb[XID_REPORT_HEADER], sizeof(openDevice->Report));

			KeInitializeEvent(&event, SynchronizationEvent, FALSE);
			reportSize = node->bMaxInputReportSize;
			USB_BUILD_CONTROL_TRANSFER(&openDevice->Urb.ControlTransfer, NULL, openDevice->ReportForUrb,
				reportSize, USB_TRANSFER_DIRECTION_IN,
				(PURB_COMPLETE_PROC)XID_SyncComplete, &event, TRUE,
				USB_DEVICE_TO_HOST | USB_CLASS_COMMAND | USB_COMMAND_TO_INTERFACE,
				XID_COMMAND_GET_REPORT, XID_REPORT_TYPE_INPUT, node->InterfaceNumber, (USHORT)reportSize);
			node->Device->SubmitRequest(&openDevice->Urb);
			KeLowerIrql(oldIrql);
			KeWaitForSingleObject(&event, Executive, KernelMode, FALSE, NULL);
			oldIrql = KeRaiseIrqlToDpcLevel();

			if (openDevice->XidNode && !node->PendingRemove) {
				if (USBD_SUCCESS(openDevice->Urb.Header.Status)) {
					XID_TypeTable[node->TypeIndex].pfnProcessNewData(openDevice);
				}
				if (openDevice->TypeIndex == XID_DEVTYPE_KEYBOARD && XID_pKeyboardServices) {
					XID_pKeyboardServices->pfnOpen(openDevice);
				}
				USB_BUILD_BULK_OR_INTERRUPT_TRANSFER(&openDevice->Urb.BulkOrInterruptTransfer,
					openDevice->InterruptInEndpointHandle, openDevice->ReportForUrb, node->bMaxInputReportSize,
					USB_TRANSFER_DIRECTION_IN, (PURB_COMPLETE_PROC)XID_NewInterruptData, openDevice, TRUE);
				if (openDevice->AutoPoll) {
					node->Device->SubmitRequest(&openDevice->Urb);
				}
				*OpenDevice = openDevice;
				closeDevice = FALSE;
			} else {
				status = ERROR_DEVICE_NOT_CONNECTED;
			}
		} else {
			status = IUsbDevice::Win32FromUsbdStatus(usbdStatus);
		}
	}

	KeLowerIrql(oldIrql);
	if (closeDevice) {
		XID_fCloseDevice(openDevice);
	}
	return status;
}

// Address: 0x001BDB9E
// Status: matching
LONG __fastcall XID_fOpenEndpoints(XID_OPEN_DEVICE *OpenDevice, XINPUT_POLLING_PARAMETERS *PollingParameters)
{
	XID_DEVICE_NODE *node = OpenDevice->XidNode;
	LONG status;

	OpenDevice->Urb.OpenEndpoint.Hdr.Length = sizeof(URB_OPEN_ENDPOINT);
	OpenDevice->Urb.OpenEndpoint.Hdr.Function = URB_FUNCTION_OPEN_DEFAULT_ENDPOINT;
	OpenDevice->Urb.OpenEndpoint.Hdr.CompleteProc = NULL;
	status = node->Device->SubmitRequest(&OpenDevice->Urb);
	if (USBD_SUCCESS(status)) {
		OpenDevice->ControlEndpointOpen = TRUE;
		USB_BUILD_OPEN_ENDPOINT(&OpenDevice->Urb.OpenEndpoint, node->EndpointAddressIn,
			USB_ENDPOINT_TYPE_INTERRUPT, XID_INTERRUPT_PACKET_SIZE, PollingParameters->bInputInterval);
		status = node->Device->SubmitRequest(&OpenDevice->Urb);
		if (USBD_SUCCESS(status)) {
			OpenDevice->InterruptInEndpointHandle = OpenDevice->Urb.OpenEndpoint.EndpointHandle;
			if (PollingParameters->fInterruptOut && node->EndpointAddressOut) {
				USB_BUILD_OPEN_ENDPOINT(&OpenDevice->Urb.OpenEndpoint, node->EndpointAddressOut,
					USB_ENDPOINT_TYPE_INTERRUPT, XID_INTERRUPT_PACKET_SIZE, PollingParameters->bOutputInterval);
				status = node->Device->SubmitRequest(&OpenDevice->Urb);
				if (USBD_SUCCESS(status)) {
					OpenDevice->InterruptOutEndpointHandle = OpenDevice->Urb.OpenEndpoint.EndpointHandle;
				}
			}
		}
	}
	return status;
}

// Address: 0x002647B0
XID_GLOBALS XID_Globals;

// Address: 0x001BE0F3
// Status: matching
void __fastcall XID_fCloseDevice(XID_OPEN_DEVICE *OpenDevice)
{
	KEVENT event;
	KIRQL oldIrql = KeRaiseIrqlToDpcLevel();

	if (OpenDevice->XidNode) {
		if (OpenDevice->TypeIndex == XID_DEVTYPE_KEYBOARD && XID_pKeyboardServices) {
			XID_pKeyboardServices->pfnClose(OpenDevice);
		}
		OpenDevice->ClosePending = TRUE;
		KeInitializeEvent(&event, NotificationEvent, FALSE);
		OpenDevice->CloseEvent = &event;
		XID_fCloseEndpoints(OpenDevice);
		KeLowerIrql(oldIrql);
		KeWaitForSingleObject(&event, Executive, KernelMode, FALSE, NULL);
	} else {
		KeLowerIrql(oldIrql);
	}

	XID_TypeTable[OpenDevice->TypeIndex].bRemainingHandles++;
	XID_FreeHandle(OpenDevice);
}

// Address: 0x001BDF87
// Status: matching
void __fastcall XID_fCloseEndpoints(XID_OPEN_DEVICE *OpenDevice)
{
	if (!OpenDevice->EndpointsPendingClose) {
		OpenDevice->EndpointsPendingClose = TRUE;
		XID_CloseEndpointStateMachine(&OpenDevice->CloseUrb, OpenDevice);
	}
}

// Address: 0x001BDC49
// Status: matching
void __stdcall XID_CloseEndpointStateMachine(URB_CLOSE_ENDPOINT *CloseUrb, XID_OPEN_DEVICE *OpenDevice)
{
	XID_DEVICE_NODE *node = OpenDevice->XidNode;
	IUsbDevice *device = node->Device;

	if (OpenDevice->ControlEndpointOpen) {
		CloseUrb->Hdr.Length = sizeof(URB_CLOSE_ENDPOINT);
		CloseUrb->Hdr.Function = URB_FUNCTION_CLOSE_DEFAULT_ENDPOINT;
		CloseUrb->Hdr.CompleteProc = (PURB_COMPLETE_PROC)XID_CloseEndpointStateMachine;
		CloseUrb->Hdr.CompleteContext = OpenDevice;
		OpenDevice->ControlEndpointOpen = FALSE;
	} else if (OpenDevice->InterruptInEndpointHandle) {
		CloseUrb->Hdr.Length = sizeof(URB_CLOSE_ENDPOINT);
		CloseUrb->Hdr.Function = URB_FUNCTION_CLOSE_ENDPOINT;
		CloseUrb->Hdr.CompleteProc = (PURB_COMPLETE_PROC)XID_CloseEndpointStateMachine;
		CloseUrb->Hdr.CompleteContext = OpenDevice;
		CloseUrb->EndpointHandle = OpenDevice->InterruptInEndpointHandle;
		OpenDevice->InterruptInEndpointHandle = NULL;
	} else if (OpenDevice->InterruptOutEndpointHandle) {
		CloseUrb->Hdr.Length = sizeof(URB_CLOSE_ENDPOINT);
		CloseUrb->Hdr.Function = URB_FUNCTION_CLOSE_ENDPOINT;
		CloseUrb->Hdr.CompleteProc = (PURB_COMPLETE_PROC)XID_CloseEndpointStateMachine;
		CloseUrb->Hdr.CompleteContext = OpenDevice;
		CloseUrb->EndpointHandle = OpenDevice->InterruptOutEndpointHandle;
		OpenDevice->InterruptOutEndpointHandle = NULL;
	} else {
		node->OpenDevice = NULL;
		OpenDevice->XidNode = NULL;
		if (node->PendingRemove) {
			XID_fRemoveDeviceComplete(node);
		}
		if (OpenDevice->ClosePending) {
			KeSetEvent(OpenDevice->CloseEvent, 0, FALSE);
		}
		return;
	}
	device->SubmitRequest((URB *)CloseUrb);
}

// Address: 0x001BDCFA
// Status: matching
void __stdcall XID_NewInterruptData(URB *Urb, XID_OPEN_DEVICE *OpenDevice)
{
	XID_DEVICE_NODE *node = OpenDevice->XidNode;

	if (OpenDevice->ClosePending || node->PendingRemove) {
		return;
	}

	if (USBD_SUCCESS(Urb->Header.Status)) {
		XID_TypeTable[node->TypeIndex].pfnProcessNewData(OpenDevice);
		OpenDevice->PacketNumber++;
		OpenDevice->OutstandingPoll = FALSE;
		Urb->CommonTransfer.TransferBufferLength = node->bMaxInputReportSize;
		if (OpenDevice->AutoPoll) {
			node->Device->SubmitRequest(Urb);
		}
	} else {
		USB_BUILD_CONTROL_TRANSFER(&Urb->ControlTransfer, NULL, NULL, 0, USB_TRANSFER_DIRECTION_SETUP,
			(PURB_COMPLETE_PROC)XID_ClearInputStallComplete, OpenDevice, FALSE,
			USB_HOST_TO_DEVICE | USB_COMMAND_TO_ENDPOINT,
			USB_REQUEST_CLEAR_FEATURE, USB_FEATURE_ENDPOINT_STALL, node->EndpointAddressIn, 0);
		node->Device->SubmitRequest(Urb);
	}
}

// Address: 0x001BDD97
// Status: matching
void __stdcall XID_ClearInputStallComplete(URB *Urb, XID_OPEN_DEVICE *OpenDevice)
{
	XID_DEVICE_NODE *node = OpenDevice->XidNode;

	if (node->PendingRemove || OpenDevice->ClosePending) {
		return;
	}

	if (USBD_SUCCESS(Urb->Header.Status)) {
		Urb->GetSetEndpointState.Hdr.CompleteProc = NULL;
		Urb->GetSetEndpointState.Hdr.Length = sizeof(URB_GET_SET_ENDPOINT_STATE);
		Urb->GetSetEndpointState.Hdr.Function = URB_FUNCTION_SET_ENDPOINT_STATE;
		Urb->GetSetEndpointState.EndpointHandle = OpenDevice->InterruptInEndpointHandle;
		Urb->GetSetEndpointState.EndpointState = USBD_ENDPOINT_RESET_DATA_TOGGLE;
		node->Device->SubmitRequest(Urb);

		USB_BUILD_BULK_OR_INTERRUPT_TRANSFER(&OpenDevice->Urb.BulkOrInterruptTransfer,
			OpenDevice->InterruptInEndpointHandle, OpenDevice->ReportForUrb, node->bMaxInputReportSize,
			USB_TRANSFER_DIRECTION_IN, (PURB_COMPLETE_PROC)XID_NewInterruptData, OpenDevice, TRUE);
		node->Device->SubmitRequest(Urb);
	} else {
		node->Device->DeviceNotResponding();
	}
}

// Address: 0x001BDE21
// Status: matching
void __fastcall XID_ProcessGamepadData(XID_OPEN_DEVICE *OpenDevice)
{
	ULONG length = OpenDevice->Urb.CommonTransfer.TransferBufferLength;
	XINPUT_GAMEPAD *gamepad = (XINPUT_GAMEPAD *)OpenDevice->Report;
	int i;

	if (length < XID_REPORT_HEADER) {
		return;
	}
	memcpy(gamepad, &OpenDevice->ReportForUrb[XID_REPORT_HEADER], length - XID_REPORT_HEADER);

	if (gamepad->wButtons & XID_GAMEPAD_ACTIVITY_BUTTONS) {
		XAutoPowerDownResetTimer();
		return;
	}
	for (i = XINPUT_GAMEPAD_A; i <= XINPUT_GAMEPAD_RIGHT_TRIGGER; i++) {
		if (gamepad->bAnalogButtons[i]) {
			XAutoPowerDownResetTimer();
			return;
		}
	}
}

// Address: 0x001BDE62
// Status: matching
void __fastcall XID_ProcessIRRemoteData(XID_OPEN_DEVICE *OpenDevice)
{
	memcpy(OpenDevice->Report, &OpenDevice->ReportForUrb[XID_REPORT_HEADER],
		OpenDevice->Urb.CommonTransfer.TransferBufferLength - XID_REPORT_HEADER);
	XAutoPowerDownResetTimer();
}

// Address: 0x001BDE86
// Status: matching
void __fastcall XID_ProcessNewKeyboardData(XID_OPEN_DEVICE *OpenDevice)
{
	/* a boot keyboard's report has no header */
	memcpy(OpenDevice->Report, OpenDevice->ReportForUrb, HID_BOOT_KEYBOARD_REPORT_SIZE);
	if (XID_pKeyboardServices) {
		XID_pKeyboardServices->pfnNewData(OpenDevice, OpenDevice->Report);
		XAutoPowerDownResetTimer();
	}
}

// Address: 0x001BE198
// Status: matching
ULONG __fastcall XID_fSendDeviceReport(XID_OPEN_DEVICE *OpenDevice, XINPUT_FEEDBACK_INTERNAL *OutputReport)
{
	XID_DEVICE_NODE *node = OpenDevice->XidNode;
	KIRQL oldIrql = KeRaiseIrqlToDpcLevel();
	UCHAR *buffer;
	URB *urb;

	if (!node || node->PendingRemove) {
		OutputReport->dwStatus = ERROR_DEVICE_NOT_CONNECTED;
	} else if (!node->bMaxOutputReportSize) {
		OutputReport->dwStatus = ERROR_NOT_SUPPORTED;
	} else {
		if (OutputReport->hEvent) {
			if (!NT_SUCCESS(ObReferenceObjectByHandle(OutputReport->hEvent, ExEventObjectType,
				(PVOID *)&OutputReport->Internal.CompletionEvent))) {
				OutputReport->hEvent = NULL;
				OutputReport->Internal.CompletionEvent = NULL;
			}
		} else {
			OutputReport->Internal.CompletionEvent = NULL;
		}

		if (node->bMaxOutputReportSize < OutputReport->Internal.bSize) {
			OutputReport->Internal.bSize = node->bMaxOutputReportSize;
		}
		if (XID_TypeTable[node->TypeIndex].ulFlags & XID_TYPE_NO_OUTPUT_HEADER) {
			buffer = (UCHAR *)(&OutputReport->Internal.bSize + 1);
		} else {
			buffer = &OutputReport->Internal.bReportId;
		}

		urb = &OutputReport->Internal.Urb;
		if (OpenDevice->InterruptOutEndpointHandle) {
			USB_BUILD_BULK_OR_INTERRUPT_TRANSFER(&OutputReport->Internal.Urb.BulkOrInterruptTransfer,
				OpenDevice->InterruptOutEndpointHandle, buffer, OutputReport->Internal.bSize,
				USB_TRANSFER_DIRECTION_OUT, (PURB_COMPLETE_PROC)XID_OutputComplete, OutputReport, FALSE);
		} else {
			USB_BUILD_CONTROL_TRANSFER(&OutputReport->Internal.Urb.ControlTransfer, NULL, buffer, OutputReport->Internal.bSize,
				USB_TRANSFER_DIRECTION_OUT, (PURB_COMPLETE_PROC)XID_OutputComplete, OutputReport, FALSE,
				USB_HOST_TO_DEVICE | USB_CLASS_COMMAND | USB_COMMAND_TO_INTERFACE,
				HID_REQUEST_SET_REPORT, XID_REPORT_TYPE_OUTPUT | OutputReport->Internal.bReportId,
				node->InterfaceNumber, OutputReport->Internal.bSize);
		}
		OutputReport->Internal.OpenDevice = OpenDevice;
		OutputReport->dwStatus = IUsbDevice::Win32FromUsbdStatus(node->Device->SubmitRequest(urb));
	}

	KeLowerIrql(oldIrql);
	return OutputReport->dwStatus;
}

// Address: 0x001BDFA5
// Status: matching
void __stdcall XID_OutputComplete(URB *Urb, XINPUT_FEEDBACK_INTERNAL *OutputReport)
{
	XID_OPEN_DEVICE *openDevice = OutputReport->Internal.OpenDevice;
	XID_DEVICE_NODE *node = openDevice->XidNode;

	if (openDevice->ClosePending || node->PendingRemove) {
		Urb->Header.Status = USBD_STATUS_NO_DEVICE;
	}

	if (Urb->Header.Status == USBD_STATUS_STALL_PID &&
		Urb->Header.Function == URB_FUNCTION_BULK_OR_INTERRUPT_TRANSFER) {
		USB_BUILD_CONTROL_TRANSFER(&Urb->ControlTransfer, NULL, NULL, 0, USB_TRANSFER_DIRECTION_SETUP,
			(PURB_COMPLETE_PROC)XID_ClearOutputStallComplete, OutputReport, FALSE,
			USB_HOST_TO_DEVICE | USB_COMMAND_TO_ENDPOINT,
			USB_REQUEST_CLEAR_FEATURE, USB_FEATURE_ENDPOINT_STALL, node->EndpointAddressOut, 0);
		node->Device->SubmitRequest(Urb);
	} else {
		XID_fOutputComplete1(Urb, OutputReport);
	}
}

// Address: 0x001BDEA9
// Status: matching
void __fastcall XID_fOutputComplete1(URB *Urb, XINPUT_FEEDBACK_INTERNAL *OutputReport)
{
	KEVENT *event = OutputReport->Internal.CompletionEvent;

	OutputReport->dwStatus = IUsbDevice::Win32FromUsbdStatus(Urb->Header.Status);
	if (event) {
		KeSetEvent(event, 0, FALSE);
		ObDereferenceObject(event);
	}
}

// Address: 0x001BDED6
// Status: matching
void __stdcall XID_ClearOutputStallComplete(URB *Urb, XINPUT_FEEDBACK_INTERNAL *OutputReport)
{
	XID_OPEN_DEVICE *openDevice = OutputReport->Internal.OpenDevice;
	XID_DEVICE_NODE *node = openDevice->XidNode;

	if (!openDevice->ClosePending && !node->PendingRemove) {
		if (USBD_SUCCESS(Urb->Header.Status)) {
			Urb->GetSetEndpointState.Hdr.CompleteProc = NULL;
			Urb->GetSetEndpointState.Hdr.Length = sizeof(URB_GET_SET_ENDPOINT_STATE);
			Urb->GetSetEndpointState.Hdr.Function = URB_FUNCTION_SET_ENDPOINT_STATE;
			Urb->GetSetEndpointState.EndpointHandle = openDevice->InterruptOutEndpointHandle;
			Urb->GetSetEndpointState.EndpointState = USBD_ENDPOINT_RESET_DATA_TOGGLE;
			node->Device->SubmitRequest(Urb);
		}
		/* the report did not go out */
		Urb->Header.Status = USBD_STATUS_STALL_PID;
	} else {
		Urb->Header.Status = USBD_STATUS_NO_DEVICE;
	}
	XID_fOutputComplete1(Urb, OutputReport);
}

// Address: 0x001BDF3C
// Status: matching
void __stdcall XID_SyncComplete(URB *Urb, KEVENT *SyncEvent)
{
	KeSetEvent(SyncEvent, 0, FALSE);
}

// Address: 0x001BE2C4
// Status: matching
void __stdcall XID_EnumLegacy1(URB *Urb, XID_DEVICE_NODE *XidNode)
{
	const USB_INTERFACE_DESCRIPTOR *descriptor = XidNode->Device->GetInterfaceDescriptor();

	if (descriptor->bInterfaceClass == USB_INTERFACE_CLASS_HID &&
		descriptor->bInterfaceProtocol == HID_PROTOCOL_KEYBOARD) {
		USB_BUILD_CONTROL_TRANSFER(&XID_Globals.EnumUrb.ControlTransfer, NULL, NULL, 0, USB_TRANSFER_DIRECTION_SETUP,
			(PURB_COMPLETE_PROC)XID_EnumKeyboard, XidNode, TRUE,
			USB_HOST_TO_DEVICE | USB_CLASS_COMMAND | USB_COMMAND_TO_INTERFACE,
			HID_REQUEST_SET_PROTOCOL, HID_BOOT_PROTOCOL, XidNode->InterfaceNumber, 0);
		XID_SetEnumWatchdog();
		XidNode->Device->SubmitRequest(&XID_Globals.EnumUrb);
	} else {
		XidNode->Device->SetExtension(NULL);
		XidNode->Device->AddComplete(USBD_STATUS_UNSUPPORTED_DEVICE);
		XidNode->InUse = FALSE;
		XidNode->Device = NULL;
		XID_Globals.DeviceNodeInUseCount--;
	}
}

// Address: 0x001BE029
// Status: matching
void __stdcall XID_EnumKeyboard(URB *Urb, XID_DEVICE_NODE *XidNode)
{
	XID_ClearEnumWatchdog();
	/* whether or not the boot protocol was set */
	USB_BUILD_CONTROL_TRANSFER(&XID_Globals.EnumUrb.ControlTransfer, NULL, NULL, 0, USB_TRANSFER_DIRECTION_SETUP,
		(PURB_COMPLETE_PROC)XID_EnumKeyboardComplete, XidNode, TRUE,
		USB_HOST_TO_DEVICE | USB_CLASS_COMMAND | USB_COMMAND_TO_INTERFACE,
		HID_REQUEST_SET_IDLE, 0, XidNode->InterfaceNumber, 0);
	XID_SetEnumWatchdog();
	XidNode->Device->SubmitRequest(&XID_Globals.EnumUrb);
}

// Address: 0x001BDF4D
// Status: matching
void __stdcall XID_EnumKeyboardComplete(URB *Urb, XID_DEVICE_NODE *XidNode)
{
	XID_ClearEnumWatchdog();
	XidNode->SubType = 0;
	XidNode->TypeIndex = XID_DEVTYPE_KEYBOARD;
	XidNode->bMaxInputReportSize = HID_BOOT_KEYBOARD_REPORT_SIZE;
	XidNode->bMaxOutputReportSize = 1;
	XidNode->Device->SetClassSpecificType(XidNode->TypeIndex);
	XidNode->Device->AddComplete(USBD_STATUS_SUCCESS);
	XidNode->Ready = TRUE;
}
