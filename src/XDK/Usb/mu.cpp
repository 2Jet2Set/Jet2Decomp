// CompileFlags: /O1giy /Gz /Gy
/* The memory unit as a USB device and as a device object: a unit that is plugged in gets
   the instance of its port and slot, and the file system has a device object made for it,
   which opens its endpoints and closes them again. A unit may be pulled out at any time, so
   the removal waits for the endpoints just as the closing does. */
#include "segments.h"
#include "mu.h"
#include <stdio.h>

/* the type of its device objects */
#define FILE_DEVICE_MEMORY_UNIT         0x3A
/* in the name of a device object, where its number is */
#define MU_NAME_DIGIT                   11

extern DRIVER_OBJECT MU_DriverObject;
extern USB_RESOURCE_REQUIREMENTS MU_gResourceRequirements;

// Address: 0x001BD68E
// Status: matching
// Symbol: ?MU_AcquireDeviceObject@@YGPAU_MU_DEVICE_EXTENSION@@XZ

// Address: 0x001BD6A9
// Status: matching
// Symbol: ?MU_ReleaseDeviceObject@@YGXPAU_MU_DEVICE_EXTENSION@@@Z

#pragma code_seg(".XPPCINIT")
// Class driver initialization: creates the pool of memory unit device objects (at
// most eight, one per port and slot, or as many as the application asked for with
// XInitDevices) and registers the USB resources they need. The digit of the device
// name "\Device\MU_0" is replaced per object.
// Address: 0x001BC98C
// Status: matching
extern "C" void __stdcall MU_Init(IUsbInit *UsbInit)
{
    STRING deviceName;
    DEVICE_OBJECT *deviceObject;
    MU_DEVICE_EXTENSION *deviceExtension;
    ULONG count;
    ULONG index;

    memset(&MU_DriverExtension, 0, sizeof(MU_DriverExtension));
    InitializeListHead(&MU_DriverExtension.PartialRequestQueue);
    MU_DriverExtension.Nodes = (MU_INSTANCE *)ExAllocatePool(sizeof(MU_INSTANCE) * MU_MAXIMUM_UNITS);
    memset(MU_DriverExtension.Nodes, 0, sizeof(MU_INSTANCE) * MU_MAXIMUM_UNITS);
    if (UsbInit->UseDefaultCount()) {
        count = MU_MAXIMUM_UNITS;
    } else {
        count = UsbInit->GetMaxDeviceTypeCount(&XDEVICE_TYPE_MEMORY_UNIT_TABLE);
        if (count > MU_MAXIMUM_UNITS) {
            count = MU_MAXIMUM_UNITS;
        }
    }
    RtlInitAnsiString(&deviceName, "\\Device\\MU_0");
    for (index = 0; index < count; index++) {
        deviceName.Buffer[MU_NAME_DIGIT] = index > 9 ? 'A' + index : '0' + index;
        if (!NT_SUCCESS(IoCreateDevice(&MU_DriverObject, sizeof(MU_DEVICE_EXTENSION), &deviceName,
                                       FILE_DEVICE_MEMORY_UNIT, FALSE, &deviceObject))) {
            break;
        }
        deviceExtension = (MU_DEVICE_EXTENSION *)deviceObject->DeviceExtension;
        memset(deviceExtension, 0, sizeof(MU_DEVICE_EXTENSION));
        deviceExtension->DeviceObject = deviceObject;
        deviceExtension->DeviceObjectNumber = index;
        deviceExtension->DeviceFlags = DF_REMOVED;
        deviceObject->StackSize = 1;
        deviceObject->Flags |= DO_DIRECT_IO;
        deviceObject->Flags &= ~DO_DEVICE_INITIALIZING;
        MU_ReleaseDeviceObject(deviceExtension);
    }
    MU_gResourceRequirements.MaxDevices = (UCHAR)count;
    if (count > 1) {
        MU_gResourceRequirements.MaxBulkTDperTransfer <<= 1;
    }
    UsbInit->RegisterResources(&MU_gResourceRequirements);
}
#pragma code_seg(".XPPCODE")

// Address: 0x001BD6D1
// Status: matching
extern "C" void __stdcall MU_AddDevice(IUsbDevice *Device)
{
    ULONG port = Device->GetPort();
    ULONG slot = 0;
    MU_INSTANCE *muInstance;
    const USB_ENDPOINT_DESCRIPTOR *endpointDescriptor;

    if (port >= USB_BOTTOM_SLOT_PORTS) {
        port -= USB_BOTTOM_SLOT_PORTS;
        slot++;
    }
    muInstance = &MU_DriverExtension.Nodes[port * MU_SLOTS_PER_PORT + slot];
    endpointDescriptor = Device->GetEndpointDescriptor(USB_ENDPOINT_TYPE_BULK, TRUE, 0);
    if (endpointDescriptor) {
        muInstance->BulkInEndpointAddress = endpointDescriptor->bEndpointAddress;
        if (endpointDescriptor->wMaxPacketSize != MU_BULK_PACKET_SIZE) {
            Device->AddComplete(USBD_STATUS_UNSUPPORTED_DEVICE);
            return;
        }
    } else {
        Device->AddComplete(USBD_STATUS_UNSUPPORTED_DEVICE);
        return;
    }
    endpointDescriptor = Device->GetEndpointDescriptor(USB_ENDPOINT_TYPE_BULK, FALSE, 0);
    if (endpointDescriptor) {
        muInstance->BulkOutEndpointAddress = endpointDescriptor->bEndpointAddress;
        if (endpointDescriptor->wMaxPacketSize != MU_BULK_PACKET_SIZE) {
            Device->AddComplete(USBD_STATUS_UNSUPPORTED_DEVICE);
            return;
        }
    } else {
        Device->AddComplete(USBD_STATUS_UNSUPPORTED_DEVICE);
        return;
    }
    Device->SetExtension(muInstance);
    muInstance->Device = Device;
    muInstance->InterfaceNumber = Device->GetInterfaceNumber();
    Device->SetClassSpecificType(0);
    Device->AddComplete(USBD_STATUS_SUCCESS);
}

// Address: 0x001BD853
// Status: matching
extern "C" void __stdcall MU_RemoveDevice(IUsbDevice *Device)
{
    MU_INSTANCE *muInstance = (MU_INSTANCE *)Device->GetExtension();
    MU_DEVICE_EXTENSION *deviceExtension = muInstance->DeviceExtension;

    if (deviceExtension != NULL && !(deviceExtension->DeviceFlags & DF_REMOVED)) {
        deviceExtension->DeviceFlags |= DF_PENDING_REMOVE;
        MU_fCloseEndpoints(deviceExtension);
    } else {
        muInstance->Device->RemoveComplete();
        muInstance->Device = NULL;
    }
}

// Address: 0x001BD8F5
// Status: matching
// Opens the default, bulk-in and bulk-out endpoints of the memory unit. On failure the
// device object is closed again; on success the device name "\Device\MU_n" is formatted.
extern "C" LONG __stdcall MU_CreateDeviceObject(ULONG Port, ULONG Slot, STRING *DeviceName)
{
    LONG status = STATUS_SUCCESS;
    MU_INSTANCE *muInstance = &MU_DriverExtension.Nodes[Port * MU_SLOTS_PER_PORT + Slot];
    MU_DEVICE_EXTENSION *deviceExtension;
    LONG usbdStatus;
    KIRQL oldIrql;

    oldIrql = KeRaiseIrqlToDpcLevel();
    deviceExtension = MU_AcquireDeviceObject();
    if (deviceExtension == NULL) {
        status = STATUS_NO_MEMORY;
        KeLowerIrql(oldIrql);
        return status;
    }
    if (muInstance->Device == NULL) {
        MU_ReleaseDeviceObject(deviceExtension);
        status = STATUS_DEVICE_NOT_CONNECTED;
        KeLowerIrql(oldIrql);
        return status;
    }
    muInstance->DeviceExtension = deviceExtension;
    deviceExtension->MuInstance = muInstance;
    KeInitializeDpc(&deviceExtension->Mrb.TimeoutDpcObject, MU_MrbTimeout, deviceExtension);
    KeInitializeTimer(&deviceExtension->Mrb.Timer);
    KeInitializeEvent(&deviceExtension->CloseEvent, NotificationEvent, FALSE);
    deviceExtension->Urb.Header.Length = sizeof(URB_OPEN_ENDPOINT);
    deviceExtension->Urb.Header.CompleteProc = NULL;
    deviceExtension->Urb.Header.Function = URB_FUNCTION_OPEN_DEFAULT_ENDPOINT;

    usbdStatus = muInstance->Device->SubmitRequest(&deviceExtension->Urb);
    if (USBD_SUCCESS(usbdStatus)) {
        deviceExtension->DeviceFlags |= DF_DEFAULT_ENDPOINT_OPEN;
        deviceExtension->Urb.Header.CompleteProc = NULL;
        deviceExtension->Urb.Header.Length = sizeof(URB_OPEN_ENDPOINT);
        deviceExtension->Urb.Header.Function = URB_FUNCTION_OPEN_ENDPOINT;
        deviceExtension->Urb.OpenEndpoint.EndpointAddress = muInstance->BulkInEndpointAddress;
        deviceExtension->Urb.OpenEndpoint.Interval = 0;
        deviceExtension->Urb.OpenEndpoint.EndpointType = USB_ENDPOINT_TYPE_BULK;
        deviceExtension->Urb.OpenEndpoint.MaxPacketSize = MU_BULK_PACKET_SIZE;
        usbdStatus = muInstance->Device->SubmitRequest(&deviceExtension->Urb);
        if (USBD_SUCCESS(usbdStatus)) {
            deviceExtension->DeviceFlags |= DF_BULK_IN_ENDPOINT_OPEN;
            deviceExtension->Urb.Header.CompleteProc = NULL;
            deviceExtension->BulkInEndpointHandle = deviceExtension->Urb.OpenEndpoint.EndpointHandle;
            deviceExtension->Urb.Header.Length = sizeof(URB_OPEN_ENDPOINT);
            deviceExtension->Urb.Header.Function = URB_FUNCTION_OPEN_ENDPOINT;
            deviceExtension->Urb.OpenEndpoint.EndpointAddress = muInstance->BulkOutEndpointAddress;
            deviceExtension->Urb.OpenEndpoint.Interval = 0;
            deviceExtension->Urb.OpenEndpoint.EndpointType = USB_ENDPOINT_TYPE_BULK;
            deviceExtension->Urb.OpenEndpoint.MaxPacketSize = MU_BULK_PACKET_SIZE;
            usbdStatus = muInstance->Device->SubmitRequest(&deviceExtension->Urb);
            if (USBD_SUCCESS(usbdStatus)) {
                deviceExtension->DeviceFlags |= DF_BULK_OUT_ENDPOINT_OPEN;
                deviceExtension->BulkOutEndpointHandle = deviceExtension->Urb.OpenEndpoint.EndpointHandle;
                goto opened;
            }
        }
    }
    status = IUsbDevice::NtStatusFromUsbdStatus(usbdStatus);
opened:
    KeLowerIrql(oldIrql);
    if (NT_ERROR(status)) {
        MU_CloseDeviceObject(Port, Slot);
    } else {
        DeviceName->Length = sizeof("\\Device\\MU_0") - 1;
        sprintf(DeviceName->Buffer, "\\Device\\MU_%x", deviceExtension->DeviceObjectNumber);
    }
    return status;
}

// Address: 0x001BD888
// Status: matching
extern "C" void __stdcall MU_CloseDeviceObject(ULONG Port, ULONG Slot)
{
    MU_INSTANCE *muInstance = &MU_DriverExtension.Nodes[Port * MU_SLOTS_PER_PORT + Slot];
    MU_DEVICE_EXTENSION *deviceExtension;
    KIRQL oldIrql;

    oldIrql = KeRaiseIrqlToDpcLevel();
    deviceExtension = muInstance->DeviceExtension;
    if (deviceExtension->MuInstance != NULL) {
        deviceExtension->DeviceFlags |= DF_PENDING_CLOSE;
        MU_fCloseEndpoints(deviceExtension);
        KeLowerIrql(oldIrql);
        KeWaitForSingleObject(&deviceExtension->CloseEvent, Executive, KernelMode, FALSE, NULL);
    } else {
        muInstance->DeviceExtension = NULL;
        KeLowerIrql(oldIrql);
    }
    MU_ReleaseDeviceObject(deviceExtension);
}

// Not in the image: unused, dropped by /OPT:REF (in xapilib's mu.obj).
extern "C" PDEVICE_OBJECT __stdcall MU_GetExistingDeviceObject(ULONG Port, ULONG Slot)
{
    return MU_DriverExtension.Nodes[Port * MU_SLOTS_PER_PORT + Slot].DeviceExtension->DeviceObject;
}

// Address: 0x001BD839
// Status: matching
void __fastcall MU_fCloseEndpoints(MU_DEVICE_EXTENSION *DeviceExtension)
{
    if (!(DeviceExtension->DeviceFlags & DF_CLOSING_ENDPOINTS)) {
        DeviceExtension->DeviceFlags |= DF_CLOSING_ENDPOINTS;
        MU_CloseEndpointCompletion(NULL, DeviceExtension);
    }
}

// Address: 0x001BD767
// Status: matching
// Closes the endpoints one at a time (bulk-out, bulk-in, default), resubmitting the
// close URB with itself as completion; when all are closed it wakes a waiter in
// MU_CloseDeviceObject and completes a pending USB device removal.
void __stdcall MU_CloseEndpointCompletion(URB *Urb, PVOID Context)
{
    ULONG deviceFlags;
    ULONG flags;
    PVOID endpointHandle;
    MU_DEVICE_EXTENSION *deviceExtension = (MU_DEVICE_EXTENSION *)Context;
    MU_INSTANCE *muInstance = deviceExtension->MuInstance;
    deviceFlags = deviceExtension->DeviceFlags;

    if (deviceFlags & DF_BULK_OUT_ENDPOINT_OPEN) {
        deviceExtension->CloseEndpointUrb.Hdr.CompleteProc = MU_CloseEndpointCompletion;
        deviceExtension->CloseEndpointUrb.Hdr.Length = sizeof(URB_CLOSE_ENDPOINT);
        endpointHandle = deviceExtension->BulkOutEndpointHandle;
        deviceExtension->BulkOutEndpointHandle = NULL;
        deviceExtension->CloseEndpointUrb.Hdr.Function = URB_FUNCTION_CLOSE_ENDPOINT;
        deviceExtension->CloseEndpointUrb.EndpointHandle = endpointHandle;
        deviceFlags &= ~DF_BULK_OUT_ENDPOINT_OPEN;
        deviceExtension->CloseEndpointUrb.Hdr.CompleteContext = deviceExtension;
        deviceExtension->DeviceFlags = deviceFlags;
    } else {
        if (deviceFlags & DF_BULK_IN_ENDPOINT_OPEN) {
            endpointHandle = deviceExtension->BulkInEndpointHandle;
            deviceExtension->BulkInEndpointHandle = NULL;
            deviceExtension->CloseEndpointUrb.Hdr.Length = sizeof(URB_CLOSE_ENDPOINT);
            deviceExtension->CloseEndpointUrb.Hdr.Function = URB_FUNCTION_CLOSE_ENDPOINT;
            deviceExtension->CloseEndpointUrb.EndpointHandle = endpointHandle;
            deviceFlags &= ~DF_BULK_IN_ENDPOINT_OPEN;
        } else {
            if (deviceFlags & DF_DEFAULT_ENDPOINT_OPEN) {
                deviceExtension->CloseEndpointUrb.Hdr.Function = URB_FUNCTION_CLOSE_DEFAULT_ENDPOINT;
                deviceFlags &= ~DF_DEFAULT_ENDPOINT_OPEN;
            } else {
                deviceFlags &= ~DF_CLOSING_ENDPOINTS;
                deviceExtension->DeviceFlags = deviceFlags;
                deviceExtension->MuInstance = NULL;
                if (deviceFlags & DF_PENDING_CLOSE) {
                    muInstance->DeviceExtension = NULL;
                    KeSetEvent(&deviceExtension->CloseEvent, IO_NO_INCREMENT, FALSE);
                    deviceExtension->DeviceFlags &= ~DF_PENDING_CLOSE;
                }
                if (deviceExtension->DeviceFlags & DF_PENDING_REMOVE) {
                    muInstance->Device->RemoveComplete();
                    muInstance->Device = NULL;
                    flags = deviceExtension->DeviceFlags;
                    deviceExtension->DeviceFlags = (flags & ~DF_PENDING_REMOVE) | DF_REMOVED;
                    return;
                }
                return;
            }
            deviceExtension->CloseEndpointUrb.Hdr.Length = sizeof(URB_CLOSE_ENDPOINT);
        }
        deviceExtension->CloseEndpointUrb.Hdr.CompleteProc = MU_CloseEndpointCompletion;
        deviceExtension->CloseEndpointUrb.Hdr.CompleteContext = deviceExtension;
        deviceExtension->DeviceFlags = deviceFlags;
    }
    muInstance->Device->SubmitRequest((URB *)(&deviceExtension->CloseEndpointUrb));
}

// Address: 0x002617A0
MU_DRIVER_EXTENSION MU_DriverExtension;

#pragma data_seg(".XPP$Data")
// Address: 0x001BC7E0
extern "C" XPP_DEVICE_TYPE XDEVICE_TYPE_MEMORY_UNIT_TABLE = { { 0, 0, 0 } };

// Address: 0x001BC7EC
extern "C" XPP_DEVICE_TYPE *MU_Types[1] = { &XDEVICE_TYPE_MEMORY_UNIT_TABLE };

// Address: 0x001BC7F0
extern "C" USB_CLASS_DRIVER_DESCRIPTION MU_Description = { 0xFFFF0882, MU_Init, MU_AddDevice, MU_RemoveDevice, 1, MU_Types };

// Address: 0x001BC808
USB_RESOURCE_REQUIREMENTS MU_gResourceRequirements = { 2, 0, 0, 1, 2, 0, 0, 0x20, 0, 0 };

// Dynamic initializer of the driver object: the major functions without a handler of their own are
// the kernel's IoInvalidDeviceRequest, an import whose address is not a link time constant.
// Address: 0x001BDAA9
// Status: matching
// Symbol: _$E1
DRIVER_OBJECT MU_DriverObject = {
    MU_StartIo,
    NULL,
    NULL,
    {
        IoInvalidDeviceRequest, IoInvalidDeviceRequest, MU_InternalIo, MU_InternalIo,
        IoInvalidDeviceRequest, IoInvalidDeviceRequest, IoInvalidDeviceRequest, IoInvalidDeviceRequest,
        IoInvalidDeviceRequest, IoInvalidDeviceRequest, MU_InternalIo, MU_InternalIo,
        IoInvalidDeviceRequest, IoInvalidDeviceRequest
    }
};

#pragma data_seg(".XPP$ClassMU")
// Address: 0x001BC7C8
extern "C" USB_CLASS_DRIVER_DESCRIPTION *MU_DescriptionPointer = &MU_Description;
#pragma data_seg()
