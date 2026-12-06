// CompileFlags: /O1giy /Ob1 /Gz /Gy
/* xapilib disk.c: memory unit disk driver (read, write, verify, drive capacity and
   the I/O completion routines of the mass storage request block). Hand decompiled
   from the 4134 XBE; names, layouts and signatures from the XDK 4361 debug library.
   A write that is not aligned to the media block is done as up to five steps whose
   state lives in the top nibble of DeviceFlags (see MU_DiskWriteBuildPartialRequest):
   read the head block (0x2), write the head (0x3), read the tail block (0x4), write
   the tail (0x5), done (0x6); DeviceFlags bits 0x02000000/0x04000000/0x08000000 say a
   partial head, a partial tail, or a transfer inside one block. Partial writes are
   serialized through MU_DriverExtension.PartialRequestQueue and share the 12 KiB
   WriteBuffer. Compiled with /Ob1: the word ReverseEndian is inlined in the original (the
   dword one is a real function).
   The partial write routines and MU_fDiskVerify reach the request block through an `mrb`
   pointer: stores through it may change the device extension, so its fields are reloaded
   after each store (lea of a field address and reloads through it, flag updates as
   read-modify-write of memory, no loads hoisted above stores). The dword ReverseEndian, IsPowerOf2 and WhichBit are
   __inline functions that /Ob1 left out of line: their callers treat them as calls that
   clobber ecx and edx (the value of a same-unit non-inline callee would be kept in ecx
   across the call), which is what the original's reloads after those calls show. */
#include "segments.h"
#include "mu.h"

// Layout: stand-in (the C library's functions declared by hand in the file)
extern "C" void *__cdecl memset(void *, int, unsigned int);
extern "C" void *__cdecl memcpy(void *, const void *, unsigned int);
#pragma intrinsic(memset, memcpy)


// Address: 0x001C3F38
extern "C" const char tagMU_CORRUPT_SECTOR_PATTERN[] = "951F0EF630DC46d9_CORRUPT_SECTOR";

// Layout: stand-in (the kernel header's list macros copied into the file)
#define RemoveEntryList(Entry) {     LIST_ENTRY *_EX_Blink; LIST_ENTRY *_EX_Flink;     _EX_Flink = (Entry)->Flink; _EX_Blink = (Entry)->Blink;     _EX_Blink->Flink = _EX_Flink; _EX_Flink->Blink = _EX_Blink; }

#define InsertHeadList(ListHead, Entry) {     LIST_ENTRY *_EX_Flink; LIST_ENTRY *_EX_ListHead;     _EX_ListHead = (ListHead); _EX_Flink = _EX_ListHead->Flink;     (Entry)->Flink = _EX_Flink; (Entry)->Blink = _EX_ListHead;     _EX_Flink->Blink = (Entry); _EX_ListHead->Flink = (Entry); }
#define InsertTailList(ListHead, Entry) {     LIST_ENTRY *_EX_Blink; LIST_ENTRY *_EX_ListHead;     _EX_ListHead = (ListHead); _EX_Blink = _EX_ListHead->Blink;     (Entry)->Flink = _EX_ListHead; (Entry)->Blink = _EX_Blink;     _EX_Blink->Flink = (Entry); _EX_ListHead->Blink = (Entry); }

#define IsListEmpty(ListHead) ((ListHead)->Flink == (ListHead))
#define RemoveHeadList(ListHead)     (ListHead)->Flink;    {RemoveEntryList((ListHead)->Flink)}

// Address: 0x001BEB15
// Status: matching
// Symbol: ?ReverseEndian@@YGKK@Z
__inline ULONG __stdcall ReverseEndian(ULONG Data)
{
    ULONG RetData;

    ((PUCHAR)&RetData)[0] = ((PUCHAR)&Data)[3];
    ((PUCHAR)&RetData)[1] = ((PUCHAR)&Data)[2];
    ((PUCHAR)&RetData)[2] = ((PUCHAR)&Data)[1];
    ((PUCHAR)&RetData)[3] = ((PUCHAR)&Data)[0];
    return RetData;
}

__inline USHORT ReverseEndian(USHORT Data)
{
    USHORT RetData;

    ((PUCHAR)&RetData)[0] = ((PUCHAR)&Data)[1];
    ((PUCHAR)&RetData)[1] = ((PUCHAR)&Data)[0];
    return RetData;
}

// Address: 0x001BEB35
// Status: matching
LONG __stdcall MU_InternalIo(DEVICE_OBJECT *DeviceObject, IRP *Irp)
{
    PMU_DEVICE_EXTENSION deviceExtension = (PMU_DEVICE_EXTENSION)DeviceObject->DeviceExtension;
    NTSTATUS status = STATUS_PENDING;
    KIRQL oldIrql;

    oldIrql = KeRaiseIrqlToDpcLevel();
    if (TEST_FLAG(deviceExtension->DeviceFlags, DF_PENDING_REMOVE | DF_REMOVED)) {
        status = STATUS_DEVICE_NOT_CONNECTED;
        Irp->IoStatus.Status = status;
        MU_COMPLETE_REQUEST(deviceExtension, Irp, IO_NO_INCREMENT);
    } else {
        IoMarkIrpPending(Irp);
        IoStartPacket(DeviceObject, Irp, NULL);
    }
    KeLowerIrql(oldIrql);
    return status;
}

// Address: 0x001BEB8F
// Status: matching
void __stdcall MU_DiskIoComplete(MU_DEVICE_EXTENSION *DeviceExtension, LONG Status)
{
    DeviceExtension->PendingIrp->IoStatus.Status = Status;
    if (NT_ERROR(Status)) {
        DeviceExtension->PendingIrp->IoStatus.Information = 0;
    } else {
        DeviceExtension->PendingIrp->IoStatus.Information = DeviceExtension->Mrb.TransferLength;
    }
    MU_COMPLETE_REQUEST(DeviceExtension, DeviceExtension->PendingIrp, IO_NO_INCREMENT);
    IoStartNextPacket(DeviceExtension->DeviceObject);
}

// Address: 0x001BEBCF
// Status: matching
void __stdcall MU_DiskWriteStartNextPartialRequest(void)
{
    PIRP irp;
    PMU_DEVICE_EXTENSION deviceExtension;

    if (!IsListEmpty(&MU_DriverExtension.PartialRequestQueue)) {
        irp = CONTAINING_RECORD(MU_DriverExtension.PartialRequestQueue.Flink, IRP, Tail.ListEntry);
        deviceExtension = (PMU_DEVICE_EXTENSION)IoGetCurrentIrpStackLocation(irp)->DeviceObject->DeviceExtension;
        deviceExtension->Mrb.CompletionRoutine(deviceExtension, STATUS_SUCCESS);
    }
}

// Address: 0x001BEBEB
// Status: matching
void __fastcall MU_fMarkWriteBufferCorrupt(MU_REQUEST_BLOCK *Mrb)
{
    ULONG offset;

    for (offset = 0; offset < Mrb->TransferLength; offset += PAGE_SIZE) {
        RtlCopyMemory(Mrb->DataBuffer + offset, tagMU_CORRUPT_SECTOR_PATTERN, sizeof(tagMU_CORRUPT_SECTOR_PATTERN));
    }
}

// Address: 0x001BEC12
// Status: matching
__inline int __stdcall IsPowerOf2(ULONG data)
{
    return data > 1 && (data & (data - 1)) == 0;
}

// Address: 0x001BEC2C
// Status: matching
__inline UCHAR __stdcall WhichBit(ULONG data)
{
    UCHAR bit;
    ULONG mask;

    for (bit = 0, mask = 1; bit < 32; bit++, mask <<= 1) {
        if (data & mask) {
            break;
        }
    }
    return bit;
}

// Address: 0x001BEC42
// Status: matching
// bytesPerLogicalBlock is a ULONG holding the swapped word: the 64-bit product is the
// widening 'mul ecx' of the original (a USHORT goes through _allmul).
void __stdcall MU_DiskReadCapacityCompletion(MU_DEVICE_EXTENSION *DeviceExtension, LONG Status)
{
    READ_CAPACITY_DATA *readCapacityBuffer = (READ_CAPACITY_DATA *)DeviceExtension->Mrb.DataBuffer;
    PIO_STACK_LOCATION irpStack = IoGetCurrentIrpStackLocation(DeviceExtension->PendingIrp);
    PIRP irp = DeviceExtension->PendingIrp;
    ULONG bytesPerLogicalBlock;
    ULONG mediaBlockSize;
    ULONG logicalBlockCount;
    ULONGLONG totalCapacity;

    if (NT_ERROR(Status)) {
        irp->IoStatus.Information = 0;
        DeviceExtension->PendingIrp->IoStatus.Status = Status;
    } else {
        bytesPerLogicalBlock = ReverseEndian((USHORT)readCapacityBuffer->BytesPerLogicalBlock);
        mediaBlockSize = ReverseEndian((USHORT)readCapacityBuffer->LogicalBlocksPerMediaBlock) * bytesPerLogicalBlock;
        logicalBlockCount = ReverseEndian(readCapacityBuffer->LogicalBlockAddress) + 1;
        totalCapacity = (ULONGLONG)logicalBlockCount * bytesPerLogicalBlock;
        if (mediaBlockSize == 0) {
            mediaBlockSize = 0x2000;
        }
        if (IsPowerOf2(bytesPerLogicalBlock) && bytesPerLogicalBlock <= PAGE_SIZE && mediaBlockSize <= 0x4000
            && BYTE_OFFSET(mediaBlockSize) == 0 && logicalBlockCount != 0 && totalCapacity >= mediaBlockSize
            && totalCapacity <= 0x100000000) {
            DeviceExtension->PartitionLength.QuadPart = totalCapacity;
            DeviceExtension->MediaBlockSize = mediaBlockSize;
            DeviceExtension->LogicalBlockShift = WhichBit(bytesPerLogicalBlock);
            DeviceExtension->DiskGeometry.MediaType = FixedMedia;
            DeviceExtension->DiskGeometry.Cylinders.QuadPart = totalCapacity / mediaBlockSize;
            DeviceExtension->DiskGeometry.TracksPerCylinder = 1;
            DeviceExtension->DiskGeometry.SectorsPerTrack = mediaBlockSize / PAGE_SIZE;
            DeviceExtension->DiskGeometry.BytesPerSector = PAGE_SIZE;
            switch (irpStack->Parameters.DeviceIoControl.IoControlCode) {
            case IOCTL_DISK_GET_DRIVE_GEOMETRY:
                RtlCopyMemory(irp->UserBuffer, &DeviceExtension->DiskGeometry, sizeof(DISK_GEOMETRY));
                DeviceExtension->PendingIrp->IoStatus.Information = sizeof(DISK_GEOMETRY);
                DeviceExtension->PendingIrp->IoStatus.Status = STATUS_SUCCESS;
                break;
            case IOCTL_DISK_GET_PARTITION_INFO: {
                PPARTITION_INFORMATION partitionInformation = (PPARTITION_INFORMATION)irp->UserBuffer;

                RtlZeroMemory(partitionInformation, sizeof(PARTITION_INFORMATION));
                partitionInformation->PartitionLength = DeviceExtension->PartitionLength;
                partitionInformation->RecognizedPartition = TRUE;
                DeviceExtension->PendingIrp->IoStatus.Information = sizeof(PARTITION_INFORMATION);
                DeviceExtension->PendingIrp->IoStatus.Status = STATUS_SUCCESS;
                break;
            }
            }
        } else {
            irp->IoStatus.Information = 0;
            DeviceExtension->PendingIrp->IoStatus.Status = STATUS_UNRECOGNIZED_MEDIA;
        }
    }
    ExFreePool(readCapacityBuffer);
    MU_COMPLETE_REQUEST(DeviceExtension, DeviceExtension->PendingIrp, IO_NO_INCREMENT);
    IoStartNextPacket(DeviceExtension->DeviceObject);
}

// Address: 0x001BEE28
// Status: matching
// Handles IOCTL_DISK_VERIFY. The opcode is stored twice, at entry and after the clear of
// the CDB: the original has both stores.
void __fastcall MU_fDiskVerify(PMU_DEVICE_EXTENSION DeviceExtension, PIRP Irp)
{
    PIO_STACK_LOCATION irpStack = IoGetCurrentIrpStackLocation(Irp);
    PVERIFY_INFORMATION verifyInfo = (PVERIFY_INFORMATION)irpStack->Parameters.DeviceIoControl.InputBuffer;
    PMU_REQUEST_BLOCK    mrb = &DeviceExtension->Mrb;
    ULONG         logicalBlockOffset;
    USHORT        logicalBlockCount;

    //
    // Verify sectors
    //
    mrb->Cbw.Cdb.CDB10.OperationCode = SCSIOP_VERIFY;

    //
    // Convert byte offset to logical block offset.
    //
    logicalBlockOffset = (ULONG)(verifyInfo->StartingOffset.QuadPart >> DeviceExtension->LogicalBlockShift);

    //
    // Convert ULONG byte count to USHORT sector count.
    //
    logicalBlockCount = (USHORT)(verifyInfo->Length >> DeviceExtension->LogicalBlockShift);

    //
    // Fill out the mrb
    //
    mrb->DataBuffer = NULL;
    mrb->TransferLength = 0;
    mrb->CompletionRoutine = MU_DiskIoComplete;
    mrb->TimeOutValue = MRB_CALC_VERIFY_TIMEOUT(verifyInfo->Length);
    mrb->Retries = MRB_MAXIMUM_RETRIES;
    mrb->Flags = MRB_FLAGS_NO_DATA_TRANSFER;

    //
    //  Fill out the CDB
    //
    RtlZeroMemory(&mrb->Cbw.Cdb, sizeof(CDB));
    mrb->Cbw.Cdb.CDB10.OperationCode = SCSIOP_VERIFY;

    //
    // Move little endian values into CDB in big endian format.
    //
    mrb->Cbw.Cdb.CDB10.LogicalBlock = ReverseEndian(logicalBlockOffset);
    mrb->Cbw.Cdb.CDB10.TransferBlocks = ReverseEndian(logicalBlockCount);

    //
    //  Submit the MRB
    //
    MU_fStartMrb(DeviceExtension);
    return;
}

// Address: 0x001BEEA9
// Status: matching
// A page that starts with the corrupt-sector pattern is reported as STATUS_DATA_ERROR
// (when the read itself succeeded) and replaced with "FAIL" in its first 32 bytes;
// read-only pages are made writable around the store. The first pattern dword is checked
// as a character constant and the rest in a do/while; the "FAIL" fill counts
// the same i back down. The constant comes first in the protection test: the usual
// operand order gives 'and al, 6' where the original has 'and eax, 6'.
void __stdcall MU_DiskReadComplete(MU_DEVICE_EXTENSION *DeviceExtension, LONG Status)
{
    UCHAR *buffer = DeviceExtension->Mrb.DataBuffer;
    UCHAR *bufferEnd = buffer + DeviceExtension->Mrb.TransferLength;
    ULONG protect;
    ULONG savedProtect;
    ULONG i;

    for (; buffer < bufferEnd; buffer += PAGE_SIZE) {
        i = 0;
        if (*(PULONG)buffer == 'F159') {
            do {
                i++;
            } while (i != sizeof(tagMU_CORRUPT_SECTOR_PATTERN) / sizeof(ULONG) && ((PULONG)buffer)[i] == ((PULONG)tagMU_CORRUPT_SECTOR_PATTERN)[i]);
            if (i == sizeof(tagMU_CORRUPT_SECTOR_PATTERN) / sizeof(ULONG)) {
                protect = MmQueryAddressProtect(buffer);
                savedProtect = 0xFFFFFFFF;
                if (NT_SUCCESS(Status)) {
                    Status = STATUS_DATA_ERROR;
                }
                if (PAGE_READONLY == (protect & (PAGE_READONLY | PAGE_READWRITE))) {
                    savedProtect = (protect & ~PAGE_READONLY) | PAGE_READWRITE;
                    MmSetAddressProtect(buffer, sizeof(tagMU_CORRUPT_SECTOR_PATTERN), savedProtect);
                }
                while (i != 0) {
                    i--;
                    ((PULONG)buffer)[i] = 'LIAF';
                }
                if (savedProtect != 0xFFFFFFFF) {
                    MmSetAddressProtect(buffer, sizeof(tagMU_CORRUPT_SECTOR_PATTERN), protect);
                }
            }
        }
    }
    MU_DiskIoComplete(DeviceExtension, Status);
}

// Address: 0x001BEF77
// Status: matching
// Completion routine of each step of a partial write: read the head block, write it with the
// user's data, read the tail block, write it, complete the request.
void __stdcall MU_DiskWriteBuildPartialRequest(PMU_DEVICE_EXTENSION DeviceExtension, NTSTATUS Status)
{
        PIRP irp = DeviceExtension->PendingIrp;
        PIO_STACK_LOCATION irpStack = IoGetCurrentIrpStackLocation(irp);
        ULONG  byteOffset;
        ULONG  writeState = DeviceExtension->DeviceFlags&MU_WRITE_STATE_BITS;

        //
        //  Move to the next step, skipping the portions the write does not have.
        //
        if(NT_SUCCESS(Status))
        {
            writeState += MU_WRITE_STATE_INCREMENT;
            if(MU_WRITE_STATE_INITIAL_READ == writeState)
            {
                if(!TEST_FLAG(DeviceExtension->DeviceFlags, MU_WRITE_HAS_INITIAL_PORTION))
                {
                    writeState = MU_WRITE_STATE_FINAL_READ;
                }
            }
            if(MU_WRITE_STATE_FINAL_READ == writeState)
            {
                if(!TEST_FLAG(DeviceExtension->DeviceFlags, MU_WRITE_HAS_FINAL_PORTION))
                {
                    writeState = MU_WRITE_STATE_DONE;
                }
            }
        } else
        {
            //
            //  A block that cannot be read is written anyway, marked as corrupt.
            //
            if(
                ( (MU_WRITE_STATE_INITIAL_READ == writeState)
                  ||(MU_WRITE_STATE_FINAL_READ == writeState) ) &&
                (STATUS_DATA_ERROR == Status)
            )
            {
                MU_fMarkWriteBufferCorrupt(&DeviceExtension->Mrb);
                Status = STATUS_SUCCESS;
                writeState += MU_WRITE_STATE_INCREMENT;
            } else
            {
                writeState = MU_WRITE_STATE_DONE;
            }
        }

        CLEAR_FLAG(DeviceExtension->DeviceFlags,MU_WRITE_STATE_BITS);
        SET_FLAG(DeviceExtension->DeviceFlags,writeState);

        PMU_REQUEST_BLOCK mrb = &DeviceExtension->Mrb;
        switch(writeState)
        {
          case MU_WRITE_STATE_INITIAL_READ:
            mrb->DataBuffer = MU_DriverExtension.WriteBuffer;
            mrb->TransferLength = DeviceExtension->MediaBlockSize - DeviceExtension->InitialWriteByteCount;
            mrb->Flags = MRB_FLAGS_DATA_IN;
            mrb->Cbw.Cdb.CDB10.OperationCode = SCSIOP_READ;
            byteOffset = irpStack->Parameters.Read.ByteOffset.LowPart-mrb->TransferLength;
            break;
          case MU_WRITE_STATE_INITIAL_WRITE:
            mrb->Flags = MRB_FLAGS_DATA_OUT | MRB_FLAGS_SPLIT_WRITE;
            mrb->UserStartOffset = mrb->TransferLength;  //the UserStartOffset is the length we just read.
            mrb->UserEndOffset = DeviceExtension->MediaBlockSize; //The UserEndOffset is the end of the block
            mrb->DataBuffer = (PUCHAR)irpStack->Parameters.Read.BufferOffset;
            mrb->TransferLength = DeviceExtension->MediaBlockSize;
            mrb->Cbw.Cdb.CDB10.OperationCode = SCSIOP_WRITE;
            byteOffset = irpStack->Parameters.Read.ByteOffset.LowPart-mrb->UserStartOffset;
            break;
          case MU_WRITE_STATE_FINAL_READ:
            mrb->DataBuffer = MU_DriverExtension.WriteBuffer;
            mrb->TransferLength = DeviceExtension->MediaBlockSize - DeviceExtension->FinalWriteByteCount;
            mrb->Flags = MRB_FLAGS_DATA_IN;
            mrb->Cbw.Cdb.CDB10.OperationCode = SCSIOP_READ;
            byteOffset = irpStack->Parameters.Read.ByteOffset.LowPart +
                         irpStack->Parameters.Read.Length;
            break;
          case MU_WRITE_STATE_FINAL_WRITE:
            mrb->Flags = MRB_FLAGS_DATA_OUT | MRB_FLAGS_SPLIT_WRITE;
            mrb->UserStartOffset = 0;  //The UserStartOffset is the beginning of the write.
            mrb->UserEndOffset = DeviceExtension->FinalWriteByteCount; //The UserEndOffset is the size of the user data
            mrb->Cbw.Cdb.CDB10.OperationCode = SCSIOP_WRITE;
            mrb->DataBuffer = (PUCHAR) (irpStack->Parameters.Read.BufferOffset +
                                        irpStack->Parameters.Read.Length -
                                        DeviceExtension->FinalWriteByteCount);
            mrb->TransferLength = DeviceExtension->MediaBlockSize;
            byteOffset = irpStack->Parameters.Read.ByteOffset.LowPart +
                         irpStack->Parameters.Read.Length -
                         DeviceExtension->FinalWriteByteCount;
            break;
          case MU_WRITE_STATE_DONE:
            CLEAR_FLAG(DeviceExtension->DeviceFlags, MU_WRITE_STATE_BITS);
            RemoveHeadList(&MU_DriverExtension.PartialRequestQueue);
            irp->IoStatus.Information = irpStack->Parameters.Read.Length;
            irp->IoStatus.Status = Status;
            MU_COMPLETE_REQUEST(DeviceExtension, irp, IO_NO_INCREMENT);
            MU_DiskWriteStartNextPartialRequest();
            IoStartNextPacket(DeviceExtension->DeviceObject);
            return;
          default:
            return; //To avoid a compiler warning, without extra code.
        }

        //
        // Move little endian values into CDB in big endian format, and go.
        //
        mrb->Cbw.Cdb.CDB10.LogicalBlock = ReverseEndian(byteOffset >> DeviceExtension->LogicalBlockShift);
        mrb->Cbw.Cdb.CDB10.TransferBlocks = ReverseEndian((USHORT)(mrb->TransferLength >> DeviceExtension->LogicalBlockShift));
        MU_fStartMrb(DeviceExtension);
        return;
}

// Address: 0x001BF15D
// Status: matching
// Completion routine of each step of a write inside one media block: read the head of the
// block, read its tail behind the head in WriteBuffer, write the merged block, complete.
void __stdcall MU_DiskWriteBuildMiddlePartialRequest(PMU_DEVICE_EXTENSION DeviceExtension, NTSTATUS Status)
{
        PIRP irp = DeviceExtension->PendingIrp;
        PIO_STACK_LOCATION irpStack = IoGetCurrentIrpStackLocation(irp);
        ULONG  byteOffset;
        ULONG  writeState = DeviceExtension->DeviceFlags&MU_WRITE_STATE_BITS;

        if(NT_SUCCESS(Status))
        {
            writeState += MU_WRITE_STATE_INCREMENT;
        } else
        {
            if(
                ( (MU_WRITE_STATE_MIDDLE_READ_BEFORE == writeState)
                  ||(MU_WRITE_STATE_MIDDLE_READ_AFTER == writeState) ) &&
                (STATUS_DATA_ERROR == Status)
            )
            {
                MU_fMarkWriteBufferCorrupt(&DeviceExtension->Mrb);
                Status = STATUS_SUCCESS;
                writeState += MU_WRITE_STATE_INCREMENT;
            } else
            {
                writeState = MU_WRITE_STATE_MIDDLE_DONE;
            }
        }

        CLEAR_FLAG(DeviceExtension->DeviceFlags,MU_WRITE_STATE_BITS);
        SET_FLAG(DeviceExtension->DeviceFlags,writeState);

        PMU_REQUEST_BLOCK mrb = &DeviceExtension->Mrb;
        switch(writeState)
        {
          case MU_WRITE_STATE_MIDDLE_READ_BEFORE:
            mrb->Flags = MRB_FLAGS_DATA_IN;
            mrb->Cbw.Cdb.CDB10.OperationCode = SCSIOP_READ;
            mrb->DataBuffer = MU_DriverExtension.WriteBuffer;
            mrb->TransferLength = DeviceExtension->MediaBlockSize - DeviceExtension->InitialWriteByteCount;
            byteOffset = irpStack->Parameters.Write.ByteOffset.LowPart - mrb->TransferLength;
            break;
          case MU_WRITE_STATE_MIDDLE_READ_AFTER:
            mrb->DataBuffer = MU_DriverExtension.WriteBuffer + mrb->TransferLength;
            mrb->TransferLength = DeviceExtension->FinalWriteByteCount;
            byteOffset = irpStack->Parameters.Write.ByteOffset.LowPart + irpStack->Parameters.Write.Length;
            break;
          case MU_WRITE_STATE_MIDDLE_WRITE:
            mrb->Cbw.Cdb.CDB10.OperationCode = SCSIOP_WRITE;
            mrb->Flags = MRB_FLAGS_DATA_OUT | MRB_FLAGS_SPLIT_WRITE;
            mrb->UserStartOffset = DeviceExtension->MediaBlockSize - DeviceExtension->InitialWriteByteCount;
            mrb->UserEndOffset = DeviceExtension->MediaBlockSize - DeviceExtension->FinalWriteByteCount;
            mrb->DataBuffer = (PUCHAR)irpStack->Parameters.Write.BufferOffset;
            mrb->TransferLength = DeviceExtension->MediaBlockSize;
            byteOffset = irpStack->Parameters.Write.ByteOffset.LowPart - mrb->UserStartOffset;
            break;
          case MU_WRITE_STATE_MIDDLE_DONE:
            CLEAR_FLAG(DeviceExtension->DeviceFlags, MU_WRITE_STATE_BITS);
            RemoveHeadList(&MU_DriverExtension.PartialRequestQueue);
            irp->IoStatus.Information = irpStack->Parameters.Write.Length;
            irp->IoStatus.Status = Status;
            MU_COMPLETE_REQUEST(DeviceExtension, irp, IO_NO_INCREMENT);
            MU_DiskWriteStartNextPartialRequest();
            IoStartNextPacket(DeviceExtension->DeviceObject);
            return;
          default:
            return;
        }

        mrb->Cbw.Cdb.CDB10.LogicalBlock = ReverseEndian(byteOffset >> DeviceExtension->LogicalBlockShift);
        mrb->Cbw.Cdb.CDB10.TransferBlocks = ReverseEndian((USHORT)(mrb->TransferLength >> DeviceExtension->LogicalBlockShift));
        MU_fStartMrb(DeviceExtension);
        return;
}

// Address: 0x001BF2D8
// Status: matching
NTSTATUS __fastcall MU_fDiskReadDriveCapacity(PMU_DEVICE_EXTENSION DeviceExtension, PIRP Irp)
{
    PMU_REQUEST_BLOCK mrb = &DeviceExtension->Mrb;
    PREAD_CAPACITY_DATA readCapacityBuffer = (PREAD_CAPACITY_DATA)ExAllocatePool(sizeof(READ_CAPACITY_DATA));

    if (readCapacityBuffer == NULL) {
        DeviceExtension->PendingIrp->IoStatus.Information = 0;
        return STATUS_INSUFFICIENT_RESOURCES;
    }
    mrb->DataBuffer = (PUCHAR)readCapacityBuffer;
    mrb->TransferLength = sizeof(READ_CAPACITY_DATA);
    mrb->CompletionRoutine = MU_DiskReadCapacityCompletion;
    mrb->TimeOutValue = MRB_READ_CAPACITY_TIMEOUT;
    mrb->Retries = MRB_MAXIMUM_RETRIES;
    mrb->Flags = MRB_FLAGS_DATA_IN;
    RtlZeroMemory(&mrb->Cbw.Cdb, sizeof(CDB));
    mrb->Cbw.Cdb.CDB10.OperationCode = SCSIOP_READ_CAPACITY;
    MU_fStartMrb(DeviceExtension);
    return STATUS_PENDING;
}

// Address: 0x001BF330
// Status: matching
// Begins the writes of partial media blocks. They share one write buffer, so they are
// serialized across all memory units: the request starts at once or is queued.
void __stdcall MU_DiskStartPartialWrite(PMU_DEVICE_EXTENSION DeviceExtension, NTSTATUS Status)
{
    PIRP irp = DeviceExtension->PendingIrp;

    CLEAR_FLAG(DeviceExtension->DeviceFlags,MU_WRITE_STATE_BITS);

    //
    //  The contiguous portion failed: the whole write did.
    //
    if(NT_ERROR(Status))
    {
       irp->IoStatus.Status = Status;
       irp->IoStatus.Information = 0;
       MU_COMPLETE_REQUEST(DeviceExtension, irp, IO_NO_INCREMENT);
       IoStartNextPacket(DeviceExtension->DeviceObject);
       return;
    }

    //
    //  Set up what every step of the partial write has in common.
    //
    PMU_REQUEST_BLOCK mrb = &DeviceExtension->Mrb;
    RtlZeroMemory(&mrb->Cbw.Cdb, sizeof(CDB));
    mrb->TimeOutValue = MRB_STANDARD_TIMEOUT;
    mrb->Retries = MRB_MAXIMUM_RETRIES;
    if(TEST_FLAG(DeviceExtension->DeviceFlags,MU_WRITE_HAS_MIDDLE_PORTION))
    {
        mrb->CompletionRoutine = MU_DiskWriteBuildMiddlePartialRequest;
        SET_FLAG(DeviceExtension->DeviceFlags,MU_WRITE_STATE_MIDDLE_START);
    } else
    {
        mrb->CompletionRoutine = MU_DiskWriteBuildPartialRequest;
        SET_FLAG(DeviceExtension->DeviceFlags,MU_WRITE_STATE_START);
    }

    //
    //  Partial writes share one buffer, so they queue up: the head of the
    //  queue is the one in progress.
    //
    if (IsListEmpty(&MU_DriverExtension.PartialRequestQueue))
    {
        InsertHeadList(&MU_DriverExtension.PartialRequestQueue,
                       &irp->Tail.ListEntry);
        mrb->CompletionRoutine(DeviceExtension, STATUS_SUCCESS);
        return;
    } else {
        InsertTailList(&MU_DriverExtension.PartialRequestQueue, &irp->Tail.ListEntry);
    }
}

// Address: 0x001BF3D2
// Status: matching
// Called by MU_StartIo for IRP_MJ_DEVICE_CONTROL: drive geometry and partition information from what the
// read capacity cached (read first when it is not there yet), and verify.
void __stdcall MU_fDiskDeviceControl(PMU_DEVICE_EXTENSION DeviceExtension, PIRP Irp)
{
    NTSTATUS               status;
    PDISK_GEOMETRY         diskGeometry;
    PPARTITION_INFORMATION partitionInformation;
    PIO_STACK_LOCATION     irpStack = IoGetCurrentIrpStackLocation(Irp);

    status = STATUS_PENDING;

    switch (irpStack->Parameters.DeviceIoControl.IoControlCode)
    {
      case IOCTL_DISK_GET_DRIVE_GEOMETRY:

        diskGeometry = (PDISK_GEOMETRY)Irp->UserBuffer;

        //
        //  Answer from the cached geometry once the capacity has been read.
        //
        if (DeviceExtension->PartitionLength.QuadPart == 0)
        {
            status = MU_fDiskReadDriveCapacity(DeviceExtension,Irp);
        } else
        {
            RtlCopyMemory(diskGeometry, &DeviceExtension->DiskGeometry,
                          sizeof(DISK_GEOMETRY));
            status = STATUS_SUCCESS;
            Irp->IoStatus.Information = sizeof(DISK_GEOMETRY);
        }
        break;

      case IOCTL_DISK_GET_PARTITION_INFO:

        partitionInformation = (PPARTITION_INFORMATION)Irp->UserBuffer;
        RtlZeroMemory(partitionInformation, sizeof(PARTITION_INFORMATION));

        if (DeviceExtension->PartitionLength.QuadPart == 0) {
            status = MU_fDiskReadDriveCapacity(DeviceExtension,Irp);
        } else
        {
            partitionInformation->PartitionLength = DeviceExtension->PartitionLength;
            partitionInformation->RecognizedPartition = TRUE;
            status = STATUS_SUCCESS;
            Irp->IoStatus.Information = sizeof(PARTITION_INFORMATION);
        }
        break;

      case IOCTL_DISK_VERIFY:
        MU_fDiskVerify(DeviceExtension, Irp);
        break;

      default:
        Irp->IoStatus.Information = 0;
        status = STATUS_INVALID_DEVICE_REQUEST;
        break;
    }

    //
    //  Complete the request here unless an MRB was started for it.
    //
    if(status != STATUS_PENDING)
    {
        Irp->IoStatus.Status = status;
        MU_COMPLETE_REQUEST(DeviceExtension, Irp, IO_NO_INCREMENT);
        IoStartNextPacket(DeviceExtension->DeviceObject);
    }
    return;
}

// Address: 0x001BF4A2
// Status: matching
void __fastcall MU_fDiskReadWrite(PMU_DEVICE_EXTENSION DeviceExtension, PIRP Irp)
{
    PIO_STACK_LOCATION irpStack = IoGetCurrentIrpStackLocation(Irp);
    ULONG byteOffset = irpStack->Parameters.Write.ByteOffset.LowPart;
    ULONG transferLength = irpStack->Parameters.Write.Length;
    PUCHAR virtualAddress = NULL;
    ULONG blockSize;
    ULONG remainder;
    ULONG initial;

    if (BYTE_OFFSET(byteOffset) == 0 && BYTE_OFFSET(transferLength) == 0
        && (LONGLONG)(irpStack->Parameters.Write.ByteOffset.QuadPart + transferLength) <= DeviceExtension->PartitionLength.QuadPart) {
        if (transferLength == 0) {
            Irp->IoStatus.Status = STATUS_SUCCESS;
        } else {
            if (irpStack->Flags & SL_FSCACHE_REQUEST) {
                virtualAddress = (PUCHAR)irpStack->Parameters.Write.BufferOffset;
            } else {
                virtualAddress = (PUCHAR)Irp->UserBuffer + irpStack->Parameters.Write.BufferOffset;
            }
            irpStack->Parameters.Write.BufferOffset = (ULONG)virtualAddress;
        }
    } else {
        Irp->IoStatus.Status = STATUS_INVALID_PARAMETER;
    }
    if (virtualAddress == NULL) {
        Irp->IoStatus.Information = 0;
        MU_COMPLETE_REQUEST(DeviceExtension, Irp, IO_NO_INCREMENT);
        IoStartNextPacket(DeviceExtension->DeviceObject);
        return;
    }
    RtlZeroMemory(&DeviceExtension->Mrb.Cbw.Cdb, sizeof(CDB));
    if (irpStack->MajorFunction == IRP_MJ_WRITE) {
        blockSize = DeviceExtension->MediaBlockSize;
        remainder = byteOffset % blockSize;
        CLEAR_FLAG(DeviceExtension->DeviceFlags, MU_WRITE_HAS_INITIAL_PORTION | MU_WRITE_HAS_FINAL_PORTION | MU_WRITE_HAS_MIDDLE_PORTION);
        if (remainder != 0) {
            initial = blockSize - remainder;
            DeviceExtension->InitialWriteByteCount = initial;
            if (initial > transferLength) {
                SET_FLAG(DeviceExtension->DeviceFlags, MU_WRITE_HAS_MIDDLE_PORTION);
                DeviceExtension->FinalWriteByteCount = initial - transferLength;
                MU_DiskStartPartialWrite(DeviceExtension, STATUS_SUCCESS);
                return;
            }
            byteOffset += initial;
            virtualAddress += initial;
            transferLength -= initial;
            SET_FLAG(DeviceExtension->DeviceFlags, MU_WRITE_HAS_INITIAL_PORTION);
        }
        remainder = transferLength % blockSize;
        if (remainder != 0) {
            transferLength -= remainder;
            SET_FLAG(DeviceExtension->DeviceFlags, MU_WRITE_HAS_FINAL_PORTION);
            DeviceExtension->FinalWriteByteCount = remainder;
        }
        if (transferLength == 0) {
            MU_DiskStartPartialWrite(DeviceExtension, STATUS_SUCCESS);
            return;
        }
        if (TEST_FLAG(DeviceExtension->DeviceFlags, MU_WRITE_HAS_INITIAL_PORTION | MU_WRITE_HAS_FINAL_PORTION | MU_WRITE_HAS_MIDDLE_PORTION)) {
            DeviceExtension->Mrb.CompletionRoutine = MU_DiskStartPartialWrite;
        } else {
            DeviceExtension->Mrb.CompletionRoutine = MU_DiskIoComplete;
        }
        DeviceExtension->Mrb.Flags = MRB_FLAGS_DATA_OUT;
        DeviceExtension->Mrb.Cbw.Cdb.CDB10.OperationCode = SCSIOP_WRITE;
    } else {
        DeviceExtension->Mrb.CompletionRoutine = MU_DiskReadComplete;
        DeviceExtension->Mrb.Flags = MRB_FLAGS_DATA_IN;
        DeviceExtension->Mrb.Cbw.Cdb.CDB10.OperationCode = SCSIOP_READ;
    }
    DeviceExtension->Mrb.DataBuffer = virtualAddress;
    DeviceExtension->Mrb.TransferLength = transferLength;
    DeviceExtension->Mrb.TimeOutValue = MRB_STANDARD_TIMEOUT;
    DeviceExtension->Mrb.Retries = MRB_MAXIMUM_RETRIES;
    DeviceExtension->Mrb.Cbw.Cdb.CDB10.LogicalBlock = ReverseEndian(byteOffset >> DeviceExtension->LogicalBlockShift);
    DeviceExtension->Mrb.Cbw.Cdb.CDB10.TransferBlocks = ReverseEndian((USHORT)(transferLength >> DeviceExtension->LogicalBlockShift));
    MU_fStartMrb(DeviceExtension);
}

// Address: 0x001BF632
// Status: matching
void __stdcall MU_StartIo(DEVICE_OBJECT *DeviceObject, IRP *Irp)
{
    PMU_DEVICE_EXTENSION deviceExtension = (PMU_DEVICE_EXTENSION)DeviceObject->DeviceExtension;
    PIO_STACK_LOCATION irpStack = IoGetCurrentIrpStackLocation(Irp);

    if (HalIsResetOrShutdownPending()) {
        Irp->IoStatus.Status = STATUS_REQUEST_ABORTED;
        MU_COMPLETE_REQUEST(deviceExtension, Irp, IO_NO_INCREMENT);
        IoStartNextPacket(DeviceObject);
        return;
    }
    irpStack->DeviceObject = DeviceObject;
    deviceExtension->PendingIrp = Irp;
    switch (irpStack->MajorFunction) {
    case IRP_MJ_WRITE:
        IoMarkIrpMustComplete(Irp);
    case IRP_MJ_READ:
        MU_fDiskReadWrite(deviceExtension, Irp);
        break;
    case IRP_MJ_DEVICE_CONTROL:
        MU_fDiskDeviceControl(deviceExtension, Irp);
        break;
    }
}
