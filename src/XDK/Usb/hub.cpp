// CompileFlags: /O1giy /Gz /Gy
/* The hub driver: a hub is set up in stages (its descriptors, its configuration,
   the power of its ports), its interrupt endpoint then reports the changes, and a
   port that changed is asked for its status and reset or disabled. A watchdog
   timer stands over the control transfers. Removal goes in stages too. */
#include "segments.h"
#include "usbd.h"

/* usb100.h and chapter 11 of the USB specification */
#define USB_ENDPOINT_DESCRIPTOR_TYPE        0x05
#define USB_HUB_DESCRIPTOR_TYPE             0x29
#define USB_ENDPOINT_TYPE_MASK              0x03

#define C_HUB_LOCAL_POWER                   0
#define C_HUB_OVER_CURRENT                  1
#define PORT_ENABLE                         1
#define PORT_RESET                          4
#define PORT_POWER                          8
#define C_PORT_CONNECTION                   16
#define C_PORT_ENABLE                       17
#define C_PORT_SUSPEND                      18
#define C_PORT_OVER_CURRENT                 19
#define C_PORT_RESET                        20

/* wHubStatus and wHubChange */
#define HUB_CHANGE_LOCAL_POWER              0x0001
#define HUB_CHANGE_OVER_CURRENT             0x0002

/* wPortStatus and wPortChange */
#define PORT_STATUS_CONNECTION              0x0001
#define PORT_STATUS_ENABLE                  0x0002
#define PORT_STATUS_RESET                   0x0010
#define PORT_STATUS_LOW_SPEED               0x0200
#define PORT_CHANGE_CONNECTION              0x0001
#define PORT_CHANGE_ENABLE                  0x0002
#define PORT_CHANGE_SUSPEND                 0x0004
#define PORT_CHANGE_OVER_CURRENT            0x0008
#define PORT_CHANGE_RESET                   0x0010

#define USBHUB_MAXIMUM_HUBS                 6
/* the ports of a hub that are used */
#define USBHUB_MAXIMUM_PORTS                7
#define USBHUB_MAXIMUM_CHANGE_BYTES         4
#define USBHUB_DESCRIPTOR_BUFFER_SIZE       48
#define USBHUB_HUB_DESCRIPTOR_SIZE          8
/* where bNbrPorts is in it */
#define USBHUB_DESCRIPTOR_PORT_COUNT        2
#define USBHUB_INTERRUPT_INTERVAL           16
#define USBHUB_ERROR_LIMIT                  3
#define USBHUB_CONNECT_RETRIES              5

/* What the watchdog stands over */
#define USBHUB_WATCHDOG_ENUMERATION         0
#define USBHUB_WATCHDOG_RESET               1
#define USBHUB_WATCHDOG_DISABLE             2

/* in units of 100 ns, relative */
#define USBHUB_ENUMERATION_TIMEOUT          (-50000000)
#define USBHUB_PORT_TIMEOUT                 (-5000000)

typedef struct _USBHUB_DEVICE_NODE {
	UCHAR InUse : 1;
	UCHAR RemovePending : 1;
	UCHAR PoweringPorts : 1;
	UCHAR NotResponding : 1;
	UCHAR Padding : 4;
	UCHAR InterruptEndpointAddress;
	UCHAR PortCount;
	UCHAR PortProcessIndex;
	/* a bit for each port, the lowest for the hub itself */
	UCHAR PortStatusChangeBitmap;
	/* a bit for each port, the lowest for port 1 */
	UCHAR PortConnectedBitmap;
	UCHAR ErrorCount;
	UCHAR InterruptEndpointMaxPacket;
	URB Urb;
	union {
		/* what the interrupt endpoint reports */
		UCHAR RequestBuffer[USBHUB_MAXIMUM_CHANGE_BYTES];
		/* the answer to GET_STATUS, of the hub or of a port */
		struct {
			USHORT Status;
			USHORT StatusChange;
		} PortStatus;
	};
	PVOID InterruptEndpointHandle;
} USBHUB_DEVICE_NODE;

typedef struct _USBHUB_ENUM_BLOCK {
	UCHAR EnumBuffer[USBHUB_DESCRIPTOR_BUFFER_SIZE];
	URB ResetUrb;
	PVOID ResetContext;
	KTIMER WatchdogTimer;
	KDPC WatchdogTimerDpc;
	ULONG WatchdogReason;
} USBHUB_ENUM_BLOCK;

typedef struct _USBHUB_INFO {
	USHORT NodeCount;
	USHORT NodesInUse;
	USBHUB_DEVICE_NODE Nodes[USBHUB_MAXIMUM_HUBS];
	/* nothing uses it */
	PUCHAR EndpointMemory;
} USBHUB_INFO;

void __stdcall USBHUB_WatchdogTimerProc(KDPC *Dpc, PVOID pvHubDevice, PVOID Unused1, PVOID Unused2);
extern "C" void __stdcall USBHUB_Init(IUsbInit *Unused);
__inline void __stdcall USBHUB_SetEnumWatchdog(ULONG dwReason);
extern "C" void __stdcall USBHUB_AddDevice(IUsbDevice *HubDevice);
void __stdcall USBHUB_EnumHubStage1(URB *Urb, IUsbDevice *HubDevice);
void __stdcall USBHUB_EnumHubStage2(URB *Urb, IUsbDevice *HubDevice);
void __stdcall USBHUB_EnumHubComplete(URB *Urb, IUsbDevice *HubDevice);
void __stdcall USBHUB_PoweringPorts(URB *Urb, IUsbDevice *HubDevice);
void __stdcall USBHUB_ChangeNotifyComplete(URB *Urb, IUsbDevice *HubDevice);
void __stdcall USBHUB_ClearInterruptStallComplete(URB *Urb, IUsbDevice *HubDevice);
void __stdcall USBHUB_PortStatusChange1(IUsbDevice *HubDevice);
void __stdcall USBHUB_PortStatusChange2(URB *Urb, IUsbDevice *HubDevice);
void __stdcall USBHUB_HubStatusChange(URB *Urb, IUsbDevice *HubDevice);
void __stdcall USBHUB_ClearHubFeatureComplete(URB *Urb, IUsbDevice *HubDevice);
void __stdcall USBHUB_PortProcessChange(IUsbDevice *HubDevice);
void __stdcall USBHUB_ClearPortFeatureComplete(URB *Urb, IUsbDevice *HubDevice);
extern "C" void __stdcall USBHUB_RemoveDevice(IUsbDevice *HubDevice);
void __stdcall USBHUB_RemoveHubStage1(IUsbDevice *HubDevice);
void __stdcall USBHUB_RemoveHubStage2(URB *Urb, IUsbDevice *HubDevice);
void __stdcall USBHUB_RemoveHubComplete(URB *Urb, IUsbDevice *HubDevice);
void __stdcall USBHUB_ResetComplete(URB *Urb, IUsbDevice *HubDevice);
void __stdcall USBHUB_DisableComplete(URB *Urb, IUsbDevice *HubDevice);
void __stdcall USBHUB_RelatchPortSpeed(IUsbDevice *HubDevice);
void __stdcall USBHUB_RelatchPortSpeedComplete(URB *Urb, IUsbDevice *HubDevice);

#pragma data_seg(".XPP$Data")

// Address: 0x001BC970
extern "C" XPP_DEVICE_TYPE *USBHUB_Types[1] = { NULL };

// Address: 0x001BC974
extern "C" USB_CLASS_DRIVER_DESCRIPTION USBHUB_Description = { 0x981, USBHUB_Init, USBHUB_AddDevice, USBHUB_RemoveDevice, 1, USBHUB_Types };

#pragma data_seg(".XPP$ClassHub")

// Address: 0x001BC7C4
extern "C" USB_CLASS_DRIVER_DESCRIPTION *USBHUB_DescriptionPointer = &USBHUB_Description;

#pragma data_seg(".XPP$Data")

// Address: 0x002649F0
USBHUB_INFO GLOBAL_HubInfo;

// Address: 0x00264940
USBHUB_ENUM_BLOCK GLOBAL_HubEnum;

#pragma code_seg(".XPPCINIT")

// Address: 0x001BD274
// Status: matching
extern "C" void __stdcall USBHUB_Init(IUsbInit *Unused)
{
	GLOBAL_HubInfo.NodesInUse = 0;
	GLOBAL_HubInfo.NodeCount = USBHUB_MAXIMUM_HUBS;
	KeInitializeTimer(&GLOBAL_HubEnum.WatchdogTimer);
}

#pragma code_seg(".XPPCODE")

// Address: 0x001C1661
// Status: matching
void __stdcall USBHUB_WatchdogTimerProc(KDPC *Dpc, PVOID pvHubDevice, PVOID Unused1, PVOID Unused2)
{
	IUsbDevice *hubDevice = (IUsbDevice *)pvHubDevice;
	USBHUB_DEVICE_NODE *node = (USBHUB_DEVICE_NODE *)hubDevice->GetExtension();

	switch (GLOBAL_HubEnum.WatchdogReason) {
	case USBHUB_WATCHDOG_DISABLE:
		hubDevice->DisableComplete(USBD_STATUS_REQUEST_FAILED, GLOBAL_HubEnum.ResetContext);
		break;
	case USBHUB_WATCHDOG_RESET:
		hubDevice->ResetComplete(USBD_STATUS_REQUEST_FAILED, GLOBAL_HubEnum.ResetContext);
		break;
	case USBHUB_WATCHDOG_ENUMERATION:
		hubDevice->CancelRequest(&node->Urb);
		break;
	}
}

// Address: 0x001C16B5
// Status: matching
__inline void __stdcall USBHUB_SetEnumWatchdog(ULONG dwReason)
{
	LARGE_INTEGER dueTime;

	if (dwReason == USBHUB_WATCHDOG_ENUMERATION) {
		dueTime.QuadPart = USBHUB_ENUMERATION_TIMEOUT;
	} else {
		dueTime.QuadPart = USBHUB_PORT_TIMEOUT;
	}
	GLOBAL_HubEnum.WatchdogReason = dwReason;
	KeSetTimer(&GLOBAL_HubEnum.WatchdogTimer, dueTime, &GLOBAL_HubEnum.WatchdogTimerDpc);
}

__inline void __stdcall USBHUB_ClearEnumWatchdog(void)
{
	KeCancelTimer(&GLOBAL_HubEnum.WatchdogTimer);
}

// Address: 0x001C213A
// Status: matching
extern "C" void __stdcall USBHUB_AddDevice(IUsbDevice *HubDevice)
{
	USBHUB_DEVICE_NODE *node;
	ULONG index = 0;

	if (GLOBAL_HubInfo.NodesInUse < GLOBAL_HubInfo.NodeCount) {
		while (GLOBAL_HubInfo.Nodes[index].InUse) {
			index++;
		}
		GLOBAL_HubInfo.NodesInUse++;
		node = &GLOBAL_HubInfo.Nodes[index];
		HubDevice->SetExtension(node);
		node->InUse = TRUE;
		node->RemovePending = FALSE;
		node->NotResponding = FALSE;
		node->PortConnectedBitmap = 0;
		node->ErrorCount = 0;

		node->Urb.OpenEndpoint.Hdr.Length = sizeof(URB_OPEN_ENDPOINT);
		node->Urb.OpenEndpoint.Hdr.Function = URB_FUNCTION_OPEN_DEFAULT_ENDPOINT;
		node->Urb.OpenEndpoint.Hdr.CompleteProc = NULL;
		HubDevice->SubmitRequest(&node->Urb);

		USB_BUILD_CONTROL_TRANSFER(&node->Urb.ControlTransfer, NULL, GLOBAL_HubEnum.EnumBuffer,
			USBHUB_DESCRIPTOR_BUFFER_SIZE, USB_TRANSFER_DIRECTION_IN,
			(PURB_COMPLETE_PROC)USBHUB_EnumHubStage1, HubDevice, TRUE,
			USB_DEVICE_TO_HOST,
			USB_REQUEST_GET_DESCRIPTOR, USB_CONFIGURATION_DESCRIPTOR_TYPE << 8, 0, USBHUB_DESCRIPTOR_BUFFER_SIZE);
		KeInitializeDpc(&GLOBAL_HubEnum.WatchdogTimerDpc, USBHUB_WatchdogTimerProc, HubDevice);
		USBHUB_SetEnumWatchdog(USBHUB_WATCHDOG_ENUMERATION);
		HubDevice->SubmitRequest(&node->Urb);
	} else {
		HubDevice->AddComplete(USBD_STATUS_NO_MEMORY);
	}
}

// Address: 0x001C204E
// Status: matching
void __stdcall USBHUB_EnumHubStage1(URB *Urb, IUsbDevice *HubDevice)
{
	USBHUB_DEVICE_NODE *node = (USBHUB_DEVICE_NODE *)HubDevice->GetExtension();
	USB_ENDPOINT_DESCRIPTOR *endpoint;
	ULONG offset;

	USBHUB_ClearEnumWatchdog();
	if (USBD_ERROR(Urb->Header.Status)) {
		USBHUB_RemoveHubStage2(Urb, HubDevice);
		return;
	}

	endpoint = (USB_ENDPOINT_DESCRIPTOR *)GLOBAL_HubEnum.EnumBuffer;
	offset = 0;
	do {
		offset += endpoint->bLength;
		endpoint = (USB_ENDPOINT_DESCRIPTOR *)&GLOBAL_HubEnum.EnumBuffer[offset];
	} while (endpoint->bDescriptorType != USB_ENDPOINT_DESCRIPTOR_TYPE);

	if (endpoint->wMaxPacketSize <= USBHUB_MAXIMUM_CHANGE_BYTES) {
		node->InterruptEndpointMaxPacket = (UCHAR)endpoint->wMaxPacketSize;
	} else {
		node->InterruptEndpointMaxPacket = USBHUB_MAXIMUM_CHANGE_BYTES;
	}
	node->InterruptEndpointAddress = endpoint->bEndpointAddress;

	USB_BUILD_OPEN_ENDPOINT(&Urb->OpenEndpoint, endpoint->bEndpointAddress,
		endpoint->bmAttributes & USB_ENDPOINT_TYPE_MASK, node->InterruptEndpointMaxPacket, USBHUB_INTERRUPT_INTERVAL);
	if (USBD_ERROR(HubDevice->SubmitRequest(Urb))) {
		USBHUB_RemoveHubStage2(Urb, HubDevice);
	} else {
		node->InterruptEndpointHandle = Urb->OpenEndpoint.EndpointHandle;

		USB_BUILD_CONTROL_TRANSFER(&Urb->ControlTransfer, NULL, NULL, 0, USB_TRANSFER_DIRECTION_SETUP,
			(PURB_COMPLETE_PROC)USBHUB_EnumHubStage2, HubDevice, FALSE,
			USB_HOST_TO_DEVICE,
			USB_REQUEST_SET_CONFIGURATION, 1, 0, 0);
		USBHUB_SetEnumWatchdog(USBHUB_WATCHDOG_ENUMERATION);
		HubDevice->SubmitRequest(Urb);
	}
}

// Address: 0x001C1FD2
// Status: matching
void __stdcall USBHUB_EnumHubStage2(URB *Urb, IUsbDevice *HubDevice)
{
	USBHUB_ClearEnumWatchdog();
	if (USBD_ERROR(Urb->Header.Status)) {
		USBHUB_RemoveHubStage1(HubDevice);
		return;
	}

	USB_BUILD_CONTROL_TRANSFER(&Urb->ControlTransfer, NULL, GLOBAL_HubEnum.EnumBuffer,
		USBHUB_HUB_DESCRIPTOR_SIZE, USB_TRANSFER_DIRECTION_IN,
		(PURB_COMPLETE_PROC)USBHUB_EnumHubComplete, HubDevice, TRUE,
		USB_DEVICE_TO_HOST | USB_CLASS_COMMAND | USB_COMMAND_TO_DEVICE,
		USB_REQUEST_GET_DESCRIPTOR, USB_HUB_DESCRIPTOR_TYPE << 8, 0, USBHUB_HUB_DESCRIPTOR_SIZE);
	USBHUB_SetEnumWatchdog(USBHUB_WATCHDOG_ENUMERATION);
	HubDevice->SubmitRequest(Urb);
}

// Address: 0x001C1F3C
// Status: matching
void __stdcall USBHUB_EnumHubComplete(URB *Urb, IUsbDevice *HubDevice)
{
	USBHUB_DEVICE_NODE *node = (USBHUB_DEVICE_NODE *)HubDevice->GetExtension();

	USBHUB_ClearEnumWatchdog();
	if (USBD_ERROR(Urb->Header.Status)) {
		USBHUB_RemoveHubStage1(HubDevice);
		return;
	}

	node->PortCount = GLOBAL_HubEnum.EnumBuffer[USBHUB_DESCRIPTOR_PORT_COUNT];
	if (node->PortCount > USBHUB_MAXIMUM_PORTS) {
		node->PortCount = USBHUB_MAXIMUM_PORTS;
	}
	HubDevice->AddComplete(USBD_STATUS_SUCCESS);

	node->PortProcessIndex = 1;
	USB_BUILD_CONTROL_TRANSFER(&node->Urb.ControlTransfer, NULL, NULL, 0, USB_TRANSFER_DIRECTION_SETUP,
		(PURB_COMPLETE_PROC)USBHUB_PoweringPorts, HubDevice, FALSE,
		USB_HOST_TO_DEVICE | USB_CLASS_COMMAND | USB_COMMAND_TO_OTHER,
		USB_REQUEST_SET_FEATURE, PORT_POWER, 1, 0);
	HubDevice->SubmitRequest(&node->Urb);
}

// Address: 0x001C1D58
// Status: matching
void __stdcall USBHUB_PoweringPorts(URB *Urb, IUsbDevice *HubDevice)
{
	USBHUB_DEVICE_NODE *node = (USBHUB_DEVICE_NODE *)HubDevice->GetExtension();

	if (node->PortProcessIndex == node->PortCount) {
		node->PortProcessIndex = 0;
		USB_BUILD_BULK_OR_INTERRUPT_TRANSFER(&node->Urb.BulkOrInterruptTransfer, node->InterruptEndpointHandle,
			node->RequestBuffer, node->InterruptEndpointMaxPacket, USB_TRANSFER_DIRECTION_IN,
			(PURB_COMPLETE_PROC)USBHUB_ChangeNotifyComplete, HubDevice, TRUE);
	} else {
		Urb->ControlTransfer.SetupPacket.wIndex = ++node->PortProcessIndex;
	}
	HubDevice->SubmitRequest(&node->Urb);
}

// Address: 0x001C1BF1
// Status: matching
void __stdcall USBHUB_ChangeNotifyComplete(URB *Urb, IUsbDevice *HubDevice)
{
	USBHUB_DEVICE_NODE *node = (USBHUB_DEVICE_NODE *)HubDevice->GetExtension();

	if (node->RemovePending) {
		USBHUB_RemoveHubStage1(HubDevice);
		return;
	}

	if (USBD_SUCCESS(Urb->Header.Status)) {
		node->ErrorCount = 0;
		/* bit 0 is the hub's own and bit n that of port n */
		node->PortStatusChangeBitmap = node->RequestBuffer[0] & ((1 << (node->PortCount + 1)) - 1);
		USBHUB_PortStatusChange1(HubDevice);
	} else if (++node->ErrorCount > USBHUB_ERROR_LIMIT) {
		node->NotResponding = TRUE;
		HubDevice->DeviceNotResponding();
	} else {
		USB_BUILD_CONTROL_TRANSFER(&Urb->ControlTransfer, NULL, NULL, 0, USB_TRANSFER_DIRECTION_SETUP,
			(PURB_COMPLETE_PROC)USBHUB_ClearInterruptStallComplete, HubDevice, FALSE,
			USB_HOST_TO_DEVICE | USB_COMMAND_TO_ENDPOINT,
			USB_REQUEST_CLEAR_FEATURE, USB_FEATURE_ENDPOINT_STALL, node->InterruptEndpointAddress, 0);
		HubDevice->SubmitRequest(Urb);
	}
}

// Address: 0x001C1A5A
// Status: matching
void __stdcall USBHUB_ClearInterruptStallComplete(URB *Urb, IUsbDevice *HubDevice)
{
	USBHUB_DEVICE_NODE *node = (USBHUB_DEVICE_NODE *)HubDevice->GetExtension();

	if (node->RemovePending) {
		USBHUB_RemoveHubStage1(HubDevice);
		return;
	}

	if (USBD_ERROR(Urb->Header.Status)) {
		node->NotResponding = TRUE;
		HubDevice->DeviceNotResponding();
		return;
	}

	Urb->GetSetEndpointState.Hdr.CompleteProc = NULL;
	Urb->GetSetEndpointState.Hdr.Length = sizeof(URB_GET_SET_ENDPOINT_STATE);
	Urb->GetSetEndpointState.Hdr.Function = URB_FUNCTION_SET_ENDPOINT_STATE;
	Urb->GetSetEndpointState.EndpointHandle = node->InterruptEndpointHandle;
	Urb->GetSetEndpointState.EndpointState = USBD_ENDPOINT_RESET_DATA_TOGGLE;
	HubDevice->SubmitRequest(Urb);

	USB_BUILD_BULK_OR_INTERRUPT_TRANSFER(&Urb->BulkOrInterruptTransfer, node->InterruptEndpointHandle,
		node->RequestBuffer, node->InterruptEndpointMaxPacket, USB_TRANSFER_DIRECTION_IN,
		(PURB_COMPLETE_PROC)USBHUB_ChangeNotifyComplete, HubDevice, TRUE);
	HubDevice->SubmitRequest(Urb);
}

// Address: 0x001C1DC3
// Status: matching
void __stdcall USBHUB_PortStatusChange1(IUsbDevice *HubDevice)
{
	USBHUB_DEVICE_NODE *node = (USBHUB_DEVICE_NODE *)HubDevice->GetExtension();
	UCHAR mask = 1;

	for (node->PortProcessIndex = 0; node->PortProcessIndex <= node->PortCount; node->PortProcessIndex++, mask <<= 1) {
		if (node->PortStatusChangeBitmap & mask) {
			node->PortStatusChangeBitmap &= ~mask;
			break;
		}
	}

	if (node->PortProcessIndex > node->PortCount) {
		USB_BUILD_BULK_OR_INTERRUPT_TRANSFER(&node->Urb.BulkOrInterruptTransfer, node->InterruptEndpointHandle,
			node->RequestBuffer, node->InterruptEndpointMaxPacket, USB_TRANSFER_DIRECTION_IN,
			(PURB_COMPLETE_PROC)USBHUB_ChangeNotifyComplete, HubDevice, TRUE);
	} else if (node->PortProcessIndex == 0) {
		USB_BUILD_CONTROL_TRANSFER(&node->Urb.ControlTransfer, NULL, &node->PortStatus,
			sizeof(node->PortStatus), USB_TRANSFER_DIRECTION_IN,
			(PURB_COMPLETE_PROC)USBHUB_HubStatusChange, HubDevice, FALSE,
			USB_DEVICE_TO_HOST | USB_CLASS_COMMAND | USB_COMMAND_TO_DEVICE,
			USB_REQUEST_GET_STATUS, 0, 0, sizeof(node->PortStatus));
	} else {
		USB_BUILD_CONTROL_TRANSFER(&node->Urb.ControlTransfer, NULL, &node->PortStatus,
			sizeof(node->PortStatus), USB_TRANSFER_DIRECTION_IN,
			(PURB_COMPLETE_PROC)USBHUB_PortStatusChange2, HubDevice, FALSE,
			USB_DEVICE_TO_HOST | USB_CLASS_COMMAND | USB_COMMAND_TO_OTHER,
			USB_REQUEST_GET_STATUS, 0, node->PortProcessIndex, sizeof(node->PortStatus));
	}
	HubDevice->SubmitRequest(&node->Urb);
}

// Address: 0x001C1AEB
// Status: matching
void __stdcall USBHUB_PortStatusChange2(URB *Urb, IUsbDevice *HubDevice)
{
	USBHUB_DEVICE_NODE *node = (USBHUB_DEVICE_NODE *)HubDevice->GetExtension();

	if (node->RemovePending) {
		USBHUB_RemoveHubStage1(HubDevice);
		return;
	}

	if (USBD_SUCCESS(Urb->Header.Status)) {
		node->ErrorCount = 0;
		USBHUB_PortProcessChange(HubDevice);
	} else if (++node->ErrorCount > USBHUB_ERROR_LIMIT) {
		node->NotResponding = TRUE;
		HubDevice->DeviceNotResponding();
	} else {
		Urb->ControlTransfer.TransferBufferLength = sizeof(node->PortStatus);
		HubDevice->SubmitRequest(Urb);
	}
}

// Address: 0x001C1C98
// Status: matching
void __stdcall USBHUB_HubStatusChange(URB *Urb, IUsbDevice *HubDevice)
{
	USBHUB_DEVICE_NODE *node = (USBHUB_DEVICE_NODE *)HubDevice->GetExtension();

	if (node->RemovePending) {
		USBHUB_RemoveHubStage1(HubDevice);
		return;
	}

	if (USBD_ERROR(Urb->Header.Status)) {
		if (++node->ErrorCount > USBHUB_ERROR_LIMIT) {
			node->NotResponding = TRUE;
			HubDevice->DeviceNotResponding();
		} else {
			Urb->ControlTransfer.TransferBufferLength = sizeof(node->PortStatus);
			HubDevice->SubmitRequest(Urb);
		}
	} else {
		USHORT change = node->PortStatus.StatusChange;
		USHORT feature;

		node->ErrorCount = 0;
		if (change & HUB_CHANGE_LOCAL_POWER) {
			feature = C_HUB_LOCAL_POWER;
			node->PortStatus.StatusChange = change & ~HUB_CHANGE_LOCAL_POWER;
		} else if (change & HUB_CHANGE_OVER_CURRENT) {
			feature = C_HUB_OVER_CURRENT;
			node->PortStatus.StatusChange = change & ~HUB_CHANGE_OVER_CURRENT;
		} else {
			USBHUB_PortStatusChange1(HubDevice);
			return;
		}

		USB_BUILD_CONTROL_TRANSFER(&node->Urb.ControlTransfer, NULL, NULL, 0, USB_TRANSFER_DIRECTION_SETUP,
			(PURB_COMPLETE_PROC)USBHUB_ClearHubFeatureComplete, HubDevice, FALSE,
			USB_HOST_TO_DEVICE | USB_CLASS_COMMAND | USB_COMMAND_TO_DEVICE,
			USB_REQUEST_CLEAR_FEATURE, feature, 0, 0);
		HubDevice->SubmitRequest(&node->Urb);
	}
}

// Address: 0x001C1B46
// Status: matching
void __stdcall USBHUB_ClearHubFeatureComplete(URB *Urb, IUsbDevice *HubDevice)
{
	USBHUB_DEVICE_NODE *node = (USBHUB_DEVICE_NODE *)HubDevice->GetExtension();

	if (node->RemovePending) {
		USBHUB_RemoveHubStage1(HubDevice);
		return;
	}

	if (USBD_ERROR(Urb->Header.Status)) {
		if (++node->ErrorCount > USBHUB_ERROR_LIMIT) {
			node->NotResponding = TRUE;
			HubDevice->DeviceNotResponding();
		} else {
			Urb->ControlTransfer.TransferBufferLength = sizeof(node->PortStatus);
			HubDevice->SubmitRequest(Urb);
		}
	} else {
		node->ErrorCount = 0;
		USBHUB_PortStatusChange1(HubDevice);
	}
}

// Address: 0x001C17D1
// Status: matching
void __stdcall USBHUB_PortProcessChange(IUsbDevice *HubDevice)
{
	USBHUB_DEVICE_NODE *node = (USBHUB_DEVICE_NODE *)HubDevice->GetExtension();
	USHORT change = node->PortStatus.StatusChange;
	USHORT feature;

	if (change & PORT_CHANGE_RESET) {
		if (GLOBAL_HubEnum.WatchdogReason == USBHUB_WATCHDOG_RESET && GLOBAL_HubEnum.ResetContext != NULL) {
			USBD_STATUS status = USBD_STATUS_SUCCESS;
			USHORT portStatus;
			PVOID context;

			USBHUB_ClearEnumWatchdog();
			portStatus = node->PortStatus.Status;
			if (!(portStatus & PORT_STATUS_ENABLE) || (portStatus & PORT_STATUS_RESET)) {
				status = USBD_STATUS_REQUEST_FAILED;
			} else if (portStatus & PORT_STATUS_LOW_SPEED) {
				status = USBD_STATUS_LOWSPEED;
			}
			context = GLOBAL_HubEnum.ResetContext;
			GLOBAL_HubEnum.ResetContext = NULL;
			HubDevice->ResetComplete(status, context);
		}
		node->PortStatus.StatusChange &= ~PORT_CHANGE_RESET;
		feature = C_PORT_RESET;
	} else if (change & PORT_CHANGE_CONNECTION) {
		UCHAR port = node->PortProcessIndex;
		UCHAR mask = 1 << (port - 1);

		if (node->PortStatus.Status & PORT_STATUS_CONNECTION) {
			if (node->PortConnectedBitmap & mask) {
				HubDevice->DeviceDisconnected(port);
			}
			USBHUB_RelatchPortSpeed(HubDevice);
			return;
		}
		if (node->PortConnectedBitmap & mask) {
			node->PortConnectedBitmap &= ~mask;
			HubDevice->DeviceDisconnected(port);
		}
		node->PortStatus.StatusChange &= ~PORT_CHANGE_CONNECTION;
		feature = C_PORT_CONNECTION;
	} else if (change & PORT_CHANGE_ENABLE) {
		node->PortStatus.StatusChange = change & ~PORT_CHANGE_ENABLE;
		feature = C_PORT_ENABLE;
	} else if (change & PORT_CHANGE_SUSPEND) {
		node->PortStatus.StatusChange = change & ~PORT_CHANGE_SUSPEND;
		feature = C_PORT_SUSPEND;
	} else if (change & PORT_CHANGE_OVER_CURRENT) {
		node->PortStatus.StatusChange = change & ~PORT_CHANGE_OVER_CURRENT;
		feature = C_PORT_OVER_CURRENT;
	} else {
		node->PortStatus.StatusChange = 0;
		USBHUB_ClearPortFeatureComplete(&node->Urb, HubDevice);
		return;
	}

	USB_BUILD_CONTROL_TRANSFER(&node->Urb.ControlTransfer, NULL, NULL, 0, USB_TRANSFER_DIRECTION_SETUP,
		(PURB_COMPLETE_PROC)USBHUB_ClearPortFeatureComplete, HubDevice, FALSE,
		USB_HOST_TO_DEVICE | USB_CLASS_COMMAND | USB_COMMAND_TO_OTHER,
		USB_REQUEST_CLEAR_FEATURE, feature, node->PortProcessIndex, 0);
	HubDevice->SubmitRequest(&node->Urb);
}

// Address: 0x001C1E8C
// Status: matching
void __stdcall USBHUB_ClearPortFeatureComplete(URB *Urb, IUsbDevice *HubDevice)
{
	USBHUB_DEVICE_NODE *node = (USBHUB_DEVICE_NODE *)HubDevice->GetExtension();

	if (node->RemovePending) {
		USBHUB_RemoveHubStage1(HubDevice);
	} else if (node->PortStatus.StatusChange != 0) {
		USBHUB_PortProcessChange(HubDevice);
	} else {
		USBHUB_PortStatusChange1(HubDevice);
	}
}

// Address: 0x001C1BA1
// Status: matching
extern "C" void __stdcall USBHUB_RemoveDevice(IUsbDevice *HubDevice)
{
	USBHUB_DEVICE_NODE *node = (USBHUB_DEVICE_NODE *)HubDevice->GetExtension();
	UCHAR port;
	ULONG mask;

	node->RemovePending = TRUE;
	port = 1;
	mask = 1;
	do {
		if (node->PortConnectedBitmap & mask) {
			HubDevice->DeviceDisconnected(port);
			node->PortConnectedBitmap &= ~mask;
		}
		mask <<= 1;
		port++;
	} while (port <= node->PortCount);

	/* otherwise the request that is out comes back and goes on from there */
	if (node->NotResponding) {
		USBHUB_RemoveHubStage1(HubDevice);
	}
}

// Address: 0x001C1A28
// Status: matching
void __stdcall USBHUB_RemoveHubStage1(IUsbDevice *HubDevice)
{
	USBHUB_DEVICE_NODE *node = (USBHUB_DEVICE_NODE *)HubDevice->GetExtension();

	node->Urb.CloseEndpoint.Hdr.Length = sizeof(URB_CLOSE_ENDPOINT);
	node->Urb.CloseEndpoint.Hdr.Function = URB_FUNCTION_CLOSE_ENDPOINT;
	node->Urb.CloseEndpoint.Hdr.CompleteProc = (PURB_COMPLETE_PROC)USBHUB_RemoveHubStage2;
	node->Urb.CloseEndpoint.Hdr.CompleteContext = HubDevice;
	node->Urb.CloseEndpoint.EndpointHandle = node->InterruptEndpointHandle;
	HubDevice->SubmitRequest(&node->Urb);
}

// Address: 0x001C191F
// Status: matching
void __stdcall USBHUB_RemoveHubStage2(URB *Urb, IUsbDevice *HubDevice)
{
	Urb->CloseEndpoint.Hdr.Length = sizeof(URB_CLOSE_ENDPOINT);
	Urb->CloseEndpoint.Hdr.Function = URB_FUNCTION_CLOSE_DEFAULT_ENDPOINT;
	Urb->CloseEndpoint.Hdr.CompleteProc = (PURB_COMPLETE_PROC)USBHUB_RemoveHubComplete;
	Urb->CloseEndpoint.Hdr.CompleteContext = HubDevice;
	HubDevice->SubmitRequest(Urb);
}

// Address: 0x001C16E5
// Status: matching
void __stdcall USBHUB_RemoveHubComplete(URB *Urb, IUsbDevice *HubDevice)
{
	USBHUB_DEVICE_NODE *node = (USBHUB_DEVICE_NODE *)HubDevice->GetExtension();

	HubDevice->SetExtension(NULL);
	node->InUse = FALSE;
	GLOBAL_HubInfo.NodesInUse--;
	if (node->RemovePending) {
		HubDevice->RemoveComplete();
	} else {
		/* the hub never got as far as being added */
		HubDevice->AddComplete(USBD_STATUS_NO_MEMORY);
	}
}

// Address: 0x001C1941
// Status: matching
void __stdcall USBHUB_DisableResetPort(IUsbDevice *HubDevice, UCHAR PortNumber, PVOID Context, UCHAR Disable)
{
	USBHUB_DEVICE_NODE *node = (USBHUB_DEVICE_NODE *)HubDevice->GetExtension();
	UCHAR request = USB_REQUEST_SET_FEATURE;
	USHORT feature = PORT_RESET;
	ULONG reason = USBHUB_WATCHDOG_RESET;
	PURB_COMPLETE_PROC completeProc = (PURB_COMPLETE_PROC)USBHUB_ResetComplete;

	if (node != NULL && node->PortCount >= PortNumber) {
		GLOBAL_HubEnum.ResetContext = Context;
		if (Disable) {
			request = USB_REQUEST_CLEAR_FEATURE;
			feature = PORT_ENABLE;
			completeProc = (PURB_COMPLETE_PROC)USBHUB_DisableComplete;
			reason = USBHUB_WATCHDOG_DISABLE;
		}
		USB_BUILD_CONTROL_TRANSFER(&GLOBAL_HubEnum.ResetUrb.ControlTransfer, NULL, NULL, 0, USB_TRANSFER_DIRECTION_SETUP,
			completeProc, HubDevice, FALSE,
			USB_HOST_TO_DEVICE | USB_CLASS_COMMAND | USB_COMMAND_TO_OTHER,
			request, feature, PortNumber, 0);
		USBHUB_SetEnumWatchdog(reason);
		HubDevice->SubmitRequest(&GLOBAL_HubEnum.ResetUrb);
	} else {
		/* a request to disable is answered as a reset too (original defect) */
		HubDevice->ResetComplete(USBD_STATUS_INVALID_PARAMETER, Context);
	}
}

// Address: 0x001C1724
// Status: matching
void __stdcall USBHUB_ResetComplete(URB *Urb, IUsbDevice *HubDevice)
{
	/* a request that went through ends with the port's change bit, in USBHUB_PortProcessChange */
	if (USBD_ERROR(Urb->Header.Status)) {
		USBHUB_ClearEnumWatchdog();
		HubDevice->ResetComplete(Urb->Header.Status, GLOBAL_HubEnum.ResetContext);
	}
}

// Address: 0x001C1750
// Status: matching
void __stdcall USBHUB_DisableComplete(URB *Urb, IUsbDevice *HubDevice)
{
	USBHUB_ClearEnumWatchdog();
	HubDevice->DisableComplete(Urb->Header.Status, GLOBAL_HubEnum.ResetContext);
}

// Address: 0x001C1774
// Status: matching
void __stdcall USBHUB_RelatchPortSpeed(IUsbDevice *HubDevice)
{
	USBHUB_DEVICE_NODE *node = (USBHUB_DEVICE_NODE *)HubDevice->GetExtension();
	USHORT port = node->PortProcessIndex;

	USB_BUILD_CONTROL_TRANSFER(&node->Urb.ControlTransfer, NULL, NULL, 0, USB_TRANSFER_DIRECTION_SETUP,
		(PURB_COMPLETE_PROC)USBHUB_RelatchPortSpeedComplete, HubDevice, FALSE,
		USB_HOST_TO_DEVICE | USB_CLASS_COMMAND | USB_COMMAND_TO_OTHER,
		USB_REQUEST_CLEAR_FEATURE, PORT_ENABLE, port, 0);
	HubDevice->SubmitRequest(&node->Urb);
}

// Address: 0x001C1EBC
// Status: matching
void __stdcall USBHUB_RelatchPortSpeedComplete(URB *Urb, IUsbDevice *HubDevice)
{
	USBHUB_DEVICE_NODE *node = (USBHUB_DEVICE_NODE *)HubDevice->GetExtension();
	UCHAR port;
	UCHAR mask;

	node->PortStatus.StatusChange &= ~PORT_CHANGE_CONNECTION;
	mask = 1 << (node->PortProcessIndex - 1);
	port = node->PortProcessIndex;
	HubDevice->DeviceConnected(port, USBHUB_CONNECT_RETRIES);
	node->PortConnectedBitmap |= mask;

	USB_BUILD_CONTROL_TRANSFER(&node->Urb.ControlTransfer, NULL, NULL, 0, USB_TRANSFER_DIRECTION_SETUP,
		(PURB_COMPLETE_PROC)USBHUB_ClearPortFeatureComplete, HubDevice, FALSE,
		USB_HOST_TO_DEVICE | USB_CLASS_COMMAND | USB_COMMAND_TO_OTHER,
		USB_REQUEST_CLEAR_FEATURE, C_PORT_CONNECTION, node->PortProcessIndex, 0);
	HubDevice->SubmitRequest(&node->Urb);
}
