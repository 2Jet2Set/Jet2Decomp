// CompileFlags: /O1giy /Gz /Gy
/* The disk side of the memory unit driver: the file system's reads, writes,
   verifies and device controls become SCSI commands in memory unit request
   blocks. The media is written a whole media block at a time, so a write that
   does not begin or end on one reads the block, puts the caller's bytes into it
   and writes it back. */
#include "segments.h"
#include "mu.h"

/* Every memory unit has sectors of one page. */
#define MU_SECTOR_SIZE                  PAGE_SIZE
/* Assumed of a unit that does not report its media block size. */
#define MU_DEFAULT_MEDIA_BLOCK_SIZE     0x2000
#define MU_MAXIMUM_MEDIA_BLOCK_SIZE     0x4000
#define MU_MAXIMUM_PARTITION_LENGTH     0x100000000ui64

/* A sector whose write was lost begins with the marker; the reader is told of a
   data error and finds this over the marker. */
#define MU_CORRUPT_SECTOR_FILL          'LIAF'
#define MU_CORRUPT_SECTOR_PATTERN_LONGS (sizeof(tagMU_CORRUPT_SECTOR_PATTERN) / sizeof(ULONG))

NTSTATUS __fastcall MU_fDiskReadDriveCapacity(PMU_DEVICE_EXTENSION DeviceExtension, PIRP Irp);
void __stdcall MU_DiskReadCapacityCompletion(MU_DEVICE_EXTENSION *DeviceExtension, LONG Status);
void __fastcall MU_fDiskVerify(PMU_DEVICE_EXTENSION DeviceExtension, PIRP Irp);
void __stdcall MU_fDiskDeviceControl(PMU_DEVICE_EXTENSION DeviceExtension, PIRP Irp);
void __stdcall MU_DiskReadComplete(MU_DEVICE_EXTENSION *DeviceExtension, LONG Status);
void __stdcall MU_DiskIoComplete(MU_DEVICE_EXTENSION *DeviceExtension, LONG Status);
void __fastcall MU_fDiskReadWrite(PMU_DEVICE_EXTENSION DeviceExtension, PIRP Irp);
void __stdcall MU_DiskStartPartialWrite(PMU_DEVICE_EXTENSION DeviceExtension, NTSTATUS Status);
void __stdcall MU_DiskWriteBuildPartialRequest(PMU_DEVICE_EXTENSION DeviceExtension, NTSTATUS Status);
void __stdcall MU_DiskWriteBuildMiddlePartialRequest(PMU_DEVICE_EXTENSION DeviceExtension, NTSTATUS Status);
void __stdcall MU_DiskWriteStartNextPartialRequest(void);
void __fastcall MU_fMarkWriteBufferCorrupt(MU_REQUEST_BLOCK *Mrb);

// Address: 0x001C3F38
extern "C" const char tagMU_CORRUPT_SECTOR_PATTERN[] = "951F0EF630DC46d9_CORRUPT_SECTOR";

// Address: 0x001BEB15
// Status: matching
// Symbol: ?ReverseEndian@@YGKK@Z
/* mu.h's inline function, which the compiler emits here for the calls below */

// Address: 0x001BEC12
// Status: matching
// Symbol: ?IsPowerOf2@@YGHK@Z
/* mu.h's inline function, which the compiler emits here for the calls below */

// Address: 0x001BEC2C
// Status: matching
// Symbol: ?WhichBit@@YGEK@Z
/* mu.h's inline function, which the compiler emits here for the calls below */

// Address: 0x001BEB35
// Status: matching
LONG __stdcall MU_InternalIo(DEVICE_OBJECT *DeviceObject, IRP *Irp)
{
	PMU_DEVICE_EXTENSION deviceExtension = (PMU_DEVICE_EXTENSION)DeviceObject->DeviceExtension;
	NTSTATUS status = STATUS_PENDING;
	KIRQL oldIrql = KeRaiseIrqlToDpcLevel();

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

/* Requests are served one at a time, those of a write that is split too. */
// Address: 0x001BF632
// Status: matching
void __stdcall MU_StartIo(DEVICE_OBJECT *DeviceObject, IRP *Irp)
{
	PMU_DEVICE_EXTENSION deviceExtension = (PMU_DEVICE_EXTENSION)DeviceObject->DeviceExtension;
	PIO_STACK_LOCATION irpSp = IoGetCurrentIrpStackLocation(Irp);

	if (HalIsResetOrShutdownPending()) {
		Irp->IoStatus.Status = STATUS_REQUEST_ABORTED;
		MU_COMPLETE_REQUEST(deviceExtension, Irp, IO_NO_INCREMENT);
		IoStartNextPacket(DeviceObject);
		return;
	}

	irpSp->DeviceObject = DeviceObject;
	deviceExtension->PendingIrp = Irp;
	switch (irpSp->MajorFunction) {
	case IRP_MJ_WRITE:
		/* a write is carried through even if the console is being reset */
		IoMarkIrpMustComplete(Irp);
		/* fall through */
	case IRP_MJ_READ:
		MU_fDiskReadWrite(deviceExtension, Irp);
		break;

	case IRP_MJ_DEVICE_CONTROL:
		MU_fDiskDeviceControl(deviceExtension, Irp);
		break;
	}
}

// Address: 0x001BF3D2
// Status: matching
void __stdcall MU_fDiskDeviceControl(PMU_DEVICE_EXTENSION DeviceExtension, PIRP Irp)
{
	PIO_STACK_LOCATION irpSp = IoGetCurrentIrpStackLocation(Irp);
	PDISK_GEOMETRY diskGeometry;
	PPARTITION_INFORMATION partitionInformation;
	NTSTATUS status;

	switch (irpSp->Parameters.DeviceIoControl.IoControlCode) {
	case IOCTL_DISK_GET_DRIVE_GEOMETRY:
		diskGeometry = (PDISK_GEOMETRY)Irp->UserBuffer;
		if (DeviceExtension->PartitionLength.QuadPart == 0) {
			status = MU_fDiskReadDriveCapacity(DeviceExtension, Irp);
		} else {
			RtlCopyMemory(diskGeometry, &DeviceExtension->DiskGeometry, sizeof(DISK_GEOMETRY));
			status = STATUS_SUCCESS;
			Irp->IoStatus.Information = sizeof(DISK_GEOMETRY);
		}
		break;

	case IOCTL_DISK_VERIFY:
		MU_fDiskVerify(DeviceExtension, Irp);
		return;

	case IOCTL_DISK_GET_PARTITION_INFO:
		partitionInformation = (PPARTITION_INFORMATION)Irp->UserBuffer;
		RtlZeroMemory(partitionInformation, sizeof(PARTITION_INFORMATION));
		if (DeviceExtension->PartitionLength.QuadPart == 0) {
			status = MU_fDiskReadDriveCapacity(DeviceExtension, Irp);
		} else {
			partitionInformation->PartitionLength = DeviceExtension->PartitionLength;
			partitionInformation->RecognizedPartition = TRUE;
			Irp->IoStatus.Information = sizeof(PARTITION_INFORMATION);
			status = STATUS_SUCCESS;
		}
		break;

	default:
		Irp->IoStatus.Information = 0;
		status = STATUS_INVALID_DEVICE_REQUEST;
		break;
	}

	if (status != STATUS_PENDING) {
		Irp->IoStatus.Status = status;
		MU_COMPLETE_REQUEST(DeviceExtension, Irp, IO_NO_INCREMENT);
		IoStartNextPacket(DeviceExtension->DeviceObject);
	}
}

/* The geometry is read from the unit when it is first asked for. */
// Address: 0x001BF2D8
// Status: matching
NTSTATUS __fastcall MU_fDiskReadDriveCapacity(PMU_DEVICE_EXTENSION DeviceExtension, PIRP Irp)
{
	PREAD_CAPACITY_DATA readCapacityData = (PREAD_CAPACITY_DATA)ExAllocatePool(sizeof(READ_CAPACITY_DATA));

	if (readCapacityData == NULL) {
		DeviceExtension->PendingIrp->IoStatus.Information = 0;
		return STATUS_INSUFFICIENT_RESOURCES;
	}

	DeviceExtension->Mrb.DataBuffer = (UCHAR *)readCapacityData;
	DeviceExtension->Mrb.TransferLength = sizeof(READ_CAPACITY_DATA);
	DeviceExtension->Mrb.CompletionRoutine = MU_DiskReadCapacityCompletion;
	DeviceExtension->Mrb.TimeOutValue = MRB_READ_CAPACITY_TIMEOUT;
	DeviceExtension->Mrb.Retries = MRB_MAXIMUM_RETRIES;
	DeviceExtension->Mrb.Flags = MRB_FLAGS_DATA_IN;
	RtlZeroMemory(&DeviceExtension->Mrb.Cbw.Cdb, sizeof(CDB));
	DeviceExtension->Mrb.Cbw.Cdb.CDB10.OperationCode = SCSIOP_READ_CAPACITY;
	MU_fStartMrb(DeviceExtension);
	return STATUS_PENDING;
}

// Address: 0x001BEC42
// Status: matching
void __stdcall MU_DiskReadCapacityCompletion(MU_DEVICE_EXTENSION *DeviceExtension, LONG Status)
{
	PREAD_CAPACITY_DATA readCapacityData = (PREAD_CAPACITY_DATA)DeviceExtension->Mrb.DataBuffer;
	PIRP irp = DeviceExtension->PendingIrp;
	PIO_STACK_LOCATION irpSp = IoGetCurrentIrpStackLocation(irp);

	if (NT_ERROR(Status)) {
		irp->IoStatus.Information = 0;
		DeviceExtension->PendingIrp->IoStatus.Status = Status;
	} else {
		ULONG bytesPerBlock = ReverseEndian(readCapacityData->BytesPerLogicalBlock);
		USHORT blocksPerMediaBlock = ReverseEndian(readCapacityData->LogicalBlocksPerMediaBlock);
		ULONG mediaBlockSize = bytesPerBlock * blocksPerMediaBlock;
		ULONG blockCount = ReverseEndian(readCapacityData->LogicalBlockAddress) + 1;
		ULONGLONG partitionLength = UInt32x32To64(blockCount, bytesPerBlock);

		if (mediaBlockSize == 0) {
			mediaBlockSize = MU_DEFAULT_MEDIA_BLOCK_SIZE;
		}
		if (IsPowerOf2(bytesPerBlock) && bytesPerBlock <= MU_SECTOR_SIZE &&
			mediaBlockSize <= MU_MAXIMUM_MEDIA_BLOCK_SIZE && !(mediaBlockSize & (MU_SECTOR_SIZE - 1)) &&
			blockCount != 0 && partitionLength >= mediaBlockSize && partitionLength <= MU_MAXIMUM_PARTITION_LENGTH) {
			DeviceExtension->PartitionLength.QuadPart = partitionLength;
			DeviceExtension->MediaBlockSize = mediaBlockSize;
			DeviceExtension->LogicalBlockShift = WhichBit(bytesPerBlock);
			DeviceExtension->DiskGeometry.MediaType = FixedMedia;
			DeviceExtension->DiskGeometry.Cylinders.QuadPart = partitionLength / mediaBlockSize;
			DeviceExtension->DiskGeometry.TracksPerCylinder = 1;
			DeviceExtension->DiskGeometry.SectorsPerTrack = mediaBlockSize / MU_SECTOR_SIZE;
			DeviceExtension->DiskGeometry.BytesPerSector = MU_SECTOR_SIZE;

			switch (irpSp->Parameters.DeviceIoControl.IoControlCode) {
			case IOCTL_DISK_GET_DRIVE_GEOMETRY:
				*(PDISK_GEOMETRY)irp->UserBuffer = DeviceExtension->DiskGeometry;
				DeviceExtension->PendingIrp->IoStatus.Information = sizeof(DISK_GEOMETRY);
				DeviceExtension->PendingIrp->IoStatus.Status = STATUS_SUCCESS;
				break;

			case IOCTL_DISK_GET_PARTITION_INFO:
				{
					PPARTITION_INFORMATION partitionInformation = (PPARTITION_INFORMATION)irp->UserBuffer;

					RtlZeroMemory(partitionInformation, sizeof(PARTITION_INFORMATION));
					partitionInformation->PartitionLength = DeviceExtension->PartitionLength;
					partitionInformation->RecognizedPartition = TRUE;
					DeviceExtension->PendingIrp->IoStatus.Information = sizeof(PARTITION_INFORMATION);
					DeviceExtension->PendingIrp->IoStatus.Status = STATUS_SUCCESS;
				}
				break;
			}
		} else {
			irp->IoStatus.Information = 0;
			DeviceExtension->PendingIrp->IoStatus.Status = STATUS_UNRECOGNIZED_VOLUME;
		}
	}

	ExFreePool(readCapacityData);
	MU_COMPLETE_REQUEST(DeviceExtension, DeviceExtension->PendingIrp, IO_NO_INCREMENT);
	IoStartNextPacket(DeviceExtension->DeviceObject);
}

// Address: 0x001BEE28
// Status: matching
void __fastcall MU_fDiskVerify(PMU_DEVICE_EXTENSION DeviceExtension, PIRP Irp)
{
	PIO_STACK_LOCATION irpSp = IoGetCurrentIrpStackLocation(Irp);
	PVERIFY_INFORMATION verifyInformation = (PVERIFY_INFORMATION)irpSp->Parameters.DeviceIoControl.InputBuffer;
	ULONG logicalBlock;
	ULONG transferBlocks;
	PMU_REQUEST_BLOCK mrb = &DeviceExtension->Mrb;

	mrb->Cbw.Cdb.CDB10.OperationCode = SCSIOP_VERIFY;
	logicalBlock = (ULONG)(verifyInformation->StartingOffset.QuadPart >> DeviceExtension->LogicalBlockShift);
	transferBlocks = verifyInformation->Length >> DeviceExtension->LogicalBlockShift;

	mrb->DataBuffer = NULL;
	mrb->TransferLength = 0;
	mrb->CompletionRoutine = MU_DiskIoComplete;
	mrb->TimeOutValue = MRB_CALC_VERIFY_TIMEOUT(verifyInformation->Length);
	mrb->Flags = MRB_FLAGS_NO_DATA_TRANSFER;
	mrb->Retries = MRB_MAXIMUM_RETRIES;
	RtlZeroMemory(&mrb->Cbw.Cdb, sizeof(CDB));
	mrb->Cbw.Cdb.CDB10.OperationCode = SCSIOP_VERIFY;
	mrb->Cbw.Cdb.CDB10.LogicalBlock = ReverseEndian(logicalBlock);
	mrb->Cbw.Cdb.CDB10.TransferBlocks = ReverseEndian((USHORT)transferBlocks);
	MU_fStartMrb(DeviceExtension);
}

// Address: 0x001BEEA9
// Status: matching
void __stdcall MU_DiskReadComplete(MU_DEVICE_EXTENSION *DeviceExtension, LONG Status)
{
	UCHAR *sector = DeviceExtension->Mrb.DataBuffer;
	UCHAR *end = sector + DeviceExtension->Mrb.TransferLength;

	for (; sector < end; sector += MU_SECTOR_SIZE) {
		ULONG i;

		i = 0;
		while (((PULONG)sector)[i] == ((const ULONG *)tagMU_CORRUPT_SECTOR_PATTERN)[i]) {
			if (++i == MU_CORRUPT_SECTOR_PATTERN_LONGS) {
				break;
			}
		}
		if (i == MU_CORRUPT_SECTOR_PATTERN_LONGS) {
			ULONG protect = MmQueryAddressProtect(sector);
			ULONG writeProtect = (ULONG)-1;

			if (NT_SUCCESS(Status)) {
				Status = STATUS_DATA_ERROR;
			}
			/* a buffer that can only be read is opened for the fill */
			if (PAGE_READONLY == (protect & (PAGE_READONLY | PAGE_READWRITE))) {
				writeProtect = (protect & ~PAGE_READONLY) | PAGE_READWRITE;
				MmSetAddressProtect(sector, sizeof(tagMU_CORRUPT_SECTOR_PATTERN), writeProtect);
			}
			do {
				((PULONG)sector)[--i] = MU_CORRUPT_SECTOR_FILL;
			} while (i != 0);
			if (writeProtect != (ULONG)-1) {
				MmSetAddressProtect(sector, sizeof(tagMU_CORRUPT_SECTOR_PATTERN), protect);
			}
		}
	}
	MU_DiskIoComplete(DeviceExtension, Status);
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

/* A write is cut at the media block boundaries: the whole blocks in the middle go
   out first, then the partial blocks at either end are read and written back. */
// Address: 0x001BF4A2
// Status: matching
void __fastcall MU_fDiskReadWrite(PMU_DEVICE_EXTENSION DeviceExtension, PIRP Irp)
{
	PIO_STACK_LOCATION irpSp = IoGetCurrentIrpStackLocation(Irp);
	ULONG byteOffset = irpSp->Parameters.Read.ByteOffset.LowPart;
	ULONG length = irpSp->Parameters.Read.Length;
	UCHAR *buffer = NULL;

	if (!(byteOffset & (MU_SECTOR_SIZE - 1)) && !(length & (MU_SECTOR_SIZE - 1)) &&
		irpSp->Parameters.Read.ByteOffset.QuadPart + length <= DeviceExtension->PartitionLength.QuadPart) {
		if (length == 0) {
			Irp->IoStatus.Status = STATUS_SUCCESS;
		} else {
			if (irpSp->Flags & SL_FSCACHE_REQUEST) {
				buffer = (UCHAR *)irpSp->Parameters.Read.CacheBuffer;
			} else {
				buffer = (UCHAR *)Irp->UserBuffer + irpSp->Parameters.Read.BufferOffset;
			}
			irpSp->Parameters.Read.CacheBuffer = buffer;
		}
	} else {
		Irp->IoStatus.Status = STATUS_INVALID_PARAMETER;
	}

	if (buffer == NULL) {
		Irp->IoStatus.Information = 0;
		MU_COMPLETE_REQUEST(DeviceExtension, Irp, IO_NO_INCREMENT);
		IoStartNextPacket(DeviceExtension->DeviceObject);
		return;
	}

	RtlZeroMemory(&DeviceExtension->Mrb.Cbw.Cdb, sizeof(CDB));
	if (irpSp->MajorFunction == IRP_MJ_WRITE) {
		ULONG mediaBlockSize = DeviceExtension->MediaBlockSize;
		ULONG remainder = byteOffset % mediaBlockSize;

		CLEAR_FLAG(DeviceExtension->DeviceFlags, MU_WRITE_HAS_INITIAL_PORTION | MU_WRITE_HAS_FINAL_PORTION | MU_WRITE_HAS_MIDDLE_PORTION);
		if (remainder != 0) {
			ULONG initialByteCount = mediaBlockSize - remainder;

			DeviceExtension->InitialWriteByteCount = initialByteCount;
			if (initialByteCount > length) {
				/* the whole write lies inside one media block */
				SET_FLAG(DeviceExtension->DeviceFlags, MU_WRITE_HAS_MIDDLE_PORTION);
				DeviceExtension->FinalWriteByteCount = initialByteCount - length;
				MU_DiskStartPartialWrite(DeviceExtension, STATUS_SUCCESS);
				return;
			}
			byteOffset += initialByteCount;
			buffer += initialByteCount;
			length -= initialByteCount;
			SET_FLAG(DeviceExtension->DeviceFlags, MU_WRITE_HAS_INITIAL_PORTION);
		}
		remainder = length % mediaBlockSize;
		if (remainder != 0) {
			length -= remainder;
			SET_FLAG(DeviceExtension->DeviceFlags, MU_WRITE_HAS_FINAL_PORTION);
			DeviceExtension->FinalWriteByteCount = remainder;
		}
		if (length == 0) {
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

	DeviceExtension->Mrb.DataBuffer = buffer;
	DeviceExtension->Mrb.TransferLength = length;
	DeviceExtension->Mrb.TimeOutValue = MRB_STANDARD_TIMEOUT;
	DeviceExtension->Mrb.Retries = MRB_MAXIMUM_RETRIES;
	DeviceExtension->Mrb.Cbw.Cdb.CDB10.LogicalBlock = ReverseEndian(byteOffset >> DeviceExtension->LogicalBlockShift);
	DeviceExtension->Mrb.Cbw.Cdb.CDB10.TransferBlocks = ReverseEndian((USHORT)(length >> DeviceExtension->LogicalBlockShift));
	MU_fStartMrb(DeviceExtension);
}

/* The partial portions go through the driver's write buffer, so the request joins
   a queue for it and starts when it is at the head. */
// Address: 0x001BF330
// Status: matching
void __stdcall MU_DiskStartPartialWrite(PMU_DEVICE_EXTENSION DeviceExtension, NTSTATUS Status)
{
	PIRP irp;
	PMU_REQUEST_BLOCK mrb;

	CLEAR_FLAG(DeviceExtension->DeviceFlags, MU_WRITE_STATE_BITS);
	irp = DeviceExtension->PendingIrp;
	if (NT_ERROR(Status)) {
		irp->IoStatus.Information = 0;
		irp->IoStatus.Status = Status;
		MU_COMPLETE_REQUEST(DeviceExtension, irp, IO_NO_INCREMENT);
		IoStartNextPacket(DeviceExtension->DeviceObject);
		return;
	}

	mrb = &DeviceExtension->Mrb;
	RtlZeroMemory(&mrb->Cbw.Cdb, sizeof(CDB));
	mrb->TimeOutValue = MRB_STANDARD_TIMEOUT;
	mrb->Retries = MRB_MAXIMUM_RETRIES;
	if (TEST_FLAG(DeviceExtension->DeviceFlags, MU_WRITE_HAS_MIDDLE_PORTION)) {
		mrb->CompletionRoutine = MU_DiskWriteBuildMiddlePartialRequest;
	} else {
		mrb->CompletionRoutine = MU_DiskWriteBuildPartialRequest;
	}
	SET_FLAG(DeviceExtension->DeviceFlags, MU_WRITE_STATE_START);

	/* The write buffer serves one request at a time: the others wait here. */
	if (IsListEmpty(&MU_DriverExtension.PartialRequestQueue)) {
		InsertHeadList(&MU_DriverExtension.PartialRequestQueue, &irp->Tail.Overlay.ListEntry);
		mrb->CompletionRoutine(DeviceExtension, STATUS_SUCCESS);
	} else {
		InsertTailList(&MU_DriverExtension.PartialRequestQueue, &irp->Tail.Overlay.ListEntry);
	}
}

/* One step of the initial and the final portion of a write. */
// Address: 0x001BEF77
// Status: matching
void __stdcall MU_DiskWriteBuildPartialRequest(PMU_DEVICE_EXTENSION DeviceExtension, NTSTATUS Status)
{
	ULONG state = DeviceExtension->DeviceFlags & MU_WRITE_STATE_BITS;
	PIRP irp = DeviceExtension->PendingIrp;
	PIO_STACK_LOCATION irpSp = IoGetCurrentIrpStackLocation(irp);
	PMU_REQUEST_BLOCK mrb;
	ULONG byteOffset;

	if (NT_SUCCESS(Status)) {
		state += MU_WRITE_STATE_INCREMENT;
		if (state == MU_WRITE_STATE_INITIAL_READ && !TEST_FLAG(DeviceExtension->DeviceFlags, MU_WRITE_HAS_INITIAL_PORTION)) {
			state = MU_WRITE_STATE_FINAL_READ;
		}
		if (state == MU_WRITE_STATE_FINAL_READ && !TEST_FLAG(DeviceExtension->DeviceFlags, MU_WRITE_HAS_FINAL_PORTION)) {
			state = MU_WRITE_STATE_DONE;
		}
	} else if ((state == MU_WRITE_STATE_INITIAL_READ || state == MU_WRITE_STATE_FINAL_READ) && Status == STATUS_DATA_ERROR) {
		/* what could not be read is marked, and written back with the marks */
		MU_fMarkWriteBufferCorrupt(&DeviceExtension->Mrb);
		Status = STATUS_SUCCESS;
		state += MU_WRITE_STATE_INCREMENT;
	} else {
		state = MU_WRITE_STATE_DONE;
	}
	DeviceExtension->DeviceFlags = (DeviceExtension->DeviceFlags & ~MU_WRITE_STATE_BITS) | state;

	mrb = &DeviceExtension->Mrb;
	switch (state) {
	case MU_WRITE_STATE_INITIAL_READ:
		mrb->DataBuffer = MU_DriverExtension.WriteBuffer;
		mrb->TransferLength = DeviceExtension->MediaBlockSize - DeviceExtension->InitialWriteByteCount;
		mrb->Flags = MRB_FLAGS_DATA_IN;
		mrb->Cbw.Cdb.CDB10.OperationCode = SCSIOP_READ;
		byteOffset = irpSp->Parameters.Write.ByteOffset.LowPart - mrb->TransferLength;
		break;

	case MU_WRITE_STATE_INITIAL_WRITE:
		mrb->UserStartOffset = mrb->TransferLength;
		mrb->Flags = MRB_FLAGS_DATA_OUT | MRB_FLAGS_SPLIT_WRITE;
		mrb->UserEndOffset = DeviceExtension->MediaBlockSize;
		mrb->DataBuffer = (UCHAR *)irpSp->Parameters.Write.CacheBuffer;
		mrb->TransferLength = DeviceExtension->MediaBlockSize;
		mrb->Cbw.Cdb.CDB10.OperationCode = SCSIOP_WRITE;
		byteOffset = irpSp->Parameters.Write.ByteOffset.LowPart - mrb->UserStartOffset;
		break;

	case MU_WRITE_STATE_FINAL_READ:
		mrb->DataBuffer = MU_DriverExtension.WriteBuffer;
		mrb->TransferLength = DeviceExtension->MediaBlockSize - DeviceExtension->FinalWriteByteCount;
		mrb->Flags = MRB_FLAGS_DATA_IN;
		mrb->Cbw.Cdb.CDB10.OperationCode = SCSIOP_READ;
		byteOffset = irpSp->Parameters.Write.ByteOffset.LowPart + irpSp->Parameters.Write.Length;
		break;

	case MU_WRITE_STATE_FINAL_WRITE:
		mrb->UserStartOffset = 0;
		mrb->Flags = MRB_FLAGS_DATA_OUT | MRB_FLAGS_SPLIT_WRITE;
		mrb->UserEndOffset = DeviceExtension->FinalWriteByteCount;
		mrb->Cbw.Cdb.CDB10.OperationCode = SCSIOP_WRITE;
		mrb->DataBuffer = (UCHAR *)irpSp->Parameters.Write.CacheBuffer - DeviceExtension->FinalWriteByteCount + irpSp->Parameters.Write.Length;
		mrb->TransferLength = DeviceExtension->MediaBlockSize;
		byteOffset = irpSp->Parameters.Write.ByteOffset.LowPart - DeviceExtension->FinalWriteByteCount + irpSp->Parameters.Write.Length;
		break;

	case MU_WRITE_STATE_DONE:
		CLEAR_FLAG(DeviceExtension->DeviceFlags, MU_WRITE_STATE_BITS);
		RemoveEntryList(MU_DriverExtension.PartialRequestQueue.Flink);
		irp->IoStatus.Information = irpSp->Parameters.Write.Length;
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
}

/* One step of a write that lies inside one media block: what is before the
   caller's bytes and what is behind them are read, then the block is written. */
// Address: 0x001BF15D
// Status: matching
void __stdcall MU_DiskWriteBuildMiddlePartialRequest(PMU_DEVICE_EXTENSION DeviceExtension, NTSTATUS Status)
{
	PIRP irp = DeviceExtension->PendingIrp;
	PIO_STACK_LOCATION irpSp = IoGetCurrentIrpStackLocation(irp);
	ULONG state = DeviceExtension->DeviceFlags & MU_WRITE_STATE_BITS;
	PMU_REQUEST_BLOCK mrb;
	ULONG byteOffset;

	if (NT_SUCCESS(Status)) {
		state += MU_WRITE_STATE_INCREMENT;
	} else if ((state == MU_WRITE_STATE_MIDDLE_READ_BEFORE || state == MU_WRITE_STATE_MIDDLE_READ_AFTER) && Status == STATUS_DATA_ERROR) {
		MU_fMarkWriteBufferCorrupt(&DeviceExtension->Mrb);
		Status = STATUS_SUCCESS;
		state += MU_WRITE_STATE_INCREMENT;
	} else {
		state = MU_WRITE_STATE_MIDDLE_DONE;
	}
	DeviceExtension->DeviceFlags = (DeviceExtension->DeviceFlags & ~MU_WRITE_STATE_BITS) | state;

	mrb = &DeviceExtension->Mrb;
	switch (state) {
	case MU_WRITE_STATE_MIDDLE_READ_BEFORE:
		mrb->Flags = MRB_FLAGS_DATA_IN;
		mrb->Cbw.Cdb.CDB10.OperationCode = SCSIOP_READ;
		mrb->DataBuffer = MU_DriverExtension.WriteBuffer;
		mrb->TransferLength = DeviceExtension->MediaBlockSize - DeviceExtension->InitialWriteByteCount;
		byteOffset = irpSp->Parameters.Write.ByteOffset.LowPart - mrb->TransferLength;
		break;

	case MU_WRITE_STATE_MIDDLE_READ_AFTER:
		mrb->DataBuffer = MU_DriverExtension.WriteBuffer + mrb->TransferLength;
		mrb->TransferLength = DeviceExtension->FinalWriteByteCount;
		byteOffset = irpSp->Parameters.Write.ByteOffset.LowPart + irpSp->Parameters.Write.Length;
		break;

	case MU_WRITE_STATE_MIDDLE_WRITE:
		mrb->Cbw.Cdb.CDB10.OperationCode = SCSIOP_WRITE;
		mrb->Flags = MRB_FLAGS_DATA_OUT | MRB_FLAGS_SPLIT_WRITE;
		mrb->UserStartOffset = DeviceExtension->MediaBlockSize - DeviceExtension->InitialWriteByteCount;
		mrb->UserEndOffset = DeviceExtension->MediaBlockSize - DeviceExtension->FinalWriteByteCount;
		mrb->DataBuffer = (UCHAR *)irpSp->Parameters.Write.CacheBuffer;
		mrb->TransferLength = DeviceExtension->MediaBlockSize;
		byteOffset = irpSp->Parameters.Write.ByteOffset.LowPart - mrb->UserStartOffset;
		break;

	case MU_WRITE_STATE_MIDDLE_DONE:
		CLEAR_FLAG(DeviceExtension->DeviceFlags, MU_WRITE_STATE_BITS);
		RemoveEntryList(MU_DriverExtension.PartialRequestQueue.Flink);
		irp->IoStatus.Information = irpSp->Parameters.Write.Length;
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
}

// Address: 0x001BEBCF
// Status: matching
void __stdcall MU_DiskWriteStartNextPartialRequest(void)
{
	if (!IsListEmpty(&MU_DriverExtension.PartialRequestQueue)) {
		PIRP irp = CONTAINING_RECORD(MU_DriverExtension.PartialRequestQueue.Flink, IRP, Tail.Overlay.ListEntry);
		PMU_DEVICE_EXTENSION deviceExtension =
			(PMU_DEVICE_EXTENSION)IoGetCurrentIrpStackLocation(irp)->DeviceObject->DeviceExtension;

		deviceExtension->Mrb.CompletionRoutine(deviceExtension, STATUS_SUCCESS);
	}
}

// Address: 0x001BEBEB
// Status: matching
void __fastcall MU_fMarkWriteBufferCorrupt(MU_REQUEST_BLOCK *Mrb)
{
	ULONG offset;

	for (offset = 0; offset < Mrb->TransferLength; offset += MU_SECTOR_SIZE) {
		RtlCopyMemory(Mrb->DataBuffer + offset, tagMU_CORRUPT_SECTOR_PATTERN, sizeof(tagMU_CORRUPT_SECTOR_PATTERN));
	}
}
