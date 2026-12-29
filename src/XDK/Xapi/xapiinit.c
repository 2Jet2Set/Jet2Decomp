// CompileFlags: /O1giy /Gz /Gy
/* XAPI xapiinit.c: process initialization, title drive letters and meta files.
   xapiinit.c
   and inc/xmeta.h. The XDK 4134 build is the ANSI (OCHAR = char) variant and
   predates XapiValidateDiskPartitionEx; XapiVerifyMediaInDrive is the unused one of 4361. Retail:
   ASSERT and XDBG* compile to nothing. */
#include "fold_xapiinit.h"
#include "xapip.h"
#include "xmeta.h"
#include "dvdx2.h"
#include <stdio.h>
#include <wchar.h>

#define XapiConstantUshortByteSwap(ushort) \
    ((((USHORT)ushort) >> 8) + ((((USHORT)ushort) & 0x00FF) << 8))

// Address: 0x0022DFE4
COBJECT_STRING DDrive      = CONSTANT_OBJECT_STRING( "\\??\\D:" );
// Address: 0x0022DFEC
COBJECT_STRING CdDevice    = CONSTANT_OBJECT_STRING( "\\Device\\CdRom0" );
// Address: 0x0022DFF4
COBJECT_STRING MainVol     = CONSTANT_OBJECT_STRING( "\\Device\\Harddisk0\\partition1\\" );
// Address: 0x0022DFFC
COBJECT_STRING TDrive      = CONSTANT_OBJECT_STRING( "\\??\\T:" );
// Address: 0x0022E004
COBJECT_STRING TitleData   = CONSTANT_OBJECT_STRING( "\\Device\\Harddisk0\\partition1\\TDATA" );
// Address: 0x0022E00C
COBJECT_STRING UDrive      = CONSTANT_OBJECT_STRING( "\\??\\U:" );
// Address: 0x0022E014
COBJECT_STRING UserData    = CONSTANT_OBJECT_STRING( "\\Device\\Harddisk0\\partition1\\UDATA" );

// Address: 0x0014A8D0
// Status: matching
NTSTATUS XapiValidateDiskPartition(POBJECT_STRING PartitionName)
{
    NTSTATUS Status;
    OBJECT_ATTRIBUTES Obja;
    HANDLE Handle;
    IO_STATUS_BLOCK IoStatusBlock;
    FILE_FS_SIZE_INFORMATION SizeInfo;

    InitializeObjectAttributes(&Obja, PartitionName, OBJ_CASE_INSENSITIVE, NULL, NULL);

    Status = NtOpenFile(&Handle,
                        (ULONG)FILE_LIST_DIRECTORY | SYNCHRONIZE,
                        &Obja,
                        &IoStatusBlock,
                        FILE_SHARE_READ | FILE_SHARE_WRITE,
                        FILE_SYNCHRONOUS_IO_NONALERT | FILE_DIRECTORY_FILE | FILE_OPEN_FOR_FREE_SPACE_QUERY);

    if (NT_SUCCESS(Status))
    {
        Status = NtQueryVolumeInformationFile(Handle, &IoStatusBlock, &SizeInfo,
                                              sizeof(SizeInfo), FileFsSizeInformation);
        NtClose(Handle);
    }

    return Status;
}

// Address: 0x0014A933
// Status: matching
NTSTATUS XapiCopySectionToFile(HANDLE SectionHandle, PSTR pszPathBuffer, unsigned int cchPathBuffer, PCSTR pcszFileName)
{
    OBJECT_STRING MetaFilePathString;
    OBJECT_ATTRIBUTES Obja;
    IO_STATUS_BLOCK IoStatusBlock;
    NTSTATUS Status;
    HANDLE MetaHandle;
    int nPathLen;

    nPathLen = ocslen(pszPathBuffer);

    lstrcpynO(&(pszPathBuffer[nPathLen]), pcszFileName, cchPathBuffer - nPathLen);

    RtlInitObjectString(&MetaFilePathString, pszPathBuffer);

    InitializeObjectAttributes(&Obja, &MetaFilePathString, OBJ_CASE_INSENSITIVE, NULL, NULL);

    Status = NtCreateFile(&MetaHandle,
                          SYNCHRONIZE | GENERIC_WRITE,
                          &Obja,
                          &IoStatusBlock,
                          NULL,
                          FILE_ATTRIBUTE_SYSTEM,
                          FILE_SHARE_READ,
                          FILE_OPEN_IF,
                          FILE_WRITE_THROUGH | FILE_SYNCHRONOUS_IO_NONALERT);

    pszPathBuffer[nPathLen] = OBJECT_NULL;

    if (NT_SUCCESS(Status))
    {
        FILE_NETWORK_OPEN_INFORMATION NetworkInfo;

        Status = NtQueryInformationFile(MetaHandle, &IoStatusBlock, &NetworkInfo,
                                        sizeof(NetworkInfo), FileNetworkOpenInformation);

        if (NT_SUCCESS(Status))
        {
            if (0 == NetworkInfo.EndOfFile.QuadPart)
            {
                BYTE *pbSection;

                pbSection = XLoadSectionByHandle(SectionHandle);

                if (pbSection)
                {
                    Status = NtWriteFile(MetaHandle, NULL, NULL, NULL, &IoStatusBlock,
                                         pbSection, XGetSectionSize(SectionHandle), NULL);

                    XFreeSectionByHandle(SectionHandle);
                }
            }
        }

        NtClose(MetaHandle);
    }
    else if (STATUS_OBJECT_NAME_COLLISION == Status)
    {
        Status = STATUS_SUCCESS;
    }

    return Status;
}

// Address: 0x0014AA1A
// Status: matching
// The kernel imports must be __declspec(dllimport): the register allocation
// (zero constant in ebx, Status spilled into a dead argument slot) depends on
// the compiler treating the import calls as constant-address indirect calls.
NTSTATUS NTAPI XapiMapLetterToDirectory(
    PCOBJECT_STRING pcDriveString,
    PCOBJECT_STRING pcPathString,
    PCOSTR pcszTitleId,
    BOOL fCreateDirectory,
    LPCWSTR pcszTitleName,
    BOOL fUpdateTimestamp)
{
    NTSTATUS Status;
    OCHAR szPathTemp[MAX_PATH];
    OBJECT_ATTRIBUTES Obja;
    IO_STATUS_BLOCK IoStatusBlock;
    OBJECT_STRING PerTitlePathString;
    HANDLE DirHandle;

    InitializeObjectAttributes(&Obja, (POBJECT_STRING) pcPathString, OBJ_CASE_INSENSITIVE, NULL, NULL);

    Status = NtCreateFile(&DirHandle,
                          FILE_LIST_DIRECTORY | SYNCHRONIZE,
                          &Obja,
                          &IoStatusBlock,
                          NULL,
                          FILE_ATTRIBUTE_NORMAL,
                          FILE_SHARE_READ | FILE_SHARE_WRITE,
                          FILE_OPEN_IF,
                          FILE_DIRECTORY_FILE | FILE_SYNCHRONOUS_IO_NONALERT | FILE_OPEN_FOR_BACKUP_INTENT);

    if (NT_SUCCESS(Status))
    {
        NtClose(DirHandle);
    }
    else if (STATUS_NOT_A_DIRECTORY == Status)
    {
        Status = STATUS_SUCCESS;
    }

    if (NT_SUCCESS(Status))
    {
        strcpy(szPathTemp, pcPathString->Buffer);
        if (szPathTemp[(pcPathString->Length / sizeof(OCHAR)) - 1] != '\\')
        {
            szPathTemp[pcPathString->Length / sizeof(OCHAR)] = '\\';
        } else
        {
            ((POBJECT_STRING)pcPathString)->Length--;
        }
        strcpy(&(szPathTemp[(pcPathString->Length + sizeof(OCHAR)) / sizeof(OCHAR)]), pcszTitleId);

        RtlInitObjectString(&PerTitlePathString, szPathTemp);

        InitializeObjectAttributes(&Obja, &PerTitlePathString, OBJ_CASE_INSENSITIVE, NULL, NULL);

        Status = NtCreateFile(&DirHandle,
                              FILE_LIST_DIRECTORY | SYNCHRONIZE | FILE_GENERIC_WRITE,
                              &Obja,
                              &IoStatusBlock,
                              NULL,
                              FILE_ATTRIBUTE_NORMAL,
                              FILE_SHARE_READ | FILE_SHARE_WRITE,
                              fCreateDirectory ? FILE_OPEN_IF : FILE_OPEN,
                              FILE_DIRECTORY_FILE | FILE_SYNCHRONOUS_IO_NONALERT | FILE_OPEN_FOR_BACKUP_INTENT);

        if (NT_SUCCESS(Status))
        {
            if (fUpdateTimestamp)
            {
                FILE_BASIC_INFORMATION BasicInfo;

                RtlZeroMemory(&BasicInfo, sizeof(BasicInfo));

                KeQuerySystemTime(&BasicInfo.LastWriteTime);

                NtSetInformationFile(DirHandle, &IoStatusBlock, &BasicInfo,
                                     sizeof(BasicInfo), FileBasicInformation);
            }

            if (pcszTitleName)
            {
                HANDLE TitleInfoSection;
                HANDLE TitleImageSection;
                HANDLE SaveImageSection;

                TitleInfoSection = XGetSectionHandle("$$XTINFO");
                TitleImageSection = XGetSectionHandle("$$XTIMAGE");
                SaveImageSection = XGetSectionHandle("$$XSIMAGE");

                if ((INVALID_HANDLE_VALUE != TitleInfoSection) ||
                    (L'\0' != *pcszTitleName))
                {
                    OBJECT_STRING MetaFilePathString;
                    HANDLE MetaHandle;
                    int nPathLen = ocslen(szPathTemp);

                    lstrcpynO(&(szPathTemp[nPathLen]), g_cszTitleMetaFileName,
                              ARRAYSIZE(szPathTemp) - nPathLen);

                    RtlInitObjectString(&MetaFilePathString, szPathTemp);

                    InitializeObjectAttributes(&Obja, &MetaFilePathString, OBJ_CASE_INSENSITIVE, NULL, NULL);

                    Status = NtCreateFile(&MetaHandle,
                                          SYNCHRONIZE | GENERIC_WRITE,
                                          &Obja,
                                          &IoStatusBlock,
                                          NULL,
                                          FILE_ATTRIBUTE_SYSTEM,
                                          FILE_SHARE_READ,
                                          FILE_OPEN_IF,
                                          FILE_WRITE_THROUGH | FILE_SYNCHRONOUS_IO_NONALERT);

                    szPathTemp[nPathLen] = OBJECT_NULL;

                    if (NT_SUCCESS(Status))
                    {
                        FILE_NETWORK_OPEN_INFORMATION NetworkInfo;

                        Status = NtQueryInformationFile(MetaHandle, &IoStatusBlock, &NetworkInfo,
                                                        sizeof(NetworkInfo), FileNetworkOpenInformation);

                        if (NT_SUCCESS(Status))
                        {
                            if (0 == NetworkInfo.EndOfFile.QuadPart)
                            {
                                PVOID pvTitleInfo = NULL;

                                if (INVALID_HANDLE_VALUE != TitleInfoSection)
                                {
                                    pvTitleInfo = XLoadSectionByHandle(TitleInfoSection);
                                }

                                if (pvTitleInfo)
                                {
                                    Status = NtWriteFile(MetaHandle, NULL, NULL, NULL, &IoStatusBlock,
                                                         pvTitleInfo, XGetSectionSize(TitleInfoSection), NULL);

                                    XFreeSectionByHandle(TitleInfoSection);
                                }
                                else
                                {
                                    WCHAR szBuffer[1 + MAX_METADATA_LINE];
                                    DWORD dwSize;

                                    dwSize = _snwprintf(szBuffer,
                                                        ARRAYSIZE(szBuffer),
                                                        L"%lc%ls%lc%ls%ls",
                                                        g_chUnicodeSignature,
                                                        g_cszTitleNameTag,
                                                        g_chEqual,
                                                        pcszTitleName,
                                                        g_cszCRLF);
                                    dwSize *= sizeof(WCHAR);

                                    Status = NtWriteFile(MetaHandle, NULL, NULL, NULL, &IoStatusBlock,
                                                         szBuffer, dwSize, NULL);
                                }
                            }
                        }

                        NtClose(MetaHandle);
                    }
                    else if (STATUS_OBJECT_NAME_COLLISION == Status)
                    {
                        Status = STATUS_SUCCESS;
                    }
                }

                if (NT_SUCCESS(Status) && (INVALID_HANDLE_VALUE != TitleImageSection))
                {
                    Status = XapiCopySectionToFile(TitleImageSection,
                                                   szPathTemp,
                                                   ARRAYSIZE(szPathTemp),
                                                   g_cszTitleImageFileName);
                }

                if (NT_SUCCESS(Status) && (INVALID_HANDLE_VALUE != SaveImageSection))
                {
                    Status = XapiCopySectionToFile(SaveImageSection,
                                                   szPathTemp,
                                                   ARRAYSIZE(szPathTemp),
                                                   g_cszSaveImageFileName);
                }
            }

            NtClose(DirHandle);
        }
    }

    if (NT_SUCCESS(Status))
    {
        Status = IoCreateSymbolicLink((POBJECT_STRING) pcDriveString, &PerTitlePathString);
    }

    return Status;
}

// Address: 0x0014AD4E
// Status: matching
NTSTATUS XapiSetupPerTitleDriveLetters(DWORD dwTitleId, LPCWSTR pcszTitleName)
{
    NTSTATUS Status;
    OCHAR szTitleId[9];

    sprintf(szTitleId, "%08lx", dwTitleId);

    Status = XapiMapLetterToDirectory(&TDrive, &TitleData, szTitleId, TRUE, NULL, FALSE);

    if (NT_SUCCESS(Status))
    {
        Status = XapiMapLetterToDirectory(&UDrive, &UserData, szTitleId, TRUE, pcszTitleName, FALSE);
    }

    return Status;
}

// Address: 0x0014ADA3
// Status: matching
// HalReturnToFirmware does not return; the __assume(0) reproduces the code
// ending after the call (the following int3 is alignment padding).
void XapiBootToDash(DWORD dwReason, DWORD dwParameter1, DWORD dwParameter2)
{
    if (DASHBOARD_TITLE_ID != XeImageHeader()->Certificate->TitleID)
    {
        LD_LAUNCH_DASHBOARD LaunchDash;

        ZeroMemory(&LaunchDash, sizeof(LD_LAUNCH_DASHBOARD));

        LaunchDash.dwReason = dwReason;
        LaunchDash.dwContext = 0;
        LaunchDash.dwParameter1 = dwParameter1;
        LaunchDash.dwParameter2 = dwParameter2;

        XLaunchNewImageA(NULL, (PLAUNCH_DATA) &LaunchDash);
    }
    else
    {
        HalReturnToFirmware(HalFatalErrorRebootRoutine);
        __assume(0);
    }
}

// Not in the image: unused, dropped by /OPT:REF (in xapilib's xapiinit.obj, 4361).
NTSTATUS XapiVerifyMediaInDrive(void)
{
    NTSTATUS status;
    SCSI_PASS_THROUGH_DIRECT PassThrough;
    PCDB Cdb = (PCDB)&PassThrough.Cdb;
    DVDX2_AUTHENTICATION Authentication;
    OBJECT_ATTRIBUTES Obja;
    HANDLE Handle;
    IO_STATUS_BLOCK IoStatusBlock;

    InitializeObjectAttributes(
        &Obja,
        (POBJECT_STRING) &CdDevice,
        OBJ_CASE_INSENSITIVE,
        NULL,
        NULL
        );

    status = NtOpenFile(
                &Handle,
                (ULONG) GENERIC_READ | SYNCHRONIZE,
                &Obja,
                &IoStatusBlock,
                FILE_SHARE_READ,
                FILE_SYNCHRONOUS_IO_NONALERT
                );

    if (!NT_SUCCESS(status)) {
        return status;
    }

    RtlZeroMemory(&PassThrough, sizeof(SCSI_PASS_THROUGH_DIRECT));

    PassThrough.Length = sizeof(SCSI_PASS_THROUGH_DIRECT);

    PassThrough.DataIn = SCSI_IOCTL_DATA_IN;
    PassThrough.DataBuffer = &Authentication;
    PassThrough.DataTransferLength = sizeof(DVDX2_AUTHENTICATION);

    RtlZeroMemory(Cdb, sizeof(CDB));

    Cdb->MODE_SENSE10.OperationCode = SCSIOP_MODE_SENSE10;
    Cdb->MODE_SENSE10.PageCode = DVDX2_MODE_PAGE_AUTHENTICATION;
    *((USHORT *)&Cdb->MODE_SENSE10.AllocationLength) =
        (USHORT)XapiConstantUshortByteSwap(sizeof(DVDX2_AUTHENTICATION));

    RtlZeroMemory(&Authentication, sizeof(DVDX2_AUTHENTICATION));

    status = NtDeviceIoControlFile(Handle,
                                   NULL,
                                   NULL,
                                   NULL,
                                   &IoStatusBlock,
                                   IOCTL_SCSI_PASS_THROUGH_DIRECT,
                                   &PassThrough,
                                   sizeof(SCSI_PASS_THROUGH_DIRECT),
                                   NULL,
                                   0);

    NtClose(Handle);

    if (!NT_SUCCESS(status)) {
        return status;
    }

    if (Authentication.AuthenticationPage.CDFValid != DVDX2_CDF_VALID) {
        return STATUS_UNRECOGNIZED_MEDIA;
    }

    if ((Authentication.AuthenticationPage.PartitionArea != 0) &&
        (Authentication.AuthenticationPage.Authentication != 0)) {
        return STATUS_SUCCESS;
    }

    return STATUS_UNSUCCESSFUL;
}

// Address: 0x0014AE08
// Status: matching
void XapiInitProcess(void)
{
    ULONG ProcessHeapFlags;
    RTL_HEAP_PARAMETERS HeapParameters;
    DWORD dwReason = XLD_LAUNCH_DASHBOARD_MAIN_MENU;
    DWORD dwParameter1;
    DWORD dwParameter2 = 0;
    NTSTATUS status;

    XapiInitAutoPowerDown();

    RtlZeroMemory(&HeapParameters, sizeof(HeapParameters));
    ProcessHeapFlags = HEAP_GROWABLE;
    HeapParameters.Length = sizeof(HeapParameters);

    XapiProcessHeap = RtlCreateHeap(ProcessHeapFlags,
                                    NULL,
                                    XeImageHeader()->SizeOfHeapReserve,
                                    XeImageHeader()->SizeOfHeapCommit,
                                    NULL,
                                    &HeapParameters);

    if (XapiProcessHeap == NULL)
    {
        dwReason = XLD_LAUNCH_DASHBOARD_ERROR;
        dwParameter1 = XLD_ERROR_INVALID_XBE;
        goto handle_error;
    }

    if (!(XeImageHeader()->InitFlags & XINIT_NO_SETUP_HARD_DISK))
    {
        if (!NT_SUCCESS(XapiValidateDiskPartition((POBJECT_STRING) &MainVol)))
        {
            dwReason = XLD_LAUNCH_DASHBOARD_ERROR;
            dwParameter1 = XLD_ERROR_INVALID_HARD_DISK;
            goto handle_error;
        }

        if (!NT_SUCCESS(status = IoCreateSymbolicLink((POBJECT_STRING) &DDrive,
                                                      (POBJECT_STRING) &CdDevice)))
        {
            if (STATUS_OBJECT_NAME_COLLISION != status)
            {
                dwReason = XLD_LAUNCH_DASHBOARD_ERROR;
                dwParameter1 = XLD_ERROR_INVALID_XBE;
                goto handle_error;
            }
        }

        if (!NT_SUCCESS(status = XapiSetupPerTitleDriveLetters(
                XeImageHeader()->Certificate->TitleID,
                XeImageHeader()->Certificate->TitleName)))
        {
            if (STATUS_DISK_FULL == status)
            {
                dwReason = XLD_LAUNCH_DASHBOARD_MEMORY;
                dwParameter1 = (DWORD) 'T';
                dwParameter2 = 16;
            }
            else
            {
                dwReason = XLD_LAUNCH_DASHBOARD_ERROR;
                dwParameter1 = XLD_ERROR_INVALID_HARD_DISK;
            }
            goto handle_error;
        }

        if (XeImageHeader()->InitFlags & XINIT_MOUNT_UTILITY_DRIVE)
        {
            if (!XMountUtilityDrive(XeImageHeader()->InitFlags & XINIT_FORMAT_UTILITY_DRIVE))
            {
                XapiBootToDash(XLD_LAUNCH_DASHBOARD_ERROR,
                               XLD_ERROR_INVALID_HARD_DISK,
                               0);
            }
        }
    }
    else
    {
        if (!NT_SUCCESS(status = IoCreateSymbolicLink((POBJECT_STRING) &DDrive,
                                                      (POBJECT_STRING) &CdDevice)))
        {
            if (STATUS_OBJECT_NAME_COLLISION != status)
            {
                dwReason = XLD_LAUNCH_DASHBOARD_ERROR;
                dwParameter1 = XLD_ERROR_INVALID_XBE;
                goto handle_error;
            }
        }
    }

    if (XeImageHeader()->Certificate->GameRatings < XGetParentalControlSetting())
    {
        dwReason = XLD_LAUNCH_DASHBOARD_ERROR;
        dwParameter1 = XLD_ERROR_XBE_PARENTAL_CONTROL;
        dwParameter2 = XeImageHeader()->Certificate->GameRatings;
        goto handle_error;
    }

handle_error:
    if (XLD_LAUNCH_DASHBOARD_MAIN_MENU != dwReason)
    {
        XapiBootToDash(dwReason, dwParameter1, dwParameter2);
    }
}


