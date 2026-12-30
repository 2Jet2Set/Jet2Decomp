// CompileFlags: /O1giy /Gz /Gy
/* The XInput functions that games call, over the XID class driver: opening and
   closing a device, its capabilities, and its input and output reports. */
#include "segments.h"
#include "xid.h"

#define USB_VENDOR_COMMAND 0x40

/* The report type, in the high byte of GET_REPORT's wValue */
#define XID_REPORT_TYPE_INPUT 0x0100
#define XID_REPORT_TYPE_OUTPUT 0x0200

/* In XID_TYPE_INFORMATION.ulFlags: the capabilities of such a device are not to be read */
#define XID_TYPE_NO_CAPABILITIES 0x1

/* What a bottom slot adds to the number of its port */
#define XID_BOTTOM_SLOT_PORTS 16

// Address: 0x001C3BA1
// Status: matching
extern "C" void *__stdcall XInputOpen(XPP_DEVICE_TYPE *XppDeviceType, ULONG dwPort, ULONG dwSlot, XINPUT_POLLING_PARAMETERS *pPollingParameters)
{
	PXID_OPEN_DEVICE openDevice = NULL;
	UCHAR xidType;
	ULONG port;
	DWORD error;

	if (XppDeviceType == XDEVICE_TYPE_GAMEPAD)
		xidType = XID_DEVTYPE_GAMEPAD;
	else if (XppDeviceType == &g_DeviceType_Keyboard)
		xidType = XID_DEVTYPE_KEYBOARD;
	else if (XppDeviceType == &g_DeviceType_IRDongle)
		xidType = XID_DEVTYPE_IRREMOTE;
	else
	{
		SetLastError(ERROR_INVALID_PARAMETER);
		return NULL;
	}

	if (!pPollingParameters)
		pPollingParameters = XID_TypeTable[xidType].DefaultPollingParameters;

	port = dwPort;
	if (dwSlot == XDEVICE_BOTTOM_SLOT)
		port += XID_BOTTOM_SLOT_PORTS;

	error = XID_fOpenDevice(xidType, port, &openDevice, pPollingParameters);
	if (!openDevice)
		SetLastError(error);
	return openDevice;
}

// Address: 0x001C3C16
// Status: matching
extern "C" void __stdcall XInputClose(void *hDevice)
{
	XID_fCloseDevice((PXID_OPEN_DEVICE)hDevice);
}

// Address: 0x001C3C22
// Status: matching
extern "C" ULONG __stdcall XInputGetCapabilities(void *hDevice, XINPUT_CAPABILITIES *pCapabilities)
{
	PXID_OPEN_DEVICE openDevice = (PXID_OPEN_DEVICE)hDevice;
	PXID_DEVICE_NODE node;
	DWORD status = ERROR_SUCCESS;
	KIRQL oldIrql;
	KEVENT event;
	URB urb;
	ULONG reportSize;

	oldIrql = KeRaiseIrqlToDpcLevel();
	node = openDevice->XidNode;
	if (node == NULL || node->PendingRemove)
	{
		status = ERROR_DEVICE_NOT_CONNECTED;
	}
	else
	{
		memset(pCapabilities, 0, sizeof(XINPUT_CAPABILITIES));
		pCapabilities->SubType = node->SubType;

		if (XID_TypeTable[node->TypeIndex].ulFlags & XID_TYPE_NO_CAPABILITIES)
		{
			status = ERROR_ACCESS_DENIED;
		}
		else
		{
			// Each report is read with its two-byte header just ahead of its
			// place in the structure: the output report first, as the input
			// report's header and data do not reach it.
			reportSize = XID_TypeTable[node->TypeIndex].pOutputReportInfoList->bCurrentSize;
			KeInitializeEvent(&event, NotificationEvent, FALSE);
			USB_BUILD_CONTROL_TRANSFER(
				&urb.ControlTransfer,
				NULL,
				(PUCHAR)&pCapabilities->Out - XID_REPORT_HEADER,
				reportSize + XID_REPORT_HEADER,
				USB_TRANSFER_DIRECTION_IN,
				(PURB_COMPLETE_PROC)XID_SyncComplete,
				&event,
				TRUE,
				USB_DEVICE_TO_HOST | USB_VENDOR_COMMAND | USB_COMMAND_TO_INTERFACE,
				XID_COMMAND_GET_REPORT,
				XID_REPORT_TYPE_OUTPUT,
				node->InterfaceNumber,
				(USHORT)(reportSize + XID_REPORT_HEADER));
			node->Device->SubmitRequest(&urb);
			KeLowerIrql(oldIrql);
			KeWaitForSingleObject(&event, Executive, KernelMode, FALSE, NULL);
			oldIrql = KeRaiseIrqlToDpcLevel();

			if (openDevice->XidNode == NULL || node->PendingRemove)
			{
				status = ERROR_DEVICE_NOT_CONNECTED;
			}
			else if (USBD_ERROR(urb.Header.Status))
			{
				status = IUsbDevice::Win32FromUsbdStatus(urb.Header.Status);
			}
			else
			{
				reportSize = XID_TypeTable[node->TypeIndex].pInputReportInfoList->bCurrentSize;
				USB_BUILD_CONTROL_TRANSFER(
					&urb.ControlTransfer,
					NULL,
					(PUCHAR)&pCapabilities->In - XID_REPORT_HEADER,
					reportSize + XID_REPORT_HEADER,
					USB_TRANSFER_DIRECTION_IN,
					(PURB_COMPLETE_PROC)XID_SyncComplete,
					&event,
					TRUE,
					USB_DEVICE_TO_HOST | USB_VENDOR_COMMAND | USB_COMMAND_TO_INTERFACE,
					XID_COMMAND_GET_REPORT,
					XID_REPORT_TYPE_INPUT,
					node->InterfaceNumber,
					(USHORT)(reportSize + XID_REPORT_HEADER));
				KeInitializeEvent(&event, NotificationEvent, FALSE);
				node->Device->SubmitRequest(&urb);
				KeLowerIrql(oldIrql);
				KeWaitForSingleObject(&event, Executive, KernelMode, FALSE, NULL);
				oldIrql = KeRaiseIrqlToDpcLevel();

				if (openDevice->XidNode == NULL || node->PendingRemove)
					status = ERROR_DEVICE_NOT_CONNECTED;
				else if (USBD_ERROR(urb.Header.Status))
					status = IUsbDevice::Win32FromUsbdStatus(urb.Header.Status);
			}
		}
	}

	// The reports' headers were written over it
	pCapabilities->Reserved = 0;
	KeLowerIrql(oldIrql);
	return status;
}

// Address: 0x001C3E14
// Status: matching
extern "C" ULONG __stdcall XInputGetState(void *hDevice, XINPUT_STATE *pState)
{
	PXID_OPEN_DEVICE openDevice = (PXID_OPEN_DEVICE)hDevice;
	DWORD status = ERROR_SUCCESS;
	KIRQL oldIrql = KeRaiseIrqlToDpcLevel();

	if (openDevice->TypeIndex == XID_DEVTYPE_KEYBOARD)
	{
		KeLowerIrql(oldIrql);
		return ERROR_INVALID_PARAMETER;
	}

	if (openDevice->XidNode == NULL || openDevice->XidNode->PendingRemove)
		status = ERROR_DEVICE_NOT_CONNECTED;

	// The last report is handed out even after the device is gone
	pState->dwPacketNumber = openDevice->PacketNumber;
	memcpy(&pState->Gamepad, openDevice->Report, XID_TypeTable[openDevice->TypeIndex].pInputReportInfoList->bCurrentSize);

	KeLowerIrql(oldIrql);
	return status;
}

// Address: 0x001C3E85
// Status: matching
extern "C" ULONG __stdcall XInputSetState(void *hDevice, XINPUT_FEEDBACK *pFeedback)
{
	PXID_OPEN_DEVICE openDevice = (PXID_OPEN_DEVICE)hDevice;
	PXINPUT_FEEDBACK_INTERNAL feedback = (PXINPUT_FEEDBACK_INTERNAL)pFeedback;

	if (openDevice->TypeIndex == XID_DEVTYPE_KEYBOARD)
		return ERROR_INVALID_PARAMETER;

	feedback->Internal.bReportId = 0;
	feedback->Internal.bSize = XID_TypeTable[openDevice->TypeIndex].pOutputReportInfoList->bCurrentSize + XID_REPORT_HEADER;
	return XID_fSendDeviceReport(openDevice, feedback);
}

// Address: 0x001C3EBD
// Status: matching
extern "C" ULONG __stdcall XInputPoll(void *hDevice)
{
	PXID_OPEN_DEVICE openDevice = (PXID_OPEN_DEVICE)hDevice;
	PXID_DEVICE_NODE node;
	DWORD status = ERROR_SUCCESS;
	KIRQL oldIrql = KeRaiseIrqlToDpcLevel();

	node = openDevice->XidNode;
	if (node == NULL || node->PendingRemove)
	{
		status = ERROR_DEVICE_NOT_CONNECTED;
	}
	else if (!openDevice->AutoPoll && !openDevice->OutstandingPoll)
	{
		openDevice->OutstandingPoll = TRUE;
		openDevice->Urb.CommonTransfer.TransferBufferLength = node->bMaxInputReportSize;
		node->Device->SubmitRequest(&openDevice->Urb);
	}

	KeLowerIrql(oldIrql);
	return status;
}
