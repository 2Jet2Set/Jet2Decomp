/* The memory unit's driver: a USB mass storage device that takes SCSI commands over the
   bulk-only transport, and the device object that the file system sees of it. The names
   of the structures and their members are those of the XDK 4361's debug library. */
#ifndef JSRF_MU_H
#define JSRF_MU_H
#include "usbd.h"

typedef struct _MU_DEVICE_EXTENSION MU_DEVICE_EXTENSION, *PMU_DEVICE_EXTENSION;

/* ---- SCSI ---- */

#define SCSIOP_READ_CAPACITY            0x25
#define SCSIOP_READ                     0x28
#define SCSIOP_WRITE                    0x2A
#define SCSIOP_VERIFY                   0x2F

/* The answer to SCSIOP_READ_CAPACITY, high byte first. A memory unit tells the size of its
   media blocks where a disk has the upper half of the block length. */
typedef struct _READ_CAPACITY_DATA {
    ULONG LogicalBlockAddress;
    USHORT LogicalBlocksPerMediaBlock;
    USHORT BytesPerLogicalBlock;
} READ_CAPACITY_DATA, *PREAD_CAPACITY_DATA;

#pragma pack(push, 1)
/* A command, of which the driver uses the ten byte form; its numbers are high byte first. */
typedef union _CDB {
    struct _CDB10 {
        UCHAR OperationCode;
        UCHAR RelativeAddress : 1;
        UCHAR Reserved1 : 2;
        UCHAR ForceUnitAccess : 1;
        UCHAR DisablePageOut : 1;
        UCHAR LogicalUnitNumber : 3;
        union {
            struct {
                UCHAR LogicalBlockByte0;
                UCHAR LogicalBlockByte1;
                UCHAR LogicalBlockByte2;
                UCHAR LogicalBlockByte3;
            };
            ULONG LogicalBlock;
        };
        UCHAR Reserved2;
        union {
            struct {
                UCHAR TransferBlocksMsb;
                UCHAR TransferBlocksLsb;
            };
            USHORT TransferBlocks;
        };
        UCHAR Control;
    } CDB10, *PCDB10;
    ULONG AsUlong[4];
    UCHAR AsByte[16];
} CDB, *PCDB;

/* ---- The bulk-only transport: a command goes out in one wrapper, its status comes back in the other ---- */

typedef struct _CBW {
    ULONG dCBWSignature;
    ULONG dCBWTag;
    ULONG dCBWDataTransferLength;
    UCHAR bCBWFlags;
    UCHAR bCBWLUN;
    UCHAR bCDBLength;
    union {
        UCHAR CBWCDB[16];
        CDB Cdb;
    };
} CBW, *PCBW;

typedef struct _CSW {
    ULONG dCSWSignature;
    ULONG dCSWTag;
    ULONG dCSWDataResidue;
    UCHAR bCSWStatus;
} CSW;
#pragma pack(pop)

/* ---- The driver ---- */

/* One for each slot of each port */
typedef struct _MU_INSTANCE {
    IUsbDevice *Device;
    UCHAR InterfaceNumber;
    UCHAR BulkInEndpointAddress;
    UCHAR BulkOutEndpointAddress;
    UCHAR AddRemoveCount;
    MU_DEVICE_EXTENSION *DeviceExtension;
} MU_INSTANCE;

#define MU_MAXIMUM_PORTS                4
#define MU_SLOTS_PER_PORT               2
#define MU_MAXIMUM_UNITS                (MU_MAXIMUM_PORTS * MU_SLOTS_PER_PORT)
/* The packets of its bulk endpoints; a unit with others is not taken */
#define MU_BULK_PACKET_SIZE             64

typedef VOID (__stdcall *PFMU_IO_COMPLETION)(PMU_DEVICE_EXTENSION DeviceExtension, NTSTATUS Status);

/* One command with its data and its status */
typedef struct _MU_REQUEST_BLOCK {
    UCHAR *DataBuffer;
    ULONG TransferLength;
    PFMU_IO_COMPLETION CompletionRoutine;
    USHORT TimeOutValue;                /* of the status, in units of MRB_TEN_MILLISECONDS */
    UCHAR Retries;
    UCHAR Flags;
    /* of a partial write: where in the media block the caller's bytes lie */
    ULONG UserStartOffset;
    ULONG UserEndOffset;
    CBW Cbw;
    CSW Csw;
    union {
        LONG FailedStatus;
        ULONG BytesSubmitted;
    };
    KTIMER Timer;
    KDPC TimeoutDpcObject;
} MU_REQUEST_BLOCK, *PMU_REQUEST_BLOCK;

/* Flags */
#define MRB_FLAGS_NO_DATA               0x00
#define MRB_FLAGS_DATA_IN               0x01
#define MRB_FLAGS_DATA_OUT              0x02
#define MRB_FLAGS_UNSPECIFIED_DIRECTION (MRB_FLAGS_DATA_IN | MRB_FLAGS_DATA_OUT)
/* a media block of which only a part is the caller's; the rest is in the driver's WriteBuffer */
#define MRB_FLAGS_PARTIAL_WRITE         0x04

#define MRB_RETRIES                     2

/* How long each stage may take, in units of ten milliseconds */
#define MRB_TEN_MILLISECONDS            (-100000)
#define MRB_COMMAND_TIMEOUT             8
#define MRB_DATA_TIMEOUT                15
#define MRB_STATUS_TIMEOUT              8
#define MRB_CAPACITY_TIMEOUT            10
#define MRB_RESET_TIMEOUT               10
/* a second for every 64 KB */
#define MRB_VERIFY_TIMEOUT(Length)      ((USHORT)(100 * ((Length) >> 16)))

struct _MU_DEVICE_EXTENSION {
    DEVICE_OBJECT *DeviceObject;
    ULONG DeviceObjectNumber;
    union {
        MU_INSTANCE *MuInstance;
        MU_DEVICE_EXTENSION *NextFree;
    };
    ULONG DeviceFlags;
    IRP *PendingIrp;
    ULONG IrpCount;
    /* the parts of a write that do not fill their media block */
    ULONG InitialWriteByteCount;
    ULONG FinalWriteByteCount;
    PVOID BulkInEndpointHandle;
    PVOID BulkOutEndpointHandle;
    MU_REQUEST_BLOCK Mrb;
    URB Urb;
    URB_BULK_OR_INTERRUPT_TRANSFER BulkUrbSecondary;
    URB_CLOSE_ENDPOINT CloseEndpointUrb;
    KEVENT CloseEvent;
    DISK_GEOMETRY DiskGeometry;
    ULONG LogicalBlockShift;
    ULONG Pad15C;
    LARGE_INTEGER PartitionLength;
    ULONG MediaBlockSize;
    ULONG Pad16C;
};

/* DeviceFlags: the closing of the device object, and the removal of the unit */
#define DF_PENDING_CLOSE                0x00000001
#define DF_PENDING_REMOVE               0x00000002
#define DF_REMOVED                      0x00000004
/* what a request has outstanding */
#define DF_MRB_TIMER_RUNNING            0x00000100
#define DF_PRIMARY_URB_PENDING          0x00000200
#define DF_SECONDARY_URB_PENDING        0x00000400
#define DF_ANY_URB_PENDING              (DF_PRIMARY_URB_PENDING | DF_SECONDARY_URB_PENDING)
/* one of its two transfers failed, and the other is being canceled */
#define DF_ERROR_PENDING                0x00000800
/* The reset after an error, by what was sent last: the bulk-in endpoint's halt is cleared, then
   the bulk-out endpoint's, then the class's reset goes out */
#define DF_RESET_STEP1                  0x00001000
#define DF_RESET_STEP2                  0x00002000
#define DF_RESET_STEP3                  0x00004000
#define DF_RESET_STEPS                  (DF_RESET_STEP1 | DF_RESET_STEP2 | DF_RESET_STEP3)
/* the endpoints that are open, and that they are being closed */
#define DF_DEFAULT_ENDPOINT_OPEN        0x00010000
#define DF_BULK_IN_ENDPOINT_OPEN        0x00020000
#define DF_BULK_OUT_ENDPOINT_OPEN       0x00040000
#define DF_CLOSING_ENDPOINTS            0x00080000
/* The parts of a write that do not fill their media block; the middle one lies inside a single
   block and touches neither of its ends */
#define MU_WRITE_HAS_INITIAL_PORTION    0x02000000
#define MU_WRITE_HAS_FINAL_PORTION      0x04000000
#define MU_WRITE_HAS_MIDDLE_PORTION     0x08000000
#define MU_WRITE_HAS_ANY_PORTION        (MU_WRITE_HAS_INITIAL_PORTION | MU_WRITE_HAS_FINAL_PORTION | \
                                         MU_WRITE_HAS_MIDDLE_PORTION)

/* The top four bits of DeviceFlags are the step that such a write is at, which it counts up. */
#define MU_WRITE_STATE_BITS             0xF0000000
#define MU_WRITE_STATE_INCREMENT        0x10000000
#define MU_WRITE_STATE_START            0x10000000
#define MU_WRITE_STATE_INITIAL_READ     0x20000000
#define MU_WRITE_STATE_INITIAL_WRITE    0x30000000
#define MU_WRITE_STATE_FINAL_READ       0x40000000
#define MU_WRITE_STATE_FINAL_WRITE      0x50000000
#define MU_WRITE_STATE_DONE             0x60000000
/* the steps of a middle portion, after the same start */
#define MU_WRITE_STATE_MIDDLE_READ_BEFORE   0x20000000
#define MU_WRITE_STATE_MIDDLE_READ_AFTER    0x30000000
#define MU_WRITE_STATE_MIDDLE_WRITE         0x40000000
#define MU_WRITE_STATE_MIDDLE_DONE          0x50000000

#define SET_FLAG(Flags, Bit)            ((Flags) |= (Bit))
#define CLEAR_FLAG(Flags, Bit)          ((Flags) &= ~(Bit))
#define TEST_FLAG(Flags, Bit)           ((Flags) & (Bit))

typedef struct {
    MU_DEVICE_EXTENSION *DeviceObjectFreeList;
    /* the writes that need WriteBuffer, the one that has it first */
    LIST_ENTRY PartialRequestQueue;
    UCHAR WriteBuffer[12288];
    MU_INSTANCE *Nodes;
} MU_DRIVER_EXTENSION;
extern MU_DRIVER_EXTENSION MU_DriverExtension;

void __fastcall MU_fStartMrb(MU_DEVICE_EXTENSION *DeviceExtension);
MU_DEVICE_EXTENSION *__stdcall MU_AcquireDeviceObject(void);
void __stdcall MU_ReleaseDeviceObject(MU_DEVICE_EXTENSION *DeviceExtension);
void __stdcall MU_MrbTimeout(KDPC *Dpc, PVOID DeferredContext, PVOID SystemArgument1, PVOID SystemArgument2);
void __stdcall MU_CloseEndpointCompletion(URB *Urb, PVOID Context);
void __fastcall MU_fCloseEndpoints(MU_DEVICE_EXTENSION *DeviceExtension);
void __stdcall MU_StartIo(PDEVICE_OBJECT DeviceObject, PIRP Irp);
NTSTATUS __stdcall MU_InternalIo(PDEVICE_OBJECT DeviceObject, PIRP Irp);
extern "C" void __stdcall MU_CloseDeviceObject(ULONG Port, ULONG Slot);
extern "C" NTSTATUS __stdcall MU_CreateDeviceObject(ULONG Port, ULONG Slot, PSTRING DeviceName);

/* The number of the lowest bit that is set. */
template <class T> UCHAR WhichBit(T data)
{
    UCHAR bit;
    T mask;

    for (bit = 0, mask = 1; bit < sizeof(T) * 8; bit++, mask <<= 1) {
        if (data & mask) {
            break;
        }
    }
    return bit;
}

template <class T> BOOL IsPowerOf2(T data)
{
    return data > 1 && (data & (data - 1)) == 0;
}

/* From the processor's order of bytes to SCSI's, and back */
__inline ULONG __stdcall ReverseEndian(ULONG Data)
{
    ULONG RetData;

    ((PUCHAR)&RetData)[0] = ((PUCHAR)&Data)[3];
    ((PUCHAR)&RetData)[1] = ((PUCHAR)&Data)[2];
    ((PUCHAR)&RetData)[2] = ((PUCHAR)&Data)[1];
    ((PUCHAR)&RetData)[3] = ((PUCHAR)&Data)[0];
    return RetData;
}

__inline USHORT __stdcall ReverseEndian(USHORT Data)
{
    USHORT RetData;

    ((PUCHAR)&RetData)[0] = ((PUCHAR)&Data)[1];
    ((PUCHAR)&RetData)[1] = ((PUCHAR)&Data)[0];
    return RetData;
}

/* The device extensions that no unit has are in a list. */
__inline MU_DEVICE_EXTENSION *__stdcall MU_AcquireDeviceObject(void)
{
    MU_DEVICE_EXTENSION *deviceExtension = MU_DriverExtension.DeviceObjectFreeList;

    if (deviceExtension != NULL) {
        MU_DriverExtension.DeviceObjectFreeList = deviceExtension->NextFree;
        deviceExtension->DeviceFlags = 0;
        deviceExtension->NextFree = NULL;
    }
    return deviceExtension;
}

__inline void __stdcall MU_ReleaseDeviceObject(MU_DEVICE_EXTENSION *DeviceExtension)
{
    /* the first four members stay */
    memset(&DeviceExtension->PendingIrp, 0, sizeof(MU_DEVICE_EXTENSION) - FIELD_OFFSET(MU_DEVICE_EXTENSION, PendingIrp));
    DeviceExtension->DeviceFlags = DF_REMOVED;
    DeviceExtension->NextFree = MU_DriverExtension.DeviceObjectFreeList;
    MU_DriverExtension.DeviceObjectFreeList = DeviceExtension;
}

#endif
