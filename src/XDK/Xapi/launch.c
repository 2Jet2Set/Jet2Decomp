// CompileFlags: /O1giy /Gz /Gy
/* XAPI launch.c: XLaunchNewImage and the launch data page it writes before rebooting.
   launch.c. */
#include "fold_launch.h"
#include "xapip.h"
#include "../dm.h"

static const OBJECT_STRING g_DDosDevicePrefix =  CONSTANT_OBJECT_STRING("\\??\\D:");
static const CHAR g_szDVDDevicePrefix[] =        "\\Device\\Cdrom0";
static const int  g_cchDVDDevicePrefix =         ARRAYSIZE(g_szDVDDevicePrefix) - 1;

// Address: 0x00147413
// Status: matching
NTSTATUS WINAPI XWriteTitleInfoNoReboot(
    PCOSTR pszLaunchPath,
    PCOSTR pszDDrivePath,
    DWORD dwLaunchDataType,
    DWORD dwTitleId,
    PLAUNCH_DATA pLaunchData)
{
    PSTR pszOutput;
    int cch;

    if (NULL == *LaunchDataPage)
    {
        *LaunchDataPage = MmAllocateContiguousMemory(PAGE_SIZE);
    }

    if (NULL == *LaunchDataPage)
    {
        return STATUS_NO_MEMORY;
    }

    MmPersistContiguousMemory(*LaunchDataPage, PAGE_SIZE, TRUE);

    if (NULL == pszDDrivePath)
    {
        pszDDrivePath = g_szDVDDevicePrefix;
    }

    pszOutput = ((PLAUNCH_DATA_PAGE) *LaunchDataPage)->Header.szLaunchPath;

    RtlZeroMemory(*LaunchDataPage, PAGE_SIZE);

    ((PLAUNCH_DATA_PAGE) *LaunchDataPage)->Header.dwLaunchDataType = dwLaunchDataType;
    ((PLAUNCH_DATA_PAGE) *LaunchDataPage)->Header.dwTitleId = dwTitleId;

    if (dwLaunchDataType != LDT_NONE)
    {
        memcpy(((PLAUNCH_DATA_PAGE) *LaunchDataPage)->LaunchData.Data,
               pLaunchData,
               sizeof(((PLAUNCH_DATA_PAGE) *LaunchDataPage)->LaunchData));
    }

    if (NULL != pszLaunchPath)
    {
        lstrcpynA(pszOutput,
                  pszDDrivePath,
                  ARRAYSIZE(((PLAUNCH_DATA_PAGE) *LaunchDataPage)->Header.szLaunchPath) - 1);
        cch = strlen(pszOutput);
        pszOutput[cch++] = TITLE_PATH_DELIMITER;

        lstrcpynA(&(pszOutput[cch]),
                  pszLaunchPath,
                  ARRAYSIZE(((PLAUNCH_DATA_PAGE) *LaunchDataPage)->Header.szLaunchPath) - (cch));
    }

    return STATUS_SUCCESS;
}

// Not in the image: unused, dropped by /OPT:REF (in xapilib's launch.obj).
DWORD WINAPI XGetLaunchInfo(
    OUT PDWORD pdwLaunchDataType,
    OUT PLAUNCH_DATA pLaunchData)
{
    if ((*LaunchDataPage) &&
        (((*LaunchDataPage)->Header.dwLaunchDataType == LDT_FROM_DASHBOARD) ||
         ((*LaunchDataPage)->Header.dwLaunchDataType == LDT_FROM_DEBUGGER_CMDLINE) ||
         ((*LaunchDataPage)->Header.dwTitleId == XeCertificate()->TitleID)))
    {
        PLAUNCH_DATA_PAGE pTemp;

        *pdwLaunchDataType = (*LaunchDataPage)->Header.dwLaunchDataType;
        memcpy(pLaunchData, (*LaunchDataPage)->LaunchData.Data, sizeof(LAUNCH_DATA));

        pTemp = *LaunchDataPage;
        *LaunchDataPage = NULL;
        MmFreeContiguousMemory(pTemp);

        return ERROR_SUCCESS;
    }
    else
    {
        return ERROR_NOT_FOUND;
    }
}

// Address: 0x001474ED
// Status: matching
DWORD WINAPI XWriteTitleInfoAndRebootA(
    LPCSTR pszLaunchPath,
    LPCSTR pszDDrivePath,
    DWORD dwLaunchDataType,
    DWORD dwTitleId,
    PLAUNCH_DATA pLaunchData)
{
    NTSTATUS Status = XWriteTitleInfoNoReboot(pszLaunchPath,
                                              pszDDrivePath,
                                              dwLaunchDataType,
                                              dwTitleId,
                                              pLaunchData);

    if (NT_SUCCESS(Status))
    {
        DmTell(DMTELL_REBOOT, NULL);

        HalReturnToFirmware(HalQuickRebootRoutine);
    }

    return RtlNtStatusToDosError(Status);
}

// Address: 0x00147532
// Status: matching
DWORD WINAPI XLaunchNewImageA(
    LPCSTR lpTitlePath,
    PLAUNCH_DATA pLaunchData)
{
    if ((NULL != lpTitlePath) &&
        ((('D' != lpTitlePath[0]) && ('d' != lpTitlePath[0])) ||
         (':' != lpTitlePath[1]) ||
         ('\\' != lpTitlePath[2])))
    {
        return ERROR_INVALID_PARAMETER;
    }

    if (NULL == lpTitlePath)
    {
        return XWriteTitleInfoAndRebootA(NULL,
                                         NULL,
                                         (NULL != pLaunchData) ? LDT_LAUNCH_DASHBOARD : LDT_NONE,
                                         XeCertificate()->TitleID,
                                         pLaunchData);
    }
    else
    {
        NTSTATUS Status;
        OBJECT_ATTRIBUTES Obja;
        HANDLE LinkHandle;
        CHAR szLinkTarget[MAX_PATH * 2];
        CHAR szDDrivePath[360];
        OBJECT_STRING LinkTarget;

        szDDrivePath[0] = '\0';

        InitializeObjectAttributes(&Obja,
                                   (POBJECT_STRING) &g_DDosDevicePrefix,
                                   OBJ_CASE_INSENSITIVE,
                                   NULL,
                                   NULL);

        Status = NtOpenSymbolicLinkObject(&LinkHandle, &Obja);

        if (NT_SUCCESS(Status))
        {
            LinkTarget.Buffer = szLinkTarget;
            LinkTarget.Length = 0;
            LinkTarget.MaximumLength = sizeof(szLinkTarget);

            Status = NtQuerySymbolicLinkObject(LinkHandle, &LinkTarget, NULL);

            NtClose(LinkHandle);
        }

        if (NT_SUCCESS(Status))
        {
            lstrcpynA(szDDrivePath,
                      szLinkTarget,
                      min(ARRAYSIZE(szDDrivePath), (LinkTarget.Length / sizeof(CHAR)) + 1));
        }
        else
        {
            strcpy(szDDrivePath, g_szDVDDevicePrefix);
        }

        return XWriteTitleInfoAndRebootA(&(lpTitlePath[3]),
                                         szDDrivePath,
                                         (NULL != pLaunchData) ? LDT_TITLE : LDT_NONE,
                                         XeCertificate()->TitleID,
                                         pLaunchData);
    }
}
