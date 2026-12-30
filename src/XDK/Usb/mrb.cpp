// CompileFlags: /O1giy /Gz /Gy
/* The memory unit's requests over the bulk-only transport: the command block
   wrapper, the data, the command status wrapper, a timer over each, and after an
   error the reset of the device and the retries. */
#include "segments.h"
#include "mu.h"

/* The bulk-only transport of the USB mass storage class */
#define CBW_SIGNATURE                       0x43425355
#define CSW_SIGNATURE                       0x53425355
#define CSW_STATUS_FAILED                   0x01
#define CSW_STATUS_PHASE_ERROR              0x02
#define BULK_ONLY_MASS_STORAGE_RESET        0xFF

/* usb100.h */
#define USB_REQUEST_CLEAR_FEATURE           0x01
#define USB_FEATURE_ENDPOINT_STALL          0x0000
#define USB_COMMAND_TO_ENDPOINT             0x02

#define USBD_ENDPOINT_RESET_DATA_TOGGLE     0x00000004

/* A bulk transfer carries no more than this. */
#define MU_MAXIMUM_TRANSFER                 0x400

/* The step of the reset after an error: what has been sent to the device. The
   data toggle and the halt of the bulk-in endpoint are cleared, then those of the
   bulk-out endpoint, then the class reset goes out and the request is retried. */
#define DF_RESET_CLEAR_BULK_IN              0x00001000
#define DF_RESET_CLEAR_BULK_OUT             0x00002000
#define DF_RESET_CLASS_RESET                0x00004000
#define DF_RESET_STATE_BITS                 0x00007000

void __fastcall MU_fCbwTransfer(MU_DEVICE_EXTENSION *DeviceExtension);
void __stdcall MU_CbwCompletion(URB *Urb, PVOID Context);
void __fastcall MU_fDataTransfer(URB *Urb, MU_DEVICE_EXTENSION *DeviceExtension);
void __stdcall MU_DataCompletion(PURB Urb, PVOID Context);
void __fastcall MU_fCswTransfer(MU_DEVICE_EXTENSION *DeviceExtension);
void __stdcall MU_CswCompletion(URB *Urb, PVOID Context);
void __fastcall MU_fMrbErrorHandler(MU_DEVICE_EXTENSION *DeviceExtension, LONG Status);
void __stdcall MU_ResetDeviceCompletionRoutine(URB *Urb, PVOID Context);

// Address: 0x001C105A
// Status: matching
void __fastcall MU_fStartMrb(MU_DEVICE_EXTENSION *DeviceExtension)
{
	KIRQL oldIrql = KeRaiseIrqlToDpcLevel();

	if (TEST_FLAG(DeviceExtension->DeviceFlags, DF_PENDING_REMOVE | DF_REMOVED)) {
		DeviceExtension->Mrb.CompletionRoutine(DeviceExtension, STATUS_DEVICE_NOT_CONNECTED);
	} else {
		MU_fCbwTransfer(DeviceExtension);
	}
	KeLowerIrql(oldIrql);
}

// Address: 0x001C0DB1
// Status: matching
void __fastcall MU_fCbwTransfer(MU_DEVICE_EXTENSION *DeviceExtension)
{
	PCBW cbw = &DeviceExtension->Mrb.Cbw;
	LARGE_INTEGER dueTime;

	cbw->dCBWSignature = CBW_SIGNATURE;
	cbw->dCBWTag = (ULONG)DeviceExtension->PendingIrp;
	cbw->dCBWDataTransferLength = DeviceExtension->Mrb.TransferLength;
	/* the direction is the top bit, so MRB_FLAGS_DATA_IN moves to it */
	cbw->bCBWFlags = DeviceExtension->Mrb.Flags << 7;
	cbw->bCBWLUN = 0;
	cbw->bCDBLength = sizeof(cbw->Cdb.CDB10);

	SET_FLAG(DeviceExtension->DeviceFlags, DF_MRB_TIMER_RUNNING);
	dueTime.QuadPart = MRB_STANDARD_TIMEOUT * MRB_TIMEOUT_UNIT;
	KeSetTimer(&DeviceExtension->Mrb.Timer, dueTime, &DeviceExtension->Mrb.TimeoutDpcObject);

	SET_FLAG(DeviceExtension->DeviceFlags, DF_PRIMARY_URB_PENDING);
	USB_BUILD_BULK_OR_INTERRUPT_TRANSFER(&DeviceExtension->Urb.BulkOrInterruptTransfer,
		DeviceExtension->BulkOutEndpointHandle, cbw, sizeof(CBW), USB_TRANSFER_DIRECTION_OUT,
		MU_CbwCompletion, DeviceExtension, FALSE);
	DeviceExtension->MuInstance->Device->SubmitRequest(&DeviceExtension->Urb);
}

// Address: 0x001C0D49
// Status: matching
void __stdcall MU_CbwCompletion(URB *Urb, PVOID Context)
{
	MU_DEVICE_EXTENSION *deviceExtension = (MU_DEVICE_EXTENSION *)Context;

	if (USBD_SUCCESS(Urb->Header.Status) && !TEST_FLAG(deviceExtension->DeviceFlags, DF_PENDING_REMOVE | DF_REMOVED)) {
		if (deviceExtension->Mrb.DataBuffer != NULL) {
			deviceExtension->Mrb.BytesSubmitted = 0;
			MU_fDataTransfer(&deviceExtension->Urb, deviceExtension);
			/* a second transfer is queued behind the first */
			if (deviceExtension->Mrb.BytesSubmitted < deviceExtension->Mrb.TransferLength) {
				SET_FLAG(deviceExtension->DeviceFlags, DF_SECONDARY_URB_PENDING);
				MU_fDataTransfer((URB *)&deviceExtension->BulkUrbSecondary, deviceExtension);
			}
		} else {
			MU_fCswTransfer(deviceExtension);
		}
	} else {
		CLEAR_FLAG(deviceExtension->DeviceFlags, DF_PRIMARY_URB_PENDING);
		MU_fMrbErrorHandler(deviceExtension, IUsbDevice::NtStatusFromUsbdStatus(Urb->Header.Status));
	}
}

// Address: 0x001C0C83
// Status: matching
void __fastcall MU_fDataTransfer(URB *Urb, MU_DEVICE_EXTENSION *DeviceExtension)
{
	PVOID endpointHandle;
	UCHAR direction;
	UCHAR *buffer;
	ULONG offset;
	ULONG length;
	LARGE_INTEGER dueTime;

	if ((DeviceExtension->Mrb.Flags & (MRB_FLAGS_DATA_IN | MRB_FLAGS_DATA_OUT)) == MRB_FLAGS_DATA_IN) {
		endpointHandle = DeviceExtension->BulkInEndpointHandle;
		direction = USB_TRANSFER_DIRECTION_IN;
	} else {
		endpointHandle = DeviceExtension->BulkOutEndpointHandle;
		direction = USB_TRANSFER_DIRECTION_OUT;
	}

	offset = DeviceExtension->Mrb.BytesSubmitted;
	/* A split write takes what lies before and behind the caller's bytes from the
	   driver's buffer, which holds the two one after the other. */
	if (TEST_FLAG(DeviceExtension->Mrb.Flags, MRB_FLAGS_SPLIT_WRITE)) {
		if (offset < DeviceExtension->Mrb.UserStartOffset) {
			buffer = MU_DriverExtension.WriteBuffer + offset;
		} else if (offset < DeviceExtension->Mrb.UserEndOffset) {
			buffer = DeviceExtension->Mrb.DataBuffer - DeviceExtension->Mrb.UserStartOffset + offset;
		} else {
			buffer = MU_DriverExtension.WriteBuffer + (DeviceExtension->Mrb.UserStartOffset - DeviceExtension->Mrb.UserEndOffset) + offset;
		}
	} else {
		buffer = DeviceExtension->Mrb.DataBuffer + offset;
	}

	length = DeviceExtension->Mrb.TransferLength - offset;
	if (length > MU_MAXIMUM_TRANSFER) {
		length = MU_MAXIMUM_TRANSFER;
	}
	DeviceExtension->Mrb.BytesSubmitted = offset + length;

	USB_BUILD_BULK_OR_INTERRUPT_TRANSFER(&Urb->BulkOrInterruptTransfer, endpointHandle, buffer,
		length, direction, MU_DataCompletion, DeviceExtension, FALSE);
	dueTime.QuadPart = MRB_DATA_TIMEOUT * MRB_TIMEOUT_UNIT;
	KeSetTimer(&DeviceExtension->Mrb.Timer, dueTime, &DeviceExtension->Mrb.TimeoutDpcObject);
	DeviceExtension->MuInstance->Device->SubmitRequest(Urb);
}

// Address: 0x001C0B86
// Status: matching
void __stdcall MU_DataCompletion(PURB Urb, PVOID Context)
{
	MU_DEVICE_EXTENSION *deviceExtension = (MU_DEVICE_EXTENSION *)Context;

	/* The other transfer failed and this one was cancelled for it. */
	if (TEST_FLAG(deviceExtension->DeviceFlags, DF_ERROR_PENDING)) {
		LONG usbdStatus;

		CLEAR_FLAG(deviceExtension->DeviceFlags, DF_ERROR_PENDING);
		if (Urb == &deviceExtension->Urb) {
			usbdStatus = deviceExtension->BulkUrbSecondary.Hdr.Status;
		} else {
			usbdStatus = deviceExtension->Urb.Header.Status;
		}
		CLEAR_FLAG(deviceExtension->DeviceFlags, DF_ANY_URB_PENDING);
		MU_fMrbErrorHandler(deviceExtension, IUsbDevice::NtStatusFromUsbdStatus(usbdStatus));
		return;
	}

	if (USBD_SUCCESS(Urb->Header.Status) && !TEST_FLAG(deviceExtension->DeviceFlags, DF_PENDING_REMOVE | DF_REMOVED)) {
		if (deviceExtension->Mrb.BytesSubmitted < deviceExtension->Mrb.TransferLength) {
			MU_fDataTransfer(Urb, deviceExtension);
		} else {
			if (Urb == &deviceExtension->Urb) {
				CLEAR_FLAG(deviceExtension->DeviceFlags, DF_PRIMARY_URB_PENDING);
				if (TEST_FLAG(deviceExtension->DeviceFlags, DF_SECONDARY_URB_PENDING)) {
					return;
				}
			} else {
				CLEAR_FLAG(deviceExtension->DeviceFlags, DF_SECONDARY_URB_PENDING);
				if (TEST_FLAG(deviceExtension->DeviceFlags, DF_PRIMARY_URB_PENDING)) {
					return;
				}
			}
			SET_FLAG(deviceExtension->DeviceFlags, DF_PRIMARY_URB_PENDING);
			MU_fCswTransfer(deviceExtension);
		}
	} else {
		if (Urb == &deviceExtension->Urb) {
			CLEAR_FLAG(deviceExtension->DeviceFlags, DF_PRIMARY_URB_PENDING);
			if (TEST_FLAG(deviceExtension->DeviceFlags, DF_SECONDARY_URB_PENDING)) {
				SET_FLAG(deviceExtension->DeviceFlags, DF_ERROR_PENDING);
				deviceExtension->MuInstance->Device->CancelRequest((URB *)&deviceExtension->BulkUrbSecondary);
				return;
			}
		} else {
			CLEAR_FLAG(deviceExtension->DeviceFlags, DF_SECONDARY_URB_PENDING);
			if (TEST_FLAG(deviceExtension->DeviceFlags, DF_PRIMARY_URB_PENDING)) {
				SET_FLAG(deviceExtension->DeviceFlags, DF_ERROR_PENDING);
				deviceExtension->MuInstance->Device->CancelRequest(&deviceExtension->Urb);
				return;
			}
		}
		MU_fMrbErrorHandler(deviceExtension, IUsbDevice::NtStatusFromUsbdStatus(Urb->Header.Status));
	}
}

// Address: 0x001C0AFD
// Status: matching
void __fastcall MU_fCswTransfer(MU_DEVICE_EXTENSION *DeviceExtension)
{
	LARGE_INTEGER dueTime;

	USB_BUILD_BULK_OR_INTERRUPT_TRANSFER(&DeviceExtension->Urb.BulkOrInterruptTransfer,
		DeviceExtension->BulkInEndpointHandle, &DeviceExtension->Mrb.Csw, sizeof(CSW),
		USB_TRANSFER_DIRECTION_IN, MU_CswCompletion, DeviceExtension, FALSE);
	dueTime.QuadPart = (LONGLONG)DeviceExtension->Mrb.TimeOutValue * MRB_TIMEOUT_UNIT;
	KeSetTimer(&DeviceExtension->Mrb.Timer, dueTime, &DeviceExtension->Mrb.TimeoutDpcObject);
	DeviceExtension->MuInstance->Device->SubmitRequest(&DeviceExtension->Urb);
}

// Address: 0x001C0A79
// Status: matching
void __stdcall MU_CswCompletion(URB *Urb, PVOID Context)
{
	MU_DEVICE_EXTENSION *deviceExtension = (MU_DEVICE_EXTENSION *)Context;
	NTSTATUS status = STATUS_SUCCESS;

	if (TEST_FLAG(deviceExtension->DeviceFlags, DF_MRB_TIMER_RUNNING)) {
		KeCancelTimer(&deviceExtension->Mrb.Timer);
		CLEAR_FLAG(deviceExtension->DeviceFlags, DF_MRB_TIMER_RUNNING);
	}
	CLEAR_FLAG(deviceExtension->DeviceFlags, DF_PRIMARY_URB_PENDING);

	if (USBD_ERROR(Urb->Header.Status)) {
		status = IUsbDevice::NtStatusFromUsbdStatus(Urb->Header.Status);
	}
	if (deviceExtension->Mrb.Csw.dCSWSignature != CSW_SIGNATURE) {
		status = STATUS_UNSUCCESSFUL;
	}
	if (deviceExtension->Mrb.Csw.dCSWTag != deviceExtension->Mrb.Cbw.dCBWTag) {
		status = STATUS_UNSUCCESSFUL;
	}
	if (deviceExtension->Mrb.Csw.bCSWStatus == CSW_STATUS_PHASE_ERROR) {
		status = STATUS_UNSUCCESSFUL;
	}
	if (deviceExtension->Mrb.Csw.bCSWStatus == CSW_STATUS_FAILED) {
		status = STATUS_DATA_ERROR;
	}

	if (NT_ERROR(status)) {
		MU_fMrbErrorHandler(deviceExtension, status);
	} else {
		deviceExtension->Mrb.CompletionRoutine(deviceExtension, STATUS_SUCCESS);
	}
}

// Address: 0x001C0938
// Status: matching
void __stdcall MU_MrbTimeout(KDPC *Dpc, PVOID DeferredContext, PVOID SystemArgument1, PVOID SystemArgument2)
{
	MU_DEVICE_EXTENSION *deviceExtension = (MU_DEVICE_EXTENSION *)DeferredContext;

	CLEAR_FLAG(deviceExtension->DeviceFlags, DF_MRB_TIMER_RUNNING);
	if (TEST_FLAG(deviceExtension->DeviceFlags, DF_PRIMARY_URB_PENDING)) {
		deviceExtension->MuInstance->Device->CancelRequest(&deviceExtension->Urb);
	}
	if (TEST_FLAG(deviceExtension->DeviceFlags, DF_SECONDARY_URB_PENDING)) {
		deviceExtension->MuInstance->Device->CancelRequest((URB *)&deviceExtension->BulkUrbSecondary);
	}
}

/* Starts the reset, keeping the status for when the retries run out. */
// Address: 0x001C0973
// Status: matching
void __fastcall MU_fMrbErrorHandler(MU_DEVICE_EXTENSION *DeviceExtension, LONG Status)
{
	MU_INSTANCE *muInstance = DeviceExtension->MuInstance;
	LARGE_INTEGER dueTime;

	if (TEST_FLAG(DeviceExtension->DeviceFlags, DF_MRB_TIMER_RUNNING)) {
		KeCancelTimer(&DeviceExtension->Mrb.Timer);
		CLEAR_FLAG(DeviceExtension->DeviceFlags, DF_MRB_TIMER_RUNNING);
	}
	if (TEST_FLAG(DeviceExtension->DeviceFlags, DF_PENDING_REMOVE | DF_REMOVED)) {
		DeviceExtension->Mrb.CompletionRoutine(DeviceExtension, STATUS_DEVICE_NOT_CONNECTED);
		return;
	}

	SET_FLAG(DeviceExtension->DeviceFlags, DF_RESET_CLEAR_BULK_IN);
	DeviceExtension->Mrb.FailedStatus = Status;

	DeviceExtension->Urb.GetSetEndpointState.Hdr.Length = sizeof(URB_GET_SET_ENDPOINT_STATE);
	DeviceExtension->Urb.GetSetEndpointState.Hdr.Function = URB_FUNCTION_SET_ENDPOINT_STATE;
	DeviceExtension->Urb.GetSetEndpointState.Hdr.CompleteProc = NULL;
	DeviceExtension->Urb.GetSetEndpointState.EndpointHandle = DeviceExtension->BulkInEndpointHandle;
	DeviceExtension->Urb.GetSetEndpointState.EndpointState = USBD_ENDPOINT_RESET_DATA_TOGGLE;
	muInstance->Device->SubmitRequest(&DeviceExtension->Urb);

	SET_FLAG(DeviceExtension->DeviceFlags, DF_MRB_TIMER_RUNNING | DF_PRIMARY_URB_PENDING);
	dueTime.QuadPart = MRB_RESET_TIMEOUT * MRB_TIMEOUT_UNIT;
	KeSetTimer(&DeviceExtension->Mrb.Timer, dueTime, &DeviceExtension->Mrb.TimeoutDpcObject);

	USB_BUILD_CONTROL_TRANSFER(&DeviceExtension->Urb.ControlTransfer, NULL, NULL, 0, USB_TRANSFER_DIRECTION_SETUP,
		MU_ResetDeviceCompletionRoutine, DeviceExtension, FALSE,
		USB_COMMAND_TO_ENDPOINT, USB_REQUEST_CLEAR_FEATURE, USB_FEATURE_ENDPOINT_STALL,
		muInstance->BulkInEndpointAddress, 0);
	muInstance->Device->SubmitRequest(&DeviceExtension->Urb);
}

// Address: 0x001C0E5A
// Status: matching
void __stdcall MU_ResetDeviceCompletionRoutine(URB *Urb, PVOID Context)
{
	MU_DEVICE_EXTENSION *deviceExtension = (MU_DEVICE_EXTENSION *)Context;
	MU_INSTANCE *muInstance = deviceExtension->MuInstance;
	ULONG resetState = deviceExtension->DeviceFlags & DF_RESET_STATE_BITS;
	LARGE_INTEGER dueTime;

	CLEAR_FLAG(deviceExtension->DeviceFlags, DF_PRIMARY_URB_PENDING);
	if (TEST_FLAG(deviceExtension->DeviceFlags, DF_MRB_TIMER_RUNNING)) {
		KeCancelTimer(&deviceExtension->Mrb.Timer);
		CLEAR_FLAG(deviceExtension->DeviceFlags, DF_MRB_TIMER_RUNNING);
	}
	if (TEST_FLAG(deviceExtension->DeviceFlags, DF_PENDING_REMOVE | DF_REMOVED)) {
		deviceExtension->Mrb.CompletionRoutine(deviceExtension, STATUS_DEVICE_NOT_CONNECTED);
		return;
	}
	if (USBD_ERROR(Urb->Header.Status)) {
		CLEAR_FLAG(deviceExtension->DeviceFlags, DF_RESET_STATE_BITS);
		muInstance->Device->DeviceNotResponding();
		deviceExtension->Mrb.CompletionRoutine(deviceExtension, STATUS_DEVICE_NOT_CONNECTED);
		return;
	}

	switch (resetState) {
	case DF_RESET_CLASS_RESET:
		CLEAR_FLAG(deviceExtension->DeviceFlags, DF_RESET_CLASS_RESET);
		if (deviceExtension->Mrb.Retries--) {
			MU_fCbwTransfer(deviceExtension);
		} else {
			deviceExtension->Mrb.CompletionRoutine(deviceExtension, deviceExtension->Mrb.FailedStatus);
		}
		return;

	case DF_RESET_CLEAR_BULK_OUT:
		CLEAR_FLAG(deviceExtension->DeviceFlags, DF_RESET_CLEAR_BULK_OUT);
		SET_FLAG(deviceExtension->DeviceFlags, DF_RESET_CLASS_RESET);
		USB_BUILD_CONTROL_TRANSFER(&deviceExtension->Urb.ControlTransfer, NULL, NULL, 0, USB_TRANSFER_DIRECTION_OUT,
			MU_ResetDeviceCompletionRoutine, deviceExtension, FALSE,
			USB_CLASS_COMMAND | USB_COMMAND_TO_INTERFACE, BULK_ONLY_MASS_STORAGE_RESET, 0,
			muInstance->InterfaceNumber, 0);
		break;

	case DF_RESET_CLEAR_BULK_IN:
		CLEAR_FLAG(deviceExtension->DeviceFlags, DF_RESET_CLEAR_BULK_IN);
		SET_FLAG(deviceExtension->DeviceFlags, DF_RESET_CLEAR_BULK_OUT);

		deviceExtension->Urb.GetSetEndpointState.Hdr.Length = sizeof(URB_GET_SET_ENDPOINT_STATE);
		deviceExtension->Urb.GetSetEndpointState.Hdr.Function = URB_FUNCTION_SET_ENDPOINT_STATE;
		deviceExtension->Urb.GetSetEndpointState.Hdr.CompleteProc = NULL;
		deviceExtension->Urb.GetSetEndpointState.EndpointHandle = deviceExtension->BulkOutEndpointHandle;
		deviceExtension->Urb.GetSetEndpointState.EndpointState = USBD_ENDPOINT_RESET_DATA_TOGGLE;
		muInstance->Device->SubmitRequest(&deviceExtension->Urb);

		USB_BUILD_CONTROL_TRANSFER(&deviceExtension->Urb.ControlTransfer, NULL, NULL, 0, USB_TRANSFER_DIRECTION_SETUP,
			MU_ResetDeviceCompletionRoutine, deviceExtension, FALSE,
			USB_COMMAND_TO_ENDPOINT, USB_REQUEST_CLEAR_FEATURE, USB_FEATURE_ENDPOINT_STALL,
			muInstance->BulkOutEndpointAddress, 0);
		break;

	default:
		return;
	}
	SET_FLAG(deviceExtension->DeviceFlags, DF_MRB_TIMER_RUNNING | DF_PRIMARY_URB_PENDING);
	dueTime.QuadPart = MRB_RESET_TIMEOUT * MRB_TIMEOUT_UNIT;
	KeSetTimer(&deviceExtension->Mrb.Timer, dueTime, &deviceExtension->Mrb.TimeoutDpcObject);
	/* it is set already */
	SET_FLAG(deviceExtension->DeviceFlags, DF_PRIMARY_URB_PENDING);
	muInstance->Device->SubmitRequest(&deviceExtension->Urb);
}
