// CompileFlags: /O1giy /Gz /Gy
/* xapilib xidinp.c: the XInput API (open, close, capabilities, state, feedback and
   polling of Xbox input devices) on top of the XID class driver. Hand decompiled from
   the 4134 XBE; names, layouts and signatures from the XDK 4361 debug library. */
#include "segments.h"
#include "xid.h"

// Address: 0x001C3BA1
// Status: matching
extern "C" void *__stdcall XInputOpen(XPP_DEVICE_TYPE *XppDeviceType, ULONG dwPort, ULONG dwSlot, XINPUT_POLLING_PARAMETERS *pPollingParameters)
{
    XID_OPEN_DEVICE *openDevice = NULL;
    UCHAR typeIndex;
    LONG errorCode;
    ULONG port;

    if (XppDeviceType == &XDEVICE_TYPE_GAMEPAD_TABLE) {
        typeIndex = 0;
    } else if (XppDeviceType == &g_DeviceType_Keyboard) {
        typeIndex = 1;
    } else if (XppDeviceType == &g_DeviceType_IRDongle) {
        typeIndex = 2;
    } else {
        SetLastError(ERROR_INVALID_PARAMETER);
        return NULL;
    }
    if (pPollingParameters == NULL) {
        pPollingParameters = XID_TypeTable[typeIndex].DefaultPollingParameters;
    }
    port = dwPort;
    if (dwSlot == 1) {
        port += 0x10;
    }
    errorCode = XID_fOpenDevice(typeIndex, port, &openDevice, pPollingParameters);
    if (openDevice == NULL) {
        SetLastError(errorCode);
    }
    return openDevice;
}

// Address: 0x001C3C16
// Status: matching
extern "C" void __stdcall XInputClose(void *hDevice)
{
    XID_OPEN_DEVICE *openDevice = (XID_OPEN_DEVICE *)hDevice;
    XID_fCloseDevice(openDevice);
    return;
}

// Address: 0x001C3C22
// Status: matching
extern "C" ULONG __stdcall XInputGetCapabilities(void *hDevice, XINPUT_CAPABILITIES *pCapabilities)
{
    XID_OPEN_DEVICE *openDevice = (XID_OPEN_DEVICE *)hDevice;
    XID_DEVICE_NODE *xidNode;
    ULONG errorCode = 0;
    KEVENT event;
    URB_CONTROL_TRANSFER urb;
    ULONG reportSize;
    KIRQL oldIrql;

    oldIrql = KeRaiseIrqlToDpcLevel();
    xidNode = openDevice->XidNode;
    if (xidNode == NULL || xidNode->PendingRemove) {
        errorCode = ERROR_DEVICE_NOT_CONNECTED;
        goto done;
    }
    memset(pCapabilities, 0, sizeof(XINPUT_CAPABILITIES));
    pCapabilities->SubType = xidNode->SubType;
    if (XID_TypeTable[xidNode->TypeIndex].ulFlags & 1) {
        errorCode = 5;
        goto done;
    }
    reportSize = XID_TypeTable[xidNode->TypeIndex].pOutputReportInfoList->bCurrentSize;
    event.Header.WaitListHead.Blink = &event.Header.WaitListHead;
    event.Header.WaitListHead.Flink = &event.Header.WaitListHead;
    event.Header.Type = 0;
    event.Header.Size = 4;
    event.Header.SignalState = 0;
    urb.Hdr.Length = sizeof(URB_CONTROL_TRANSFER);
    urb.Hdr.Function = URB_FUNCTION_CONTROL_TRANSFER;
    urb.Hdr.CompleteProc = (void (__stdcall *)(URB *, PVOID))XID_SyncComplete;
    urb.Hdr.CompleteContext = &event;
    urb.EndpointHandle = NULL;
    urb.TransferBuffer = (PUCHAR)pCapabilities + 0x13;
    urb.TransferBufferLength = reportSize + 2;
    urb.TransferDirection = USB_TRANSFER_DIRECTION_IN;
    urb.ShortTransferOK = 1;
    urb.InterruptDelay = 0;
    urb.SetupPacket.bmRequestType = 0xC1;
    urb.SetupPacket.bRequest = 1;
    urb.SetupPacket.wValue = 0x200;
    urb.SetupPacket.wIndex = xidNode->InterfaceNumber;
    urb.SetupPacket.wLength = (USHORT)(reportSize + 2);
    xidNode->Device->SubmitRequest((URB *)&urb);
    KeLowerIrql(oldIrql);
    KeWaitForSingleObject(&event, Executive, KernelMode, FALSE, NULL);
    oldIrql = KeRaiseIrqlToDpcLevel();
    if (openDevice->XidNode == NULL || xidNode->PendingRemove) {
        errorCode = ERROR_DEVICE_NOT_CONNECTED;
        goto done;
    }
    if (urb.Hdr.Status < 0) {
        errorCode = IUsbDevice::Win32FromUsbdStatus(urb.Hdr.Status);
        goto done;
    }
    reportSize = XID_TypeTable[xidNode->TypeIndex].pInputReportInfoList->bCurrentSize;
    urb.Hdr.Length = sizeof(URB_CONTROL_TRANSFER);
    urb.Hdr.Function = URB_FUNCTION_CONTROL_TRANSFER;
    urb.Hdr.CompleteProc = (void (__stdcall *)(URB *, PVOID))XID_SyncComplete;
    urb.Hdr.CompleteContext = &event;
    urb.EndpointHandle = NULL;
    urb.TransferBuffer = (PUCHAR)pCapabilities + 1;
    urb.TransferBufferLength = reportSize + 2;
    urb.TransferDirection = USB_TRANSFER_DIRECTION_IN;
    urb.ShortTransferOK = 1;
    urb.InterruptDelay = 0;
    urb.SetupPacket.bmRequestType = 0xC1;
    urb.SetupPacket.bRequest = 1;
    urb.SetupPacket.wValue = 0x100;
    urb.SetupPacket.wIndex = xidNode->InterfaceNumber;
    urb.SetupPacket.wLength = (USHORT)(reportSize + 2);
    event.Header.WaitListHead.Blink = &event.Header.WaitListHead;
    event.Header.WaitListHead.Flink = &event.Header.WaitListHead;
    event.Header.Type = 0;
    event.Header.Size = 4;
    event.Header.SignalState = 0;
    xidNode->Device->SubmitRequest((URB *)&urb);
    KeLowerIrql(oldIrql);
    KeWaitForSingleObject(&event, Executive, KernelMode, FALSE, NULL);
    oldIrql = KeRaiseIrqlToDpcLevel();
    if (openDevice->XidNode == NULL || xidNode->PendingRemove) {
        errorCode = ERROR_DEVICE_NOT_CONNECTED;
    } else if (urb.Hdr.Status < 0) {
        errorCode = IUsbDevice::Win32FromUsbdStatus(urb.Hdr.Status);
    }
done:
    pCapabilities->Reserved = 0;
    KeLowerIrql(oldIrql);
    return errorCode;
}

// Address: 0x001C3E14
// Status: matching
extern "C" ULONG __stdcall XInputGetState(void *hDevice, XINPUT_STATE *pState)
{
    XID_OPEN_DEVICE *openDevice = (XID_OPEN_DEVICE *)hDevice;
    ULONG errorCode = 0;
    ULONG result;
    KIRQL oldIrql;

    oldIrql = KeRaiseIrqlToDpcLevel();
    if (openDevice->TypeIndex == 1) {
        result = ERROR_INVALID_PARAMETER;
    } else {
        if (openDevice->XidNode == NULL || openDevice->XidNode->PendingRemove) {
            errorCode = ERROR_DEVICE_NOT_CONNECTED;
        }
        pState->dwPacketNumber = openDevice->PacketNumber;
        memcpy(&pState->Gamepad, openDevice->Report, XID_TypeTable[openDevice->TypeIndex].pInputReportInfoList->bCurrentSize);
        result = errorCode;
    }
    KeLowerIrql(oldIrql);
    return result;
}

// Address: 0x001C3E85
// Status: matching
extern "C" ULONG __stdcall XInputSetState(void *hDevice, XINPUT_FEEDBACK *pFeedback)
{
    XID_OPEN_DEVICE *openDevice = (XID_OPEN_DEVICE *)hDevice;
    XINPUT_FEEDBACK_INTERNAL *feedback = (XINPUT_FEEDBACK_INTERNAL *)pFeedback;

    if (openDevice->TypeIndex == 1) {
        return ERROR_INVALID_PARAMETER;
    }
    feedback->Internal.bReportId = 0;
    feedback->Internal.bSize = (UCHAR)(XID_TypeTable[openDevice->TypeIndex].pOutputReportInfoList->bCurrentSize + 2);
    return XID_fSendDeviceReport(openDevice, feedback);
}

// Address: 0x001C3EBD
// Status: matching
extern "C" ULONG __stdcall XInputPoll(void *hDevice)
{
    XID_OPEN_DEVICE *openDevice = (XID_OPEN_DEVICE *)hDevice;
    XID_DEVICE_NODE *xidNode;
    ULONG errorCode = 0;
    KIRQL oldIrql;

    oldIrql = KeRaiseIrqlToDpcLevel();
    xidNode = openDevice->XidNode;
    if (xidNode == NULL || xidNode->PendingRemove) {
        errorCode = ERROR_DEVICE_NOT_CONNECTED;
    } else if (!openDevice->AutoPoll && openDevice->OutstandingPoll == 0) {
        openDevice->OutstandingPoll = 1;
        openDevice->Urb.CommonTransfer.TransferBufferLength = xidNode->bMaxInputReportSize;
        xidNode->Device->SubmitRequest(&openDevice->Urb);
    }
    KeLowerIrql(oldIrql);
    return errorCode;
}
