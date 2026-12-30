/* The driver of the USB host controller, which is an OHCI one: its registers and
   descriptors as the controller reads them (OpenHCI 1.0a), and the driver's own
   endpoints, transfer descriptors, pool and schedule around them. The names of the
   structures and their members are those of the XDK 4361's debug library. */
#ifndef JSRF_OHCD_H
#define JSRF_OHCD_H
#include "usbd.h"

/* ---- What the controller reads in memory ---- */

typedef union _OHCI_ENDPOINT_CONTROL {
    ULONG ul;
    struct {
        ULONG FunctionAddress : 7;
        ULONG EndpointAddress : 4;
        ULONG Direction : 2;
        ULONG Speed : 1;
        ULONG Skip : 1;
        ULONG Format : 1;               /* isochronous */
        ULONG MaximumPacketSize : 11;
        ULONG FutureSoftwareUse : 5;
    };
} OHCI_ENDPOINT_CONTROL;

/* Direction; of a control endpoint each transfer descriptor has its own */
#define OHCI_DIRECTION_FROM_TD          0
#define OHCI_DIRECTION_OUT              1
#define OHCI_DIRECTION_IN               2

/* The addresses in it are physical, and the queue is empty when head and tail are equal. */
typedef struct _OHCI_ENDPOINT_DESCRIPTOR {
    OHCI_ENDPOINT_CONTROL Control;
    ULONG TailP;
    ULONG HeadPHaltCarry;
    ULONG NextED;
} OHCI_ENDPOINT_DESCRIPTOR;

/* HeadPHaltCarry: descriptors stand on 16 bytes, and the low bits of the head are flags */
#define OHCI_ED_HALTED                  0x00000001
#define OHCI_ED_TOGGLE_CARRY            0x00000002
#define OHCI_ED_HEAD_FLAGS              0x0000000F

#define OHCI_GET_HEADP(Descriptor) \
    ((Descriptor)->HeadPHaltCarry & ~OHCI_ED_HEAD_FLAGS)
#define OHCI_SET_HEADP(Descriptor, HeadP) \
    ((Descriptor)->HeadPHaltCarry = ((HeadP) & ~OHCI_ED_HEAD_FLAGS) | \
                                    ((Descriptor)->HeadPHaltCarry & OHCI_ED_HEAD_FLAGS))

typedef struct _OHCI_TRANSFER_DESCRIPTOR {
    ULONG FutureSoftwareUse1 : 16;
    ULONG Format : 1;                   /* isochronous, by a bit that OHCI leaves to the driver */
    ULONG FutureSoftwareUse2 : 1;
    ULONG BufferRounding : 1;           /* a short packet is no error */
    ULONG Direction_PID : 2;            /* USB_TRANSFER_DIRECTION_ */
    ULONG DelayInterrupt : 3;           /* in frames */
    ULONG DataToggle : 2;
    ULONG ErrorCount : 2;
    ULONG ConditionCode : 4;
    ULONG CurrentBufferPointer;
    union {
        ULONG NextTD;
        struct _OHCI_TRANSFER_DESCRIPTOR *NextTDVirtual;
    };
    ULONG BufferEnd;                    /* the last byte */
} OHCI_TRANSFER_DESCRIPTOR;

#define OHCI_NO_INTERRUPT               7

/* DataToggle; below 2 the endpoint's toggle carry counts */
#define OHCI_TOGGLE_DATA0               2
#define OHCI_TOGGLE_DATA1               3

/* ConditionCode. With USBD_STATUS_HALTED it is the status of a request that failed. */
#define OHCI_CC_NO_ERROR                0x0
#define OHCI_CC_DATA_UNDERRUN           0x9
#define OHCI_CC_NOT_ACCESSED            0xE
/* OHCI has it for not accessed as well; the driver marks what it takes back itself */
#define OHCI_CC_CANCELED                0xF

/* a descriptor's buffer lies in no more than two pages */
#define OHCI_PAGE_SIZE                  0x1000

/* The host controller communications area */
typedef struct _OHCI_HCCA {
    ULONG InterruptTable[32];
    USHORT FrameNumber;
    USHORT Pad1;
    ULONG DoneHead;
    UCHAR Reserved[120];
} OHCI_HCCA;

/* ---- The controller's registers ---- */

typedef union _HC_CONTROL_REGISTER {
    ULONG ul;
    struct {
        ULONG ControlBulkServiceRatio : 2;
        ULONG PeriodicListEnable : 1;
        ULONG IsochronousEnable : 1;
        ULONG ControlListEnable : 1;
        ULONG BulkListEnable : 1;
        ULONG HostControllerFunctionalState : 2;
        ULONG InterruptRouting : 1;     /* to the system management's driver */
        ULONG RemoteWakeupConnected : 1;
        ULONG RemoteWakeupEnabled : 1;
        ULONG Reserved : 21;
    };
} HC_CONTROL_REGISTER;

/* HostControllerFunctionalState */
#define HCFS_USB_RESET                  0
#define HCFS_USB_RESUME                 1
#define HCFS_USB_OPERATIONAL            2

/* The same as bits of the whole register */
#define HC_CTL_THREE_CONTROL_PER_BULK   0x00000002
#define HC_CTL_PERIODIC_LIST_ENABLE     0x00000004
#define HC_CTL_ISOCHRONOUS_ENABLE       0x00000008
#define HC_CTL_CONTROL_LIST_ENABLE      0x00000010
#define HC_CTL_BULK_LIST_ENABLE         0x00000020
#define HC_CTL_USB_OPERATIONAL          (HCFS_USB_OPERATIONAL << 6)

typedef union _HC_COMMAND_STATUS {
    ULONG ul;
    struct {
        ULONG HostControllerReset : 1;
        ULONG ControlListFilled : 1;
        ULONG BulkListFilled : 1;
        ULONG OwnerShipChangeRequest : 1;
        ULONG Reserved : 12;
        ULONG SchedulingOverrunCount : 2;
        ULONG Reserved2 : 14;
    };
} HC_COMMAND_STATUS;

/* The same as bits of the whole register; one that is written as 0 stays as it is */
#define HC_CMD_HOST_CONTROLLER_RESET    0x00000001
#define HC_CMD_CONTROL_LIST_FILLED      0x00000002
#define HC_CMD_BULK_LIST_FILLED         0x00000004

/* HcInterruptStatus, HcInterruptEnable and HcInterruptDisable */
#define HC_INT_SCHEDULING_OVERRUN       0x00000001
#define HC_INT_WRITEBACK_DONE_HEAD      0x00000002
#define HC_INT_START_OF_FRAME           0x00000004
#define HC_INT_UNRECOVERABLE_ERROR      0x00000010
#define HC_INT_FRAME_NUMBER_OVERFLOW    0x00000020
#define HC_INT_ROOT_HUB_STATUS_CHANGE   0x00000040
#define HC_INT_MASTER_INTERRUPT_ENABLE  0x80000000

typedef union _HC_FRAME_INTERVAL {
    ULONG ul;
    struct {
        ULONG FrameInterval : 14;       /* one less than the bit times of a frame */
        ULONG Reserved : 2;
        ULONG FullSpeedMaximumPacketSize : 15;
        ULONG FrameIntervalToggle : 1;
    };
} HC_FRAME_INTERVAL;

/* The bit times of a frame, and those of them that transfers may use */
#define FRAME_BIT_TIMES                 12000
#define TOTAL_BANDWIDTH                 10104

typedef union _HC_RH_DESCRIPTOR_A {
    ULONG ul;
    struct {
        UCHAR NumberDownstreamPorts;
        UCHAR PowerSwitchingMode : 1;
        UCHAR NoPowerSwitch : 1;
        UCHAR DeviceType : 1;
        UCHAR OverCurrentProtectionMode : 1;
        UCHAR NoOverCurrentProtection : 1;
        UCHAR ReservedBits : 3;
        UCHAR Reserved;
        UCHAR PowerOnToPowerGoodTime;
    };
} HC_RH_DESCRIPTOR_A;

#define HC_RHA_NO_POWER_SWITCH                  0x00000200
#define HC_RHA_NO_OVER_CURRENT_PROTECTION       0x00001000

typedef union _HC_RH_DESCRIPTOR_B {
    ULONG ul;
    struct {
        USHORT DeviceRemovable;
        USHORT PortPowerControlMask;
    };
} HC_RH_DESCRIPTOR_B;

typedef union _HC_RH_STATUS {
    ULONG ul;
    struct {
        USHORT HubStatus;
        USHORT HubStatusChange;
    };
} HC_RH_STATUS;

#define HC_RHS_CLEAR_REMOTE_WAKEUP_ENABLE       0x80000000

/* A change is acknowledged by writing its bit back. */
typedef union _HC_RH_PORT_STATUS {
    ULONG ul;
    struct {
        USHORT PortStatus;
        USHORT PortStatusChange;
    };
} HC_RH_PORT_STATUS;

/* PortStatus as it is read */
#define HC_PORT_CONNECTED               0x0001
#define HC_PORT_LOW_SPEED               0x0200
/* PortStatus as it is written */
#define HC_PORT_CLEAR_ENABLE            0x0001
#define HC_PORT_SET_RESET               0x0010
/* PortStatusChange */
#define HC_PORT_CONNECT_CHANGE          0x0001
#define HC_PORT_RESET_CHANGE            0x0010

/* The console's root hub */
#define OHCD_ROOT_HUB_PORTS             4

typedef struct _OHCI_OPERATIONAL_REGISTERS {
    ULONG HcRevision;
    HC_CONTROL_REGISTER HcControl;
    HC_COMMAND_STATUS HcCommandStatus;
    ULONG HcInterruptStatus;
    ULONG HcInterruptEnable;
    ULONG HcInterruptDisable;
    ULONG HcHCCA;
    ULONG HcPeriodCurrentED;
    ULONG HcControlHeadED;
    ULONG HcControlCurrentED;
    ULONG HcBulkHeadED;
    ULONG HcBulkCurrentED;
    ULONG HcDoneHead;
    HC_FRAME_INTERVAL HcFmInterval;
    ULONG HcFmRemaining;
    ULONG HcFmNumber;
    ULONG HcPeriodicStart;
    ULONG HcLSThreshold;
    HC_RH_DESCRIPTOR_A HcRhDescriptorA;
    HC_RH_DESCRIPTOR_B HcRhDescriptorB;
    HC_RH_STATUS HcRhStatus;
    HC_RH_PORT_STATUS HcRhPortStatus[OHCD_ROOT_HUB_PORTS];
} OHCI_OPERATIONAL_REGISTERS;

/* ---- The driver's endpoints and transfer descriptors ---- */

typedef struct _OHCD_ENDPOINT {
    OHCI_ENDPOINT_DESCRIPTOR HcEndpointDescriptor;
    UCHAR Flags;
    UCHAR EndpointType;
    UCHAR ScheduleIndex;
    UCHAR PollingInterval;
    ULONG PhysicalAddress;
    struct _OHCD_ENDPOINT *Next;
    ULONG PauseFrame;                   /* from this frame on the controller is done with it */
    UCHAR PendingPauseCount;            /* what waits for that */
    UCHAR Padding;
    USHORT Bandwidth;
    USHORT TDInUseCount;                /* of an interrupt endpoint */
    UCHAR QueuedUrbCount;
    UCHAR ProgrammedUrbCount;
    URB *PendingUrbHeadP;               /* of an interrupt endpoint: those without descriptors yet */
    URB *PendingUrbTailP;
} OHCD_ENDPOINT, *POHCD_ENDPOINT;

/* Flags */
#define OHCD_ENDPOINT_FLAG_CLOSING      0x10
#define OHCD_ENDPOINT_FLAG_PAUSING      0x20
/* it was paused while an interrupt was outstanding: the deferred routine waits once more */
#define OHCD_ENDPOINT_FLAG_DELAY_PAUSE  0x40

typedef struct _OHCD_TRANSFER_DESCRIPTOR {
    OHCI_TRANSFER_DESCRIPTOR HcTransferDescriptor;
    ULONG PhysicalAddress;
    union {
        struct _OHCD_TRANSFER_DESCRIPTOR *NextFree;
        OHCD_ENDPOINT *Endpoint;
    };
    URB *Urb;
    UCHAR Flags;
    UCHAR Bytes;
    UCHAR Type;
    UCHAR HostControllerNumber;
} OHCD_TRANSFER_DESCRIPTOR, *POHCD_TRANSFER_DESCRIPTOR;

/* Flags: the last descriptor of its request */
#define OHCD_TD_FLAG_LAST               0x02

/* Type; the dummy is the empty one that ends an endpoint's queue */
#define OHCD_TD_TYPE_DATA               0
#define OHCD_TD_TYPE_SETUP              1
#define OHCD_TD_TYPE_STATUS             2
#define OHCD_TD_TYPE_DUMMY              3

/* A request's HcdUrbFlags */
#define OHCD_URB_FLAG_CANCELING         0x01
#define OHCD_URB_FLAG_QUEUED            0x02
#define OHCD_URB_FLAG_PROGRAMMED        0x04
#define OHCD_URB_FLAG_COMPLETED         0x08

/* ---- The pool of them ---- */

typedef struct _OHCD_POOL {
    ULONG VirtualToPhysical;
    OHCI_HCCA *Hcca[1];
    OHCD_ENDPOINT *FreeEndpoints;
    OHCD_TRANSFER_DESCRIPTOR *FreeTDs;
    OHCD_TRANSFER_DESCRIPTOR *FirstTD;
    OHCD_TRANSFER_DESCRIPTOR *LastTD;
    ULONG LostDoneHeadCount;
    ULONG LostMinimumDoneListLength;
    USHORT ControlQuota;
    USHORT ControlQuotaRemaining;
    USHORT BulkQuota;
    USHORT BulkQuotaRemaining;
    ULONG IsochFreeEndpoints;
    ULONG IsochMaxBuffers;
} OHCD_POOL;
extern OHCD_POOL OHCD_GlobalPool;

extern "C" {
__inline OHCI_HCCA *__stdcall OHCD_PoolGetHcca(UCHAR HostControllerNumber)
{
    return OHCD_GlobalPool.Hcca[HostControllerNumber];
}

__inline OHCD_ENDPOINT *__stdcall OHCD_PoolAllocateEndpoint(void)
{
    OHCD_ENDPOINT *endpoint = OHCD_GlobalPool.FreeEndpoints;

    if (endpoint != NULL) {
        OHCD_GlobalPool.FreeEndpoints = endpoint->Next;
    }
    return endpoint;
}

__inline void __stdcall OHCD_PoolFreeEndpoint(OHCD_ENDPOINT *Endpoint)
{
    Endpoint->Next = OHCD_GlobalPool.FreeEndpoints;
    OHCD_GlobalPool.FreeEndpoints = Endpoint;
}

/* An empty pool is tested for and then written through all the same (original defect). */
__inline OHCD_TRANSFER_DESCRIPTOR *__stdcall OHCD_PoolAllocateTD(UCHAR HostControllerNumber)
{
    OHCD_TRANSFER_DESCRIPTOR *td = OHCD_GlobalPool.FreeTDs;

    if (td != NULL) {
        OHCD_GlobalPool.FreeTDs = td->NextFree;
    }
    td->HcTransferDescriptor.Format = 0;
    td->HostControllerNumber = HostControllerNumber;
    return td;
}

__inline void __stdcall OHCD_PoolFreeTD(OHCD_TRANSFER_DESCRIPTOR *TD)
{
    TD->HcTransferDescriptor.NextTD = 0xFFFFFFFF;
    TD->HostControllerNumber = 0xFF;
    TD->NextFree = OHCD_GlobalPool.FreeTDs;
    OHCD_GlobalPool.FreeTDs = TD;
}

__inline OHCD_TRANSFER_DESCRIPTOR *__stdcall OHCD_PoolTDFromPhysicalAddress(ULONG PhysicalAddress)
{
    return (OHCD_TRANSFER_DESCRIPTOR *)(PhysicalAddress + OHCD_GlobalPool.VirtualToPhysical);
}

__inline ULONG __stdcall OHCD_PoolGetPhysicalAddress(PVOID VirtualAddress)
{
    return (ULONG)VirtualAddress - OHCD_GlobalPool.VirtualToPhysical;
}

__inline USHORT __stdcall OHCD_PoolGetControlQuota(void)
{
    return OHCD_GlobalPool.ControlQuota;
}

__inline BOOL __stdcall OHCD_PoolDebitControlTDQuota(USHORT Count)
{
    if (OHCD_GlobalPool.ControlQuotaRemaining < Count) {
        return FALSE;
    }
    OHCD_GlobalPool.ControlQuotaRemaining -= Count;
    return TRUE;
}

__inline void __stdcall OHCD_PoolCreditControlTDQuota(USHORT Count)
{
    OHCD_GlobalPool.ControlQuotaRemaining += Count;
}

__inline USHORT __stdcall OHCD_PoolGetBulkQuota(void)
{
    return OHCD_GlobalPool.BulkQuota;
}

__inline BOOL __stdcall OHCD_PoolDebitBulkTDQuota(USHORT Count)
{
    if (OHCD_GlobalPool.BulkQuotaRemaining < Count) {
        return FALSE;
    }
    OHCD_GlobalPool.BulkQuotaRemaining -= Count;
    return TRUE;
}

__inline void __stdcall OHCD_PoolCreditBulkTDQuota(USHORT Count)
{
    OHCD_GlobalPool.BulkQuotaRemaining += Count;
}

__inline ULONG_PTR __stdcall OHCD_IsochPoolAllocateEndpoint(void)
{
    ULONG_PTR endpointMemory = OHCD_GlobalPool.IsochFreeEndpoints;

    if (endpointMemory != 0) {
        OHCD_GlobalPool.IsochFreeEndpoints = *(PULONG_PTR)endpointMemory;
    }
    return endpointMemory;
}

__inline void __stdcall OHCD_IsochPoolFreeEndpoint(ULONG_PTR EndpointMemory)
{
    *(PULONG_PTR)EndpointMemory = OHCD_GlobalPool.IsochFreeEndpoints;
    OHCD_GlobalPool.IsochFreeEndpoints = EndpointMemory;
}

__inline ULONG __stdcall OHCD_IsochPoolGetMaxBuffers(void)
{
    return OHCD_GlobalPool.IsochMaxBuffers;
}
}

/* ---- The controller itself ---- */

/* A node of the tree of interrupt endpoints */
typedef struct _OHCD_INTERRUPT_SCHEDULE_NODE {
    UCHAR RegisterHead;
    UCHAR Pad;
    USHORT Bandwidth;
    USHORT BandwidthChildren;
    USHORT BandwidthParents;
    OHCD_ENDPOINT *EndpointHead;
    OHCD_ENDPOINT *EndpointTail;
} OHCD_INTERRUPT_SCHEDULE_NODE, *POHCD_INTERRUPT_SCHEDULE_NODE;

typedef struct _OHCD_ENDPOINT_SCHEDULE {
    OHCD_INTERRUPT_SCHEDULE_NODE InterruptSchedule[64];
    OHCD_ENDPOINT *ControlHead;
    OHCD_ENDPOINT *BulkHead;
    USHORT BandwidthPeriodic;
    USHORT BandwidthTotal;
} OHCD_ENDPOINT_SCHEDULE, *POHCD_ENDPOINT_SCHEDULE;

typedef struct _OHCD_ROOT_HUB_OBJECT {
    UCHAR NumberOfPorts;
    UCHAR DeviceDetectedBitmap;
    LARGE_INTEGER PowerOnToGoodTime;
    PFNHCD_RESET_COMPLETE ResetComplete;
    PVOID ResetContext;
    KTIMER ResetTimeoutTimer;
    KDPC ResetTimeoutDPC;
} OHCD_ROOT_HUB_OBJECT;

typedef struct _OHCD_DEVICE_EXTENSION {
    OHCI_OPERATIONAL_REGISTERS *OperationalRegisters;
    ULONG OperationalRegistersLength;
    OHCI_HCCA *HCCA;
    OHCD_ENDPOINT_SCHEDULE Schedule;
    ULONG FrameHighPart;
    /* the requests that wait for descriptors */
    URB *ControlUrbHeadP;
    URB *ControlUrbTailP;
    URB *BulkUrbHeadP;
    URB *BulkUrbTailP;
    /* and those that wait for their endpoint to be paused */
    URB *PendingCancels;
    URB *PendingAborts;
    URB *PendingCloses;
    struct {
        ULONG InterruptsSignaled;
        ULONG Frame;
    } IsrDpc_Context;
    KDPC IsrDpc;
    ULONG HostControllerNumber;
    OHCD_ROOT_HUB_OBJECT RootHubObject;
    HAL_SHUTDOWN_REGISTRATION ShutdownRegistration;
} OHCD_DEVICE_EXTENSION, *POHCD_DEVICE_EXTENSION;

extern KINTERRUPT OHCD_InterruptObject[1];

extern "C" {
/* devsys, pool */
ULONG __stdcall OHCD_DevSysCheckHardware(POHCD_DEVICE_EXTENSION DeviceExtension);
void __stdcall OHCD_DevSysTakeControl(POHCD_DEVICE_EXTENSION DeviceExtension);
void __fastcall OHCD_fPoolInit(PHCD_RESOURCE_REQUIREMENTS pResourceRequirements);

/* ohcd */
USBD_STATUS __fastcall OHCD_fOpenEndpoint(POHCD_DEVICE_EXTENSION DeviceExtension, PURB Urb);
USBD_STATUS __fastcall OHCD_fCloseEndpoint(POHCD_DEVICE_EXTENSION DeviceExtension, PURB Urb);
USBD_STATUS __fastcall OHCD_fGetEndpointState(POHCD_DEVICE_EXTENSION DeviceExtension, PURB Urb);
USBD_STATUS __fastcall OHCD_fSetEndpointState(POHCD_DEVICE_EXTENSION DeviceExtension, PURB Urb);
USBD_STATUS __fastcall OHCD_fAbortEndpoint(POHCD_DEVICE_EXTENSION DeviceExtension, PURB Urb);
void __fastcall OHCD_fDequeueControlTransfer(POHCD_DEVICE_EXTENSION DeviceExtension, PURB Urb);
void __fastcall OHCD_fDequeueBulkTransfer(POHCD_DEVICE_EXTENSION DeviceExtension, PURB Urb);
void __fastcall OHCD_fDequeueInterruptTransfer(POHCD_ENDPOINT Endpoint, PURB Urb);
void __fastcall OHCD_fCancelQueuedUrbs(POHCD_DEVICE_EXTENSION DeviceExtension, POHCD_ENDPOINT Endpoint);
void __fastcall OHCD_fPauseEndpoint(POHCD_DEVICE_EXTENSION DeviceExtension, POHCD_ENDPOINT Endpoint);
void __stdcall OHCD_ShutDown(PHAL_SHUTDOWN_REGISTRATION ShutdownRegistration);

/* isr */
BOOLEAN __stdcall OHCD_InterruptService(PKINTERRUPT Interrupt, PVOID ServiceContext);
void __stdcall OHCD_IsrDpc(PKDPC Dpc, PVOID DeviceExtensionPtr, PVOID Bogus1, PVOID Bogus2);
ULONG __fastcall OHCD_Get32BitFrameNumber(POHCD_DEVICE_EXTENSION DeviceExtension);
void __fastcall OHCD_fProcessDoneTD(POHCD_DEVICE_EXTENSION DeviceExtension, POHCD_TRANSFER_DESCRIPTOR TD);
void __fastcall OHCD_fProcessFailedTD(POHCD_DEVICE_EXTENSION DeviceExtension, POHCD_TRANSFER_DESCRIPTOR TD);
void __fastcall OHCD_fCompleteRequest(POHCD_DEVICE_EXTENSION DeviceExtension, POHCD_ENDPOINT Endpoint, PURB Urb);
void __fastcall OHCD_fCreditTDQuota(POHCD_DEVICE_EXTENSION DeviceExtension, POHCD_ENDPOINT Endpoint);
BOOLEAN __fastcall OHCD_fProcessCancelPendingList(POHCD_DEVICE_EXTENSION DeviceExtension, ULONG CurrentFrame);
BOOLEAN __fastcall OHCD_fProcessAbortPendingList(POHCD_DEVICE_EXTENSION DeviceExtension, ULONG CurrentFrame);
BOOLEAN __fastcall OHCD_fProcessClosePendingList(POHCD_DEVICE_EXTENSION DeviceExtension, ULONG CurrentFrame);
void __fastcall OHCD_fCleanEndpointTDs(POHCD_DEVICE_EXTENSION DeviceExtension, POHCD_ENDPOINT Endpoint);

/* schedule */
void __fastcall OHCD_ScheduleInitialize(POHCD_DEVICE_EXTENSION DeviceExtension);
USBD_STATUS __fastcall OHCD_ScheduleAddEndpointPeriodic(POHCD_DEVICE_EXTENSION DeviceExtension, POHCD_ENDPOINT Endpoint);
void __fastcall OHCD_ScheduleRemoveEndpointPeriodic(POHCD_DEVICE_EXTENSION DeviceExtension, POHCD_ENDPOINT Endpoint);
void __fastcall OHCD_ScheduleAddEndpointControlOrBulk(POHCD_DEVICE_EXTENSION DeviceExtension, POHCD_ENDPOINT Endpoint);
void __fastcall OHCD_ScheduleRemoveEndpointControlOrBulk(POHCD_DEVICE_EXTENSION DeviceExtension, POHCD_ENDPOINT Endpoint);
void __fastcall OHCD_HookNewEndpointToChildren(POHCD_DEVICE_EXTENSION DeviceExtension, ULONG PhysicalAddress, UCHAR Index);
ULONG __fastcall OHCD_ReverseBits(ULONG Count, ULONG Value);

/* transfer */
USBD_STATUS __fastcall OHCD_fQueueTransferRequest(POHCD_DEVICE_EXTENSION DeviceExtension, PURB Urb);
USBD_STATUS __fastcall OHCD_fQueueInterruptTransfer(POHCD_DEVICE_EXTENSION DeviceExtension, POHCD_ENDPOINT Endpoint, PURB Urb);
void __fastcall OHCD_fProgramInterruptTransfer(POHCD_DEVICE_EXTENSION DeviceExtension, POHCD_ENDPOINT Endpoint);
USBD_STATUS __fastcall OHCD_fQueueBulkTransfer(POHCD_DEVICE_EXTENSION DeviceExtension, PURB Urb);
void __fastcall OHCD_fProgramBulkTransfer(POHCD_DEVICE_EXTENSION DeviceExtension);
USBD_STATUS __fastcall OHCD_fQueueControlTransfer(POHCD_DEVICE_EXTENSION DeviceExtension, PURB Urb);
void __fastcall OHCD_fProgramControlTransfer(POHCD_DEVICE_EXTENSION DeviceExtension);
USHORT __fastcall OHCD_fGetTDsRequired(PURB Urb, POHCD_ENDPOINT Endpoint);
void __fastcall OHCD_fProgramTransfer(POHCD_DEVICE_EXTENSION DeviceExtension, POHCD_ENDPOINT Endpoint, PURB Urb);
ULONG __fastcall OHCD_fMapTransfer(PVOID *CurrentVa, PULONG BytesRemaining, PULONG BytesMapped);

/* roothub */
void __fastcall OHCD_RootHubInitialize(POHCD_DEVICE_EXTENSION DeviceExtension);
void __fastcall OHCD_RootHubProcessInterrupt(POHCD_DEVICE_EXTENSION DeviceExtension);

/* isoch */
USBD_STATUS __fastcall OHCD_fIsochOpenEndpoint(POHCD_DEVICE_EXTENSION DeviceExtension, PURB Urb);
USBD_STATUS __fastcall OHCD_fIsochCloseEndpoint(POHCD_DEVICE_EXTENSION DeviceExtension, PURB Urb);
void __fastcall OHCD_fIsochCompleteCloseEndpoint(POHCD_DEVICE_EXTENSION DeviceExtension, PURB_CLOSE_ENDPOINT Urb);
USBD_STATUS __fastcall OHCD_fIsochAttachBuffer(POHCD_DEVICE_EXTENSION DeviceExtension, PURB Urb);
USBD_STATUS __fastcall OHCD_fIsochStartTransfer(POHCD_DEVICE_EXTENSION DeviceExtension, PURB Urb);
USBD_STATUS __fastcall OHCD_fIsochStopTransfer(POHCD_DEVICE_EXTENSION DeviceExtension, PURB Urb);
void __fastcall OHCD_fIsochProcessTD(POHCD_DEVICE_EXTENSION DeviceExtension, POHCD_TRANSFER_DESCRIPTOR TransferDescriptor);
}

#endif
