// CompileFlags: /O1giy /Ob0 /Gz /Gy
/* OHCD devsys.c: taking the OHCI host controller away from the system management
   (SMM/BIOS) driver and bringing it out of suspend before the Xbox driver uses it.
   Hand decompiled from the 4134 XBE; names from the XDK 4361 debug library. */
#include "segments.h"
#include "ohcd.h"

// Layout: stand-in (the kernel's function declared by hand in the file)
extern "C" {
__declspec(dllimport) LONG __stdcall KeDelayExecutionThread(char WaitMode, BOOLEAN Alertable, LARGE_INTEGER *Interval);
}

#pragma code_seg(".XPPCINIT")
// Address: 0x001BD56B
// Status: matching
// Reads the OHCI HcRevision register; the caller (HCD_NewHostController) ignores the result.
extern "C" ULONG __stdcall OHCD_DevSysCheckHardware(OHCD_DEVICE_EXTENSION *DeviceExtension)
{
    return DeviceExtension->OperationalRegisters->HcRevision;
}

// Address: 0x001BD576
// Status: matching
extern "C" void __stdcall OHCD_DevSysTakeControl(OHCD_DEVICE_EXTENSION *DeviceExtension)
{
    volatile OHCI_OPERATIONAL_REGISTERS *registers = DeviceExtension->OperationalRegisters;
    HC_CONTROL_REGISTER control;
    HC_COMMAND_STATUS commandStatus;
    LARGE_INTEGER interval;

    control.ul = registers->HcControl.ul;
    if (control.InterruptRouting) {
        commandStatus.ul = registers->HcCommandStatus.ul;
        commandStatus.OwnershipChangeRequest = 1;
        registers->HcCommandStatus.ul = commandStatus.ul;
        registers = DeviceExtension->OperationalRegisters;
        while (registers->HcControl.InterruptRouting) {
        }
    } else {
        if (control.HostControllerFunctionalState != HC_OPSTATE_USB_RESET
            && control.HostControllerFunctionalState != HC_OPSTATE_USB_OPERATIONAL) {
            control.HostControllerFunctionalState = HC_OPSTATE_USB_RESUME;
            registers->HcControl.ul = control.ul;
            interval.QuadPart = -200000;
            KeDelayExecutionThread(0, FALSE, &interval);
        }
    }
}

