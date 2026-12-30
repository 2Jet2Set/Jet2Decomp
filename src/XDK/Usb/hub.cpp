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
#define USB_REQUEST_CLEAR_FEATURE           0x01
#define USB_REQUEST_SET_FEATURE             0x03
#define USB_COMMAND_TO_ENDPOINT             0x02
#define USB_FEATURE_ENDPOINT_STALL          0x0000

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

#define USBD_ENDPOINT_RESET_DATA_TOGGLE     0x00000004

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

/* USBHUB_DEVICE_NODE::Flags */
#define USBHUB_NODE_IN_USE                  0x01
#define USBHUB_NODE_REMOVING                0x02
#define USBHUB_NODE_NOT_RESPONDING          0x08

/* What the watchdog stands over */
#define USBHUB_WATCHDOG_ENUMERATION         0
#define USBHUB_WATCHDOG_RESET               1
#define USBHUB_WATCHDOG_DISABLE             2

/* in units of 100 ns, relative */
#define USBHUB_ENUMERATION_TIMEOUT          (-50000000)
#define USBHUB_PORT_TIMEOUT                 (-5000000)

/* The answer to GET_STATUS, of the hub or of a port */
typedef struct _USBHUB_STATUS {
	USHORT Status;
	USHORT Change;
} USBHUB_STATUS;

typedef struct _USBHUB_DEVICE_NODE {
	UCHAR Flags;
	UCHAR EndpointAddress;
	UCHAR PortCount;
	UCHAR CurrentPort;
	/* a bit for each port, the lowest for port 1 */
	UCHAR PortsChanged;
	UCHAR PortsConnected;
	UCHAR ErrorCount;
	UCHAR MaxPacketSize;
	URB Urb;
	union {
		UCHAR ChangeBitmap[USBHUB_MAXIMUM_CHANGE_BYTES];
		USBHUB_STATUS Current;
	} Status;
	PVOID InterruptEndpointHandle;
} USBHUB_DEVICE_NODE;

typedef struct _USBHUB_ENUM_BLOCK {
	UCHAR DescriptorBuffer[USBHUB_DESCRIPTOR_BUFFER_SIZE];
	URB Urb;
	PVOID ResetContext;
	KTIMER WatchdogTimer;
	KDPC WatchdogDpc;
	ULONG WatchdogReason;
} USBHUB_ENUM_BLOCK;

typedef struct _USBHUB_INFO {
	USHORT MaximumNodeCount;
	USHORT NodeCount;
	USBHUB_DEVICE_NODE Nodes[USBHUB_MAXIMUM_HUBS];
	ULONG unused_0x184;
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
	GLOBAL_HubInfo.NodeCount = 0;
	GLOBAL_HubInfo.MaximumNodeCount = USBHUB_MAXIMUM_HUBS;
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
	KeSetTimer(&GLOBAL_HubEnum.WatchdogTimer, dueTime, &GLOBAL_HubEnum.WatchdogDpc);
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

	if (GLOBAL_HubInfo.NodeCount < GLOBAL_HubInfo.MaximumNodeCount) {
		while (GLOBAL_HubInfo.Nodes[index].Flags & USBHUB_NODE_IN_USE) {
			index++;
		}
		GLOBAL_HubInfo.NodeCount++;
		node = &GLOBAL_HubInfo.Nodes[index];
		HubDevice->SetExtension(node);
		node->Flags &= ~(USBHUB_NODE_REMOVING | USBHUB_NODE_NOT_RESPONDING);
		node->Flags |= USBHUB_NODE_IN_USE;
		node->PortsConnected = 0;
		node->ErrorCount = 0;

		node->Urb.OpenEndpoint.Hdr.Length = sizeof(URB_OPEN_ENDPOINT);
		node->Urb.OpenEndpoint.Hdr.Function = URB_FUNCTION_OPEN_DEFAULT_ENDPOINT;
		node->Urb.OpenEndpoint.Hdr.CompleteProc = NULL;
		HubDevice->SubmitRequest(&node->Urb);

		USB_BUILD_CONTROL_TRANSFER(&node->Urb.ControlTransfer, NULL, GLOBAL_HubEnum.DescriptorBuffer,
			USBHUB_DESCRIPTOR_BUFFER_SIZE, USB_TRANSFER_DIRECTION_IN,
			(PURB_COMPLETE_PROC)USBHUB_EnumHubStage1, HubDevice, TRUE,
			USB_DEVICE_TO_HOST,
			USB_REQUEST_GET_DESCRIPTOR, USB_CONFIGURATION_DESCRIPTOR_TYPE << 8, 0, USBHUB_DESCRIPTOR_BUFFER_SIZE);
		KeInitializeDpc(&GLOBAL_HubEnum.WatchdogDpc, USBHUB_WatchdogTimerProc, HubDevice);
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

	endpoint = (USB_ENDPOINT_DESCRIPTOR *)GLOBAL_HubEnum.DescriptorBuffer;
	offset = 0;
	do {
		offset += endpoint->bLength;
		endpoint = (USB_ENDPOINT_DESCRIPTOR *)&GLOBAL_HubEnum.DescriptorBuffer[offset];
	} while (endpoint->bDescriptorType != USB_ENDPOINT_DESCRIPTOR_TYPE);

	if (endpoint->wMaxPacketSize <= USBHUB_MAXIMUM_CHANGE_BYTES) {
		node->MaxPacketSize = (UCHAR)endpoint->wMaxPacketSize;
	} else {
		node->MaxPacketSize = USBHUB_MAXIMUM_CHANGE_BYTES;
	}
	node->EndpointAddress = endpoint->bEndpointAddress;

	USB_BUILD_OPEN_ENDPOINT(&Urb->OpenEndpoint, endpoint->bEndpointAddress,
		endpoint->bmAttributes & USB_ENDPOINT_TYPE_MASK, node->MaxPacketSize, USBHUB_INTERRUPT_INTERVAL);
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

	USB_BUILD_CONTROL_TRANSFER(&Urb->ControlTransfer, NULL, GLOBAL_HubEnum.DescriptorBuffer,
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

	node->PortCount = GLOBAL_HubEnum.DescriptorBuffer[USBHUB_DESCRIPTOR_PORT_COUNT];
	if (node->PortCount > USBHUB_MAXIMUM_PORTS) {
		node->PortCount = USBHUB_MAXIMUM_PORTS;
	}
	HubDevice->AddComplete(USBD_STATUS_SUCCESS);

	node->CurrentPort = 1;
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

	if (node->CurrentPort == node->PortCount) {
		node->CurrentPort = 0;
		USB_BUILD_BULK_OR_INTERRUPT_TRANSFER(&node->Urb.BulkOrInterruptTransfer, node->InterruptEndpointHandle,
			node->Status.ChangeBitmap, node->MaxPacketSize, USB_TRANSFER_DIRECTION_IN,
			(PURB_COMPLETE_PROC)USBHUB_ChangeNotifyComplete, HubDevice, TRUE);
	} else {
		Urb->ControlTransfer.SetupPacket.wIndex = ++node->CurrentPort;
	}
	HubDevice->SubmitRequest(&node->Urb);
}

// Address: 0x001C1BF1
// Status: matching
void __stdcall USBHUB_ChangeNotifyComplete(URB *Urb, IUsbDevice *HubDevice)
{
	USBHUB_DEVICE_NODE *node = (USBHUB_DEVICE_NODE *)HubDevice->GetExtension();

	if (node->Flags & USBHUB_NODE_REMOVING) {
		USBHUB_RemoveHubStage1(HubDevice);
		return;
	}

	if (USBD_SUCCESS(Urb->Header.Status)) {
		node->ErrorCount = 0;
		/* bit 0 is the hub's own and bit n that of port n */
		node->PortsChanged = node->Status.ChangeBitmap[0] & ((1 << (node->PortCount + 1)) - 1);
		USBHUB_PortStatusChange1(HubDevice);
	} else if (++node->ErrorCount > USBHUB_ERROR_LIMIT) {
		node->Flags |= USBHUB_NODE_NOT_RESPONDING;
		HubDevice->DeviceNotResponding();
	} else {
		USB_BUILD_CONTROL_TRANSFER(&Urb->ControlTransfer, NULL, NULL, 0, USB_TRANSFER_DIRECTION_SETUP,
			(PURB_COMPLETE_PROC)USBHUB_ClearInterruptStallComplete, HubDevice, FALSE,
			USB_HOST_TO_DEVICE | USB_COMMAND_TO_ENDPOINT,
			USB_REQUEST_CLEAR_FEATURE, USB_FEATURE_ENDPOINT_STALL, node->EndpointAddress, 0);
		HubDevice->SubmitRequest(Urb);
	}
}

// Address: 0x001C1A5A
// Status: matching
void __stdcall USBHUB_ClearInterruptStallComplete(URB *Urb, IUsbDevice *HubDevice)
{
	USBHUB_DEVICE_NODE *node = (USBHUB_DEVICE_NODE *)HubDevice->GetExtension();

	if (node->Flags & USBHUB_NODE_REMOVING) {
		USBHUB_RemoveHubStage1(HubDevice);
		return;
	}

	if (USBD_ERROR(Urb->Header.Status)) {
		node->Flags |= USBHUB_NODE_NOT_RESPONDING;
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
		node->Status.ChangeBitmap, node->MaxPacketSize, USB_TRANSFER_DIRECTION_IN,
		(PURB_COMPLETE_PROC)USBHUB_ChangeNotifyComplete, HubDevice, TRUE);
	HubDevice->SubmitRequest(Urb);
}

// Address: 0x001C1DC3
// Status: matching
void __stdcall USBHUB_PortStatusChange1(IUsbDevice *HubDevice)
{
	USBHUB_DEVICE_NODE *node = (USBHUB_DEVICE_NODE *)HubDevice->GetExtension();
	UCHAR mask = 1;

	for (node->CurrentPort = 0; node->CurrentPort <= node->PortCount; node->CurrentPort++, mask <<= 1) {
		if (node->PortsChanged & mask) {
			node->PortsChanged &= ~mask;
			break;
		}
	}

	if (node->CurrentPort > node->PortCount) {
		USB_BUILD_BULK_OR_INTERRUPT_TRANSFER(&node->Urb.BulkOrInterruptTransfer, node->InterruptEndpointHandle,
			node->Status.ChangeBitmap, node->MaxPacketSize, USB_TRANSFER_DIRECTION_IN,
			(PURB_COMPLETE_PROC)USBHUB_ChangeNotifyComplete, HubDevice, TRUE);
	} else if (node->CurrentPort == 0) {
		USB_BUILD_CONTROL_TRANSFER(&node->Urb.ControlTransfer, NULL, &node->Status.Current,
			sizeof(USBHUB_STATUS), USB_TRANSFER_DIRECTION_IN,
			(PURB_COMPLETE_PROC)USBHUB_HubStatusChange, HubDevice, FALSE,
			USB_DEVICE_TO_HOST | USB_CLASS_COMMAND | USB_COMMAND_TO_DEVICE,
			USB_REQUEST_GET_STATUS, 0, 0, sizeof(USBHUB_STATUS));
	} else {
		USB_BUILD_CONTROL_TRANSFER(&node->Urb.ControlTransfer, NULL, &node->Status.Current,
			sizeof(USBHUB_STATUS), USB_TRANSFER_DIRECTION_IN,
			(PURB_COMPLETE_PROC)USBHUB_PortStatusChange2, HubDevice, FALSE,
			USB_DEVICE_TO_HOST | USB_CLASS_COMMAND | USB_COMMAND_TO_OTHER,
			USB_REQUEST_GET_STATUS, 0, node->CurrentPort, sizeof(USBHUB_STATUS));
	}
	HubDevice->SubmitRequest(&node->Urb);
}

// Address: 0x001C1AEB
// Status: matching
void __stdcall USBHUB_PortStatusChange2(URB *Urb, IUsbDevice *HubDevice)
{
	USBHUB_DEVICE_NODE *node = (USBHUB_DEVICE_NODE *)HubDevice->GetExtension();

	if (node->Flags & USBHUB_NODE_REMOVING) {
		USBHUB_RemoveHubStage1(HubDevice);
		return;
	}

	if (USBD_SUCCESS(Urb->Header.Status)) {
		node->ErrorCount = 0;
		USBHUB_PortProcessChange(HubDevice);
	} else if (++node->ErrorCount > USBHUB_ERROR_LIMIT) {
		node->Flags |= USBHUB_NODE_NOT_RESPONDING;
		HubDevice->DeviceNotResponding();
	} else {
		Urb->ControlTransfer.TransferBufferLength = sizeof(USBHUB_STATUS);
		HubDevice->SubmitRequest(Urb);
	}
}

// Address: 0x001C1C98
// Status: matching
void __stdcall USBHUB_HubStatusChange(URB *Urb, IUsbDevice *HubDevice)
{
	USBHUB_DEVICE_NODE *node = (USBHUB_DEVICE_NODE *)HubDevice->GetExtension();

	if (node->Flags & USBHUB_NODE_REMOVING) {
		USBHUB_RemoveHubStage1(HubDevice);
		return;
	}

	if (USBD_ERROR(Urb->Header.Status)) {
		if (++node->ErrorCount > USBHUB_ERROR_LIMIT) {
			node->Flags |= USBHUB_NODE_NOT_RESPONDING;
			HubDevice->DeviceNotResponding();
		} else {
			Urb->ControlTransfer.TransferBufferLength = sizeof(USBHUB_STATUS);
			HubDevice->SubmitRequest(Urb);
		}
	} else {
		USHORT change = node->Status.Current.Change;
		USHORT feature;

		node->ErrorCount = 0;
		if (change & HUB_CHANGE_LOCAL_POWER) {
			feature = C_HUB_LOCAL_POWER;
			node->Status.Current.Change = change & ~HUB_CHANGE_LOCAL_POWER;
		} else if (change & HUB_CHANGE_OVER_CURRENT) {
			feature = C_HUB_OVER_CURRENT;
			node->Status.Current.Change = change & ~HUB_CHANGE_OVER_CURRENT;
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

	if (node->Flags & USBHUB_NODE_REMOVING) {
		USBHUB_RemoveHubStage1(HubDevice);
		return;
	}

	if (USBD_ERROR(Urb->Header.Status)) {
		if (++node->ErrorCount > USBHUB_ERROR_LIMIT) {
			node->Flags |= USBHUB_NODE_NOT_RESPONDING;
			HubDevice->DeviceNotResponding();
		} else {
			Urb->ControlTransfer.TransferBufferLength = sizeof(USBHUB_STATUS);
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
	USHORT change = node->Status.Current.Change;
	USHORT feature;

	if (change & PORT_CHANGE_RESET) {
		if (GLOBAL_HubEnum.WatchdogReason == USBHUB_WATCHDOG_RESET && GLOBAL_HubEnum.ResetContext != NULL) {
			USBD_STATUS status = USBD_STATUS_SUCCESS;
			USHORT portStatus;
			PVOID context;

			USBHUB_ClearEnumWatchdog();
			portStatus = node->Status.Current.Status;
			if (!(portStatus & PORT_STATUS_ENABLE) || (portStatus & PORT_STATUS_RESET)) {
				status = USBD_STATUS_REQUEST_FAILED;
			} else if (portStatus & PORT_STATUS_LOW_SPEED) {
				status = USBD_STATUS_LOWSPEED;
			}
			context = GLOBAL_HubEnum.ResetContext;
			GLOBAL_HubEnum.ResetContext = NULL;
			HubDevice->ResetComplete(status, context);
		}
		node->Status.Current.Change &= ~PORT_CHANGE_RESET;
		feature = C_PORT_RESET;
	} else if (change & PORT_CHANGE_CONNECTION) {
		UCHAR port = node->CurrentPort;
		UCHAR mask = 1 << (port - 1);

		if (node->Status.Current.Status & PORT_STATUS_CONNECTION) {
			if (node->PortsConnected & mask) {
				HubDevice->DeviceDisconnected(port);
			}
			USBHUB_RelatchPortSpeed(HubDevice);
			return;
		}
		if (node->PortsConnected & mask) {
			node->PortsConnected &= ~mask;
			HubDevice->DeviceDisconnected(port);
		}
		node->Status.Current.Change &= ~PORT_CHANGE_CONNECTION;
		feature = C_PORT_CONNECTION;
	} else if (change & PORT_CHANGE_ENABLE) {
		node->Status.Current.Change = change & ~PORT_CHANGE_ENABLE;
		feature = C_PORT_ENABLE;
	} else if (change & PORT_CHANGE_SUSPEND) {
		node->Status.Current.Change = change & ~PORT_CHANGE_SUSPEND;
		feature = C_PORT_SUSPEND;
	} else if (change & PORT_CHANGE_OVER_CURRENT) {
		node->Status.Current.Change = change & ~PORT_CHANGE_OVER_CURRENT;
		feature = C_PORT_OVER_CURRENT;
	} else {
		node->Status.Current.Change = 0;
		USBHUB_ClearPortFeatureComplete(&node->Urb, HubDevice);
		return;
	}

	USB_BUILD_CONTROL_TRANSFER(&node->Urb.ControlTransfer, NULL, NULL, 0, USB_TRANSFER_DIRECTION_SETUP,
		(PURB_COMPLETE_PROC)USBHUB_ClearPortFeatureComplete, HubDevice, FALSE,
		USB_HOST_TO_DEVICE | USB_CLASS_COMMAND | USB_COMMAND_TO_OTHER,
		USB_REQUEST_CLEAR_FEATURE, feature, node->CurrentPort, 0);
	HubDevice->SubmitRequest(&node->Urb);
}

// Address: 0x001C1E8C
// Status: matching
void __stdcall USBHUB_ClearPortFeatureComplete(URB *Urb, IUsbDevice *HubDevice)
{
	USBHUB_DEVICE_NODE *node = (USBHUB_DEVICE_NODE *)HubDevice->GetExtension();

	if (node->Flags & USBHUB_NODE_REMOVING) {
		USBHUB_RemoveHubStage1(HubDevice);
	} else if (node->Status.Current.Change != 0) {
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

	node->Flags |= USBHUB_NODE_REMOVING;
	port = 1;
	mask = 1;
	do {
		if (node->PortsConnected & mask) {
			HubDevice->DeviceDisconnected(port);
			node->PortsConnected &= ~mask;
		}
		mask <<= 1;
		port++;
	} while (port <= node->PortCount);

	/* otherwise the request that is out comes back and goes on from there */
	if (node->Flags & USBHUB_NODE_NOT_RESPONDING) {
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
	node->Flags &= ~USBHUB_NODE_IN_USE;
	GLOBAL_HubInfo.NodeCount--;
	if (node->Flags & USBHUB_NODE_REMOVING) {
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
		USB_BUILD_CONTROL_TRANSFER(&GLOBAL_HubEnum.Urb.ControlTransfer, NULL, NULL, 0, USB_TRANSFER_DIRECTION_SETUP,
			completeProc, HubDevice, FALSE,
			USB_HOST_TO_DEVICE | USB_CLASS_COMMAND | USB_COMMAND_TO_OTHER,
			request, feature, PortNumber, 0);
		USBHUB_SetEnumWatchdog(reason);
		HubDevice->SubmitRequest(&GLOBAL_HubEnum.Urb);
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
	USHORT port = node->CurrentPort;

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

	node->Status.Current.Change &= ~PORT_CHANGE_CONNECTION;
	mask = 1 << (node->CurrentPort - 1);
	port = node->CurrentPort;
	HubDevice->DeviceConnected(port, USBHUB_CONNECT_RETRIES);
	node->PortsConnected |= mask;

	USB_BUILD_CONTROL_TRANSFER(&node->Urb.ControlTransfer, NULL, NULL, 0, USB_TRANSFER_DIRECTION_SETUP,
		(PURB_COMPLETE_PROC)USBHUB_ClearPortFeatureComplete, HubDevice, FALSE,
		USB_HOST_TO_DEVICE | USB_CLASS_COMMAND | USB_COMMAND_TO_OTHER,
		USB_REQUEST_CLEAR_FEATURE, C_PORT_CONNECTION, node->CurrentPort, 0);
	HubDevice->SubmitRequest(&node->Urb);
}
