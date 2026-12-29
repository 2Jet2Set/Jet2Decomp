/* JSRF Decompilation: XDK/Xapi/dvdx2.h
The commands that ask the DVD drive whether the disc in it is a title's.
*/

#ifndef _DVDX2_
#define _DVDX2_

#define SCSI_IOCTL_DATA_IN  1

#define SCSIOP_MODE_SENSE10 0x5a

typedef struct _SCSI_PASS_THROUGH_DIRECT {
    USHORT Length;
    UCHAR ScsiStatus;
    UCHAR PathId;
    UCHAR TargetId;
    UCHAR Lun;
    UCHAR CdbLength;
    UCHAR SenseInfoLength;
    UCHAR DataIn;
    ULONG DataTransferLength;
    ULONG TimeOutValue;
    PVOID DataBuffer;
    ULONG SenseInfoOffset;
    UCHAR Cdb[16];
} SCSI_PASS_THROUGH_DIRECT, *PSCSI_PASS_THROUGH_DIRECT;

typedef union _CDB {
    struct _MODE_SENSE10 {
        UCHAR OperationCode;
        UCHAR Reserved1 : 3;
        UCHAR Dbd : 1;
        UCHAR Reserved2 : 1;
        UCHAR LogicalUnitNumber : 3;
        UCHAR PageCode : 6;
        UCHAR Pc : 2;
        UCHAR Reserved3[4];
        UCHAR AllocationLength[2];
        UCHAR Control;
    } MODE_SENSE10;
    UCHAR CDB12GENERIC[12];
} CDB, *PCDB;

typedef struct _MODE_PARAMETER_HEADER10 {
    UCHAR ModeDataLength[2];
    UCHAR MediumType;
    UCHAR DeviceSpecificParameter;
    UCHAR Reserved[2];
    UCHAR BlockDescriptorLength[2];
} MODE_PARAMETER_HEADER10, *PMODE_PARAMETER_HEADER10;

#define DVDX2_MODE_PAGE_AUTHENTICATION 0x3e
#define DVDX2_CDF_VALID                0x01

#include <pshpack1.h>
typedef struct _DVDX2_AUTHENTICATION_PAGE {
    UCHAR PageCode : 6;
    UCHAR Reserved : 1;
    UCHAR PSBit : 1;
    UCHAR PageLength;
    UCHAR PartitionArea;
    UCHAR CDFValid;
    UCHAR Authentication;
    UCHAR DiscCategoryAndVersion;
    UCHAR DrivePhaseLevel;
    UCHAR ChallengeID;
    ULONG ChallengeValue;
    ULONG ResponseValue;
    ULONG Reserved2;
} DVDX2_AUTHENTICATION_PAGE, *PDVDX2_AUTHENTICATION_PAGE;
#include <poppack.h>

typedef struct _DVDX2_AUTHENTICATION {
    MODE_PARAMETER_HEADER10 Header;
    DVDX2_AUTHENTICATION_PAGE AuthenticationPage;
} DVDX2_AUTHENTICATION, *PDVDX2_AUTHENTICATION;

#endif
