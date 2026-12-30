// CompileFlags: /O1giy /Gz /Gy
/* The controller's own hub: its ports are reset and disabled, and what is plugged in or out
   is told to the bus driver. The port status register is written through a local of which only
   the lower half is set, so that the upper half is what the stack held (original defect). */
#include "segments.h"
#include "ohcd.h"

/* in units of 100 ns, relative */
#define PORT_RESET_TIMEOUT              (-1000000)

typedef struct _OHCD_PORT_INFO { USHORT PortsConnectionChanged; USHORT PortsConnected; } OHCD_PORT_INFO;
extern "C" void __fastcall OHCD_RootHubProcessHotPlug(OHCD_DEVICE_EXTENSION *DeviceExtension, OHCD_PORT_INFO *PortInfo);
extern "C" void __stdcall OHCD_RootHubResetDpc(KDPC *Dpc, PVOID DeviceExtensionPtr, PVOID Bogus1, PVOID Bogus2);

#pragma code_seg(".XPPCINIT")
// Address: 0x001BD295
// Status: matching
extern "C" void __fastcall OHCD_RootHubInitialize(OHCD_DEVICE_EXTENSION *DeviceExtension)
{
    OHCI_OPERATIONAL_REGISTERS *registers = DeviceExtension->OperationalRegisters;
    OHCD_PORT_INFO portInfo;
    HC_RH_STATUS rhStatus;
    ULONG mask;
    ULONG port;
    KIRQL oldIrql;

    KeInitializeTimerEx(&DeviceExtension->RootHubObject.ResetTimeoutTimer, NotificationTimer);
    KeInitializeDpc(&DeviceExtension->RootHubObject.ResetTimeoutDPC, OHCD_RootHubResetDpc, DeviceExtension);
    DeviceExtension->RootHubObject.NumberOfPorts = OHCD_ROOT_HUB_PORTS;
    rhStatus.ul = registers->HcRhStatus.ul;
    rhStatus.HubStatus = 0;
    registers->HcRhStatus.ul = rhStatus.ul;
    memset(&portInfo, 0, sizeof(portInfo));
    mask = 1;
    for (port = 0; port < DeviceExtension->RootHubObject.NumberOfPorts; port++, mask <<= 1) {
        HC_RH_PORT_STATUS rhPortStatus;

        rhPortStatus.ul = registers->HcRhPortStatus[port].ul;
        if (rhPortStatus.PortStatus & HC_PORT_CONNECTED) {
            portInfo.PortsConnected |= (USHORT)mask;
            portInfo.PortsConnectionChanged |= (USHORT)mask;
        }
        rhPortStatus.PortStatus = 0;
        registers->HcRhPortStatus[port].ul = rhPortStatus.ul;
    }
    registers->HcInterruptEnable = HC_INT_ROOT_HUB_STATUS_CHANGE;
    oldIrql = KeRaiseIrqlToDpcLevel();
    OHCD_RootHubProcessHotPlug(DeviceExtension, &portInfo);
    KeLowerIrql(oldIrql);
}
#pragma code_seg(".XPPCODE")

// Address: 0x001C2344
// Status: matching
// Collects connect changes per port, completes a pending port reset and
// acknowledges the change bits, then runs the hot plug pass. The original
// reads the first port status register once before the loop and discards the
// value; the volatile read below reproduces it (without it the load is gone
// and the prologue schedule differs). The port count is read into a local.
extern "C" void __fastcall OHCD_RootHubProcessInterrupt(OHCD_DEVICE_EXTENSION *DeviceExtension)
{
    OHCI_OPERATIONAL_REGISTERS *registers = DeviceExtension->OperationalRegisters;
    OHCD_PORT_INFO portInfo;
    ULONG mask;
    ULONG port;
    ULONG numberOfPorts = DeviceExtension->RootHubObject.NumberOfPorts;

    *(volatile ULONG *)&registers->HcRhPortStatus[0].ul;
    memset(&portInfo, 0, sizeof(portInfo));
    mask = 1;
    for (port = 0; port < numberOfPorts; port++, mask <<= 1) {
        HC_RH_PORT_STATUS rhPortStatus;

        rhPortStatus.ul = registers->HcRhPortStatus[port].ul;
        if (rhPortStatus.PortStatusChange & HC_PORT_RESET_CHANGE) {
            void (__stdcall *proc)(LONG, PVOID) = DeviceExtension->RootHubObject.ResetComplete;
            PVOID context = DeviceExtension->RootHubObject.ResetContext;

            if (proc != NULL) {
                KeCancelTimer(&DeviceExtension->RootHubObject.ResetTimeoutTimer);
                DeviceExtension->RootHubObject.ResetComplete = NULL;
                DeviceExtension->RootHubObject.ResetContext = NULL;
                /* USBD_STATUS_SUCCESS, or USBD_STATUS_LOWSPEED from the port's bit */
                proc((rhPortStatus.ul & HC_PORT_LOW_SPEED) << 15, context);
            }
        }
        if (rhPortStatus.PortStatusChange & HC_PORT_CONNECT_CHANGE) {
            portInfo.PortsConnectionChanged |= (USHORT)mask;
            if (rhPortStatus.PortStatus & HC_PORT_CONNECTED) {
                portInfo.PortsConnected |= (USHORT)mask;
            }
        }
        rhPortStatus.PortStatus = 0;
        registers->HcRhPortStatus[port].ul = rhPortStatus.ul;
    }
    OHCD_RootHubProcessHotPlug(DeviceExtension, &portInfo);
}

// Address: 0x001C2220
// Status: matching
// Reports root hub connection changes to USBD. The loop counts port indices
// from 0 and passes port + 1; VC7 strength-reduces that to a 1-based byte
// counter in a stack slot (the 1-based counter in source forced an ebp frame).
extern "C" void __fastcall OHCD_RootHubProcessHotPlug(OHCD_DEVICE_EXTENSION *DeviceExtension, OHCD_PORT_INFO *PortInfo)
{
    UCHAR mask = 1;
    UCHAR port;

    for (port = 0; port < DeviceExtension->RootHubObject.NumberOfPorts; port++, mask <<= 1) {
        if (PortInfo->PortsConnectionChanged & mask) {
            if (PortInfo->PortsConnected & mask) {
                if (DeviceExtension->RootHubObject.DeviceDetectedBitmap & mask) {
                    USBD_DeviceDisconnected(DeviceExtension, port + 1);
                } else {
                    DeviceExtension->RootHubObject.DeviceDetectedBitmap |= mask;
                }
                USBD_DeviceConnected(DeviceExtension, port + 1);
            } else if (DeviceExtension->RootHubObject.DeviceDetectedBitmap & mask) {
                DeviceExtension->RootHubObject.DeviceDetectedBitmap &= ~mask;
                USBD_DeviceDisconnected(DeviceExtension, port + 1);
            }
        }
    }
}

// Address: 0x001C22AF
// Status: matching
extern "C" void __stdcall HCD_ResetRootHubPort(PVOID HcdDeviceExtension, ULONG PortNumber, void (__stdcall *ResetCompleteProc)(LONG, PVOID), PVOID CompleteContext)
{
    OHCD_DEVICE_EXTENSION *deviceExtension = (OHCD_DEVICE_EXTENSION *)HcdDeviceExtension;
    HC_RH_PORT_STATUS rhPortStatus;
    LARGE_INTEGER due;

    deviceExtension->RootHubObject.ResetComplete = ResetCompleteProc;
    deviceExtension->RootHubObject.ResetContext = CompleteContext;
    rhPortStatus.PortStatus = HC_PORT_SET_RESET;
    deviceExtension->OperationalRegisters->HcRhPortStatus[PortNumber - 1].ul = rhPortStatus.ul;
    due.QuadPart = PORT_RESET_TIMEOUT;
    KeSetTimer(&deviceExtension->RootHubObject.ResetTimeoutTimer, due, &deviceExtension->RootHubObject.ResetTimeoutDPC);
}

// Address: 0x001C22FC
// Status: matching
extern "C" void __stdcall HCD_DisableRootHubPort(PVOID HcdExtension, ULONG PortNumber)
{
    OHCD_DEVICE_EXTENSION *deviceExtension = (OHCD_DEVICE_EXTENSION *)HcdExtension;
    HC_RH_PORT_STATUS rhPortStatus;

    rhPortStatus.PortStatus = HC_PORT_CLEAR_ENABLE;
    deviceExtension->OperationalRegisters->HcRhPortStatus[PortNumber - 1].ul = rhPortStatus.ul;
}

// Address: 0x001C2319
// Status: matching
extern "C" void __stdcall OHCD_RootHubResetDpc(KDPC *Dpc, PVOID DeviceExtensionPtr, PVOID Bogus1, PVOID Bogus2)
{
    OHCD_DEVICE_EXTENSION *deviceExtension = (OHCD_DEVICE_EXTENSION *)DeviceExtensionPtr;
    void (__stdcall *proc)(LONG, PVOID) = deviceExtension->RootHubObject.ResetComplete;
    PVOID context = deviceExtension->RootHubObject.ResetContext;

    if (proc) {
        deviceExtension->RootHubObject.ResetComplete = NULL;
        deviceExtension->RootHubObject.ResetContext = NULL;
        proc(USBD_STATUS_REQUEST_FAILED, context);
    }
}
