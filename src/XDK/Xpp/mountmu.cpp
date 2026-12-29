// CompileFlags: /O1giy /GF /Gz /Gy
/* XAPI mountmu.c: Memory Unit mounting (ANSI entry points).
   mountmu.c,
   checked against the 4134 XBE. The 4134 release build has no critical section
   and no RIP checks; the drive letter is 'F' + 2 * port + slot and the mounted
   bitmap is indexed from 'F'. The already-mounted path writes *pchDrive without a
   NULL check (original defect, reproduced). */
#include "../Usb/segments.h"
#include "../Xapi/xapip.h"
#include <stdio.h>

// Address: 0x001BE7DE
// Status: matching
extern "C" DWORD WINAPI XMountMUA(DWORD dwPort, DWORD dwSlot, PCHAR pchDrive)
{
    NTSTATUS Status;
    OCHAR szTitleId[12];
    OCHAR szDeviceName[64];
    OCHAR szDosDevice[64];
    OCHAR chDrive;
    OBJECT_STRING DeviceName, DosDevice;

    if (NULL != pchDrive) {
        *pchDrive = 0;
    }

    chDrive = MU_DRIVE_FROM_PORT_SLOT(dwPort, dwSlot);
    if (MU_IS_MOUNTED(chDrive)) {
        *pchDrive = chDrive;
        return ERROR_ALREADY_ASSIGNED;
    }

    DeviceName.Length = 0;
    DeviceName.MaximumLength = sizeof(szDeviceName) / sizeof(OCHAR) - 1;
    DeviceName.Buffer = szDeviceName;

    Status = MU_CreateDeviceObject(dwPort, dwSlot, &DeviceName);
    if (NT_SUCCESS(Status)) {
        sprintf(szDosDevice, "\\??\\%c:", chDrive);
        RtlInitAnsiString(&DosDevice, szDosDevice);
        sprintf(szTitleId, "%08lx", XeCertificate()->TitleID);

        DeviceName.Buffer[DeviceName.Length++] = '\\';

        Status = XapiMapLetterToDirectory(&DosDevice, &DeviceName, szTitleId, TRUE, XeCertificate()->TitleName, FALSE);
        if (NT_SUCCESS(Status)) {
            if (NULL != pchDrive) {
                *pchDrive = chDrive;
            }
            MU_SET_MOUNTED(chDrive);
        } else {
            IoDismountVolumeByName(&DeviceName);
            MU_CloseDeviceObject(dwPort, dwSlot);
        }
    }
    return RtlNtStatusToDosError(Status);
}

// Address: 0x001BE8ED
// Status: matching
extern "C" DWORD WINAPI XUnmountMU(DWORD dwPort, DWORD dwSlot)
{
    NTSTATUS Status;
    OCHAR szDosDevice[64];
    OBJECT_STRING DosDevice;
    OBJECT_ATTRIBUTES Obja;
    HANDLE VolHandle;
    IO_STATUS_BLOCK IoStatusBlock;
    OCHAR chDrive = MU_DRIVE_FROM_PORT_SLOT(dwPort, dwSlot);

    if (!MU_IS_MOUNTED(chDrive)) {
        return ERROR_INVALID_DRIVE;
    }

    if (g_XapiAltLett_MU == chDrive) {
        XUnmountAlternateTitleA(HD_ALT_UDATA_DRIVE);
    }

    sprintf(szDosDevice, "\\??\\%c:", chDrive);
    RtlInitAnsiString(&DosDevice, szDosDevice);

    InitializeObjectAttributes(&Obja, &DosDevice, OBJ_CASE_INSENSITIVE, NULL, NULL);

    Status = NtCreateFile(&VolHandle, SYNCHRONIZE, &Obja, &IoStatusBlock, NULL, FILE_ATTRIBUTE_NORMAL, 0, FILE_OPEN, FILE_SYNCHRONOUS_IO_NONALERT);
    if (NT_SUCCESS(Status)) {
        Status = NtFsControlFile(VolHandle, NULL, NULL, NULL, &IoStatusBlock, FSCTL_DISMOUNT_VOLUME, NULL, 0, NULL, 0);
        NtClose(VolHandle);
    }
    if (NT_SUCCESS(Status)) {
        Status = IoDeleteSymbolicLink(&DosDevice);
        MU_CloseDeviceObject(dwPort, dwSlot);
        MU_CLEAR_MOUNTED(chDrive);
    }
    return RtlNtStatusToDosError(Status);
}

// Not in the image: unused, dropped by /OPT:REF (in xapilib's mountmu.obj).
extern "C" DWORD __stdcall XMUPortFromDriveLetterA(CHAR chDrive)
{
    if (chDrive >= 'F' && chDrive <= 'M') {
        return (chDrive - 'F') / 2;
    }
    return (DWORD)-1;
}

// Not in the image: unused, dropped by /OPT:REF (in xapilib's mountmu.obj).
extern "C" DWORD __stdcall XMUSlotFromDriveLetterA(CHAR chDrive)
{
    if (chDrive >= 'F' && chDrive <= 'M') {
        return (chDrive - 'F') % 2;
    }
    return (DWORD)-1;
}
