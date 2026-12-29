// CompileFlags: /O1giy /Gz /Gy
/* XAPI datetime.c: time zone and local time services.
   datetime.c. */
#include "fold_datetime.h"
#include "xapip.h"

// Address: 0x00147645
// Status: matching
VOID XboxTimeZoneNameToWstr(const char *name, WORD *wstr)
{
    int i;

    for (i = XC_TZNAMELEN; i; i--)
        *wstr++ = (WORD)(BYTE)*name++;
    *wstr = 0;
}

// Address: 0x00147666
// Status: matching
VOID XboxTimeZoneDateToSystemTime(
    const XBOX_TIMEZONE_DATE* tzdate,
    SYSTEMTIME* systime)
{
    memset(systime, 0, sizeof(*systime));
    systime->wMonth = tzdate->Month;
    systime->wDay = tzdate->Day;
    systime->wDayOfWeek = tzdate->DayOfWeek;
    systime->wHour = tzdate->Hour;
}

// Address: 0x0014769E
// Status: matching
DWORD WINAPI XapipQueryTimeZoneInformation(
    OUT PTIME_ZONE_INFORMATION TimeZoneInformation,
    OUT PBOOL pfUseDST)
{
    ULONG ulType;
    DWORD dwRet;
    UCHAR buf[EEPROM_TOTAL_MEMORY_SIZE];
    XBOX_USER_SETTINGS* config;

    dwRet = XQueryValue(XC_MAX_OS, &ulType, buf, sizeof(buf), NULL);
    if (dwRet != 0)
        return dwRet;

    config = (XBOX_USER_SETTINGS*) buf;

    TimeZoneInformation->Bias = config->TimeZoneBias;
    XboxTimeZoneNameToWstr(config->TimeZoneStdName, TimeZoneInformation->StandardName);
    XboxTimeZoneNameToWstr(config->TimeZoneDltName, TimeZoneInformation->DaylightName);
    XboxTimeZoneDateToSystemTime(&config->TimeZoneStdDate, &TimeZoneInformation->StandardDate);
    XboxTimeZoneDateToSystemTime(&config->TimeZoneDltDate, &TimeZoneInformation->DaylightDate);
    TimeZoneInformation->StandardBias = config->TimeZoneStdBias;
    TimeZoneInformation->DaylightBias = config->TimeZoneDltBias;

    if (pfUseDST)
    {
        *pfUseDST = !(config->MiscFlags & XC_MISC_FLAG_DONT_USE_DST);
    }

    return 0;
}

// Not in the image: unused, dropped by /OPT:REF (in xapilib's datetime.obj).
BOOL
WINAPI
XapipUseDaylightSavingTime()
{
    ULONG type, size;
    DWORD flags;

    return XQueryValue(XC_MISC_FLAGS, &type, &flags, sizeof(flags), &size) != 0 ||
           !(flags & XC_MISC_FLAG_DONT_USE_DST);
}

// Not in the image: unused, dropped by /OPT:REF (in xapilib's datetime.obj).
VOID
WINAPI
GetSystemTime(
    LPSYSTEMTIME lpSystemTime
    )
{
    LARGE_INTEGER SystemTime;
    TIME_FIELDS TimeFields;

    KeQuerySystemTime(&SystemTime);

    RtlTimeToTimeFields(&SystemTime,&TimeFields);

    lpSystemTime->wYear         = TimeFields.Year        ;
    lpSystemTime->wMonth        = TimeFields.Month       ;
    lpSystemTime->wDayOfWeek    = TimeFields.Weekday     ;
    lpSystemTime->wDay          = TimeFields.Day         ;
    lpSystemTime->wHour         = TimeFields.Hour        ;
    lpSystemTime->wMinute       = TimeFields.Minute      ;
    lpSystemTime->wSecond       = TimeFields.Second      ;
    lpSystemTime->wMilliseconds = TimeFields.Milliseconds;
}

// Address: 0x00147748
// Status: matching
DWORD WINAPI GetTickCount(VOID)
{
    return *KeTickCount;
}

// Address: 0x00147750
// Status: matching
BOOL APIENTRY FileTimeToSystemTime(
    CONST FILETIME *lpFileTime,
    LPSYSTEMTIME lpSystemTime)
{
    LARGE_INTEGER FileTime;
    TIME_FIELDS TimeFields;

    FileTime.LowPart = lpFileTime->dwLowDateTime;
    FileTime.HighPart = lpFileTime->dwHighDateTime;

    RtlTimeToTimeFields(&FileTime, &TimeFields);

    lpSystemTime->wYear         = TimeFields.Year        ;
    lpSystemTime->wMonth        = TimeFields.Month       ;
    lpSystemTime->wDay          = TimeFields.Day         ;
    lpSystemTime->wDayOfWeek    = TimeFields.Weekday     ;
    lpSystemTime->wHour         = TimeFields.Hour        ;
    lpSystemTime->wMinute       = TimeFields.Minute      ;
    lpSystemTime->wSecond       = TimeFields.Second      ;
    lpSystemTime->wMilliseconds = TimeFields.Milliseconds;

    return TRUE;
}

// Address: 0x001477BB
// Status: matching
BOOL APIENTRY SystemTimeToFileTime(
    CONST SYSTEMTIME *lpSystemTime,
    LPFILETIME lpFileTime)
{
    TIME_FIELDS TimeFields;
    LARGE_INTEGER FileTime;

    TimeFields.Year         = lpSystemTime->wYear        ;
    TimeFields.Month        = lpSystemTime->wMonth       ;
    TimeFields.Day          = lpSystemTime->wDay         ;
    TimeFields.Hour         = lpSystemTime->wHour        ;
    TimeFields.Minute       = lpSystemTime->wMinute      ;
    TimeFields.Second       = lpSystemTime->wSecond      ;
    TimeFields.Milliseconds = lpSystemTime->wMilliseconds;

    if ( !RtlTimeFieldsToTime(&TimeFields,&FileTime)) {
        XapiSetLastNTError(STATUS_INVALID_PARAMETER);
        return FALSE;
        }
    else {
        lpFileTime->dwLowDateTime = FileTime.LowPart;
        lpFileTime->dwHighDateTime = FileTime.HighPart;
        return TRUE;
        }
}

// Not in the image: unused, dropped by /OPT:REF (in xapilib's datetime.obj).
LONG
APIENTRY
CompareFileTime(
    CONST FILETIME *lpFileTime1,
    CONST FILETIME *lpFileTime2
    )
{
    ULARGE_INTEGER FileTime1;
    ULARGE_INTEGER FileTime2;

    FileTime1.LowPart = lpFileTime1->dwLowDateTime;
    FileTime1.HighPart = lpFileTime1->dwHighDateTime;
    FileTime2.LowPart = lpFileTime2->dwLowDateTime;
    FileTime2.HighPart = lpFileTime2->dwHighDateTime;

    if (FileTime1.QuadPart < FileTime2.QuadPart) {
        return( -1 );
        }
    else
    if (FileTime1.QuadPart > FileTime2.QuadPart) {
        return( 1 );
        }
    else {
        return( 0 );
        }
}

// Address: 0x00147830
// Status: matching
BOOLEAN RtlpCutoverTimeToSystemTime(
    PSYSTEMTIME CutoverTime,
    PLARGE_INTEGER SystemTime,
    PLARGE_INTEGER CurrentSystemTime,
    BOOLEAN ThisYear)
{
    SYSTEMTIME stCurrentSystemTime;

    FileTimeToSystemTime((PFILETIME) CurrentSystemTime, &stCurrentSystemTime);

    if ( CutoverTime->wYear ) {

        if ( !SystemTimeToFileTime(CutoverTime,(PFILETIME) SystemTime) ) {
            return FALSE;
            }

        if (SystemTime->QuadPart < CurrentSystemTime->QuadPart) {
            return FALSE;
            }
        return TRUE;
        }
    else {
        TIME_FIELDS WorkingTimeField;
        TIME_FIELDS ScratchTimeField;
        LARGE_INTEGER ScratchTime;
        CSHORT BestWeekdayDate;
        CSHORT WorkingWeekdayNumber;
        CSHORT TargetWeekdayNumber;
        CSHORT TargetYear;
        CSHORT TargetMonth;
        CSHORT TargetWeekday;
        BOOLEAN MonthMatches;

        TargetWeekdayNumber = CutoverTime->wDay;
        if ( TargetWeekdayNumber > 5 || TargetWeekdayNumber == 0 ) {
            return FALSE;
            }
        TargetWeekday = CutoverTime->wDayOfWeek;
        TargetMonth = CutoverTime->wMonth;

        MonthMatches = FALSE;
        if ( !ThisYear ) {
            if ( TargetMonth < stCurrentSystemTime.wMonth ) {
                TargetYear = stCurrentSystemTime.wYear + 1;
                }
            else if ( TargetMonth > stCurrentSystemTime.wMonth ) {
                TargetYear = stCurrentSystemTime.wYear;
                }
            else {
                TargetYear = stCurrentSystemTime.wYear;
                MonthMatches = TRUE;
                }
            }
        else {
            TargetYear = stCurrentSystemTime.wYear;
            }

try_next_year:
        BestWeekdayDate = 0;
        WorkingTimeField.Year = TargetYear;
        WorkingTimeField.Month = TargetMonth;
        WorkingTimeField.Day = 1;
        WorkingTimeField.Hour = CutoverTime->wHour;
        WorkingTimeField.Minute = CutoverTime->wMinute;
        WorkingTimeField.Second = CutoverTime->wSecond;
        WorkingTimeField.Milliseconds = CutoverTime->wMilliseconds;
        WorkingTimeField.Weekday = 0;

        if ( !RtlTimeFieldsToTime(&WorkingTimeField,&ScratchTime) ) {
            return FALSE;
            }

        RtlTimeToTimeFields(&ScratchTime,&ScratchTimeField);

        if ( ScratchTimeField.Weekday > TargetWeekday ) {
            WorkingTimeField.Day += (7-(ScratchTimeField.Weekday - TargetWeekday));
            }
        else if ( ScratchTimeField.Weekday < TargetWeekday ) {
            WorkingTimeField.Day += (TargetWeekday - ScratchTimeField.Weekday);
            }

        BestWeekdayDate = WorkingTimeField.Day;
        WorkingWeekdayNumber = 1;

        while ( WorkingWeekdayNumber < TargetWeekdayNumber ) {
            WorkingTimeField.Day += 7;
            if ( !RtlTimeFieldsToTime(&WorkingTimeField,&ScratchTime) ) {
                break;
                }
            RtlTimeToTimeFields(&ScratchTime,&ScratchTimeField);
            WorkingWeekdayNumber++;
            BestWeekdayDate = ScratchTimeField.Day;
            }

        WorkingTimeField.Day = BestWeekdayDate;
        if ( !RtlTimeFieldsToTime(&WorkingTimeField,&ScratchTime) ) {
            return FALSE;
            }

        if ( MonthMatches ) {
            if ( WorkingTimeField.Day < stCurrentSystemTime.wDay ) {
                MonthMatches = FALSE;
                TargetYear++;
                goto try_next_year;
                }

            if ( WorkingTimeField.Day == stCurrentSystemTime.wDay ) {
                if (ScratchTime.QuadPart < CurrentSystemTime->QuadPart) {
                    MonthMatches = FALSE;
                    TargetYear++;
                    goto try_next_year;
                    }
                }
            }

        *SystemTime = ScratchTime;
        return TRUE;
        }
}

// Address: 0x00147A3A
// Status: matching
DWORD WINAPI GetTimeZoneInformation(LPTIME_ZONE_INFORMATION lpTimeZoneInformation)
{
    DWORD dwStatus;
    DWORD dwRet = TIME_ZONE_ID_UNKNOWN;
    BOOL fUseDST;
    LARGE_INTEGER StandardTime, DaylightTime, CurrentUniversalTime;
    LARGE_INTEGER TimeZoneBias;
    LARGE_INTEGER NewTimeZoneBias;
    LARGE_INTEGER LocalCustomBias;
    LARGE_INTEGER UtcStandardTime;
    LARGE_INTEGER UtcDaylightTime;

    dwStatus = XapipQueryTimeZoneInformation(lpTimeZoneInformation, &fUseDST);
    if (0 != dwStatus)
    {
        SetLastError(dwStatus);
        return 0xffffffff;
    }

    if (!fUseDST)
    {
        lpTimeZoneInformation->StandardBias = 0;
        RtlZeroMemory(&(lpTimeZoneInformation->StandardDate),
                      sizeof(lpTimeZoneInformation->StandardDate));
        lpTimeZoneInformation->DaylightBias = 0;
        RtlZeroMemory(&(lpTimeZoneInformation->DaylightDate),
                      sizeof(lpTimeZoneInformation->DaylightDate));
        RtlZeroMemory(lpTimeZoneInformation->DaylightName,
                      sizeof(lpTimeZoneInformation->DaylightName));
    }

    KeQuerySystemTime(&CurrentUniversalTime);

    if (lpTimeZoneInformation->StandardDate.wMonth &&
        lpTimeZoneInformation->DaylightDate.wMonth &&
        RtlpCutoverTimeToSystemTime(
                &(lpTimeZoneInformation->StandardDate),
                &StandardTime,
                &CurrentUniversalTime,
                TRUE) &&
        RtlpCutoverTimeToSystemTime(
                &(lpTimeZoneInformation->DaylightDate),
                &DaylightTime,
                &CurrentUniversalTime,
                TRUE))
    {
        NewTimeZoneBias.QuadPart = Int32x32To64(lpTimeZoneInformation->Bias*60, 10000000);

        LocalCustomBias.QuadPart = Int32x32To64(lpTimeZoneInformation->StandardBias*60, 10000000);
        TimeZoneBias.QuadPart = NewTimeZoneBias.QuadPart + LocalCustomBias.QuadPart;
        UtcDaylightTime.QuadPart = DaylightTime.QuadPart + TimeZoneBias.QuadPart;

        LocalCustomBias.QuadPart = Int32x32To64(lpTimeZoneInformation->DaylightBias*60, 10000000);
        TimeZoneBias.QuadPart = NewTimeZoneBias.QuadPart + LocalCustomBias.QuadPart;
        UtcStandardTime.QuadPart = StandardTime.QuadPart + TimeZoneBias.QuadPart;

        if (UtcDaylightTime.QuadPart < UtcStandardTime.QuadPart)
        {
            if ( (CurrentUniversalTime.QuadPart >= UtcDaylightTime.QuadPart) &&
                 (CurrentUniversalTime.QuadPart < UtcStandardTime.QuadPart) )
            {
                dwRet = TIME_ZONE_ID_DAYLIGHT;
            }
            else
            {
                dwRet = TIME_ZONE_ID_STANDARD;
            }
        }
        else
        {
            if ( (CurrentUniversalTime.QuadPart >= UtcStandardTime.QuadPart) &&
                 (CurrentUniversalTime.QuadPart < UtcDaylightTime.QuadPart) )
            {
                dwRet = TIME_ZONE_ID_STANDARD;
            }
            else
            {
                dwRet = TIME_ZONE_ID_DAYLIGHT;
            }
        }
    }

    return dwRet;
}

// Address: 0x00147B96
// Status: matching
VOID XapipGetTimeZoneBias(LARGE_INTEGER* bias)
{
    TIME_ZONE_INFORMATION tzinfo;
    LONG tzbias;

    switch (GetTimeZoneInformation(&tzinfo)) {
    case TIME_ZONE_ID_UNKNOWN:
        tzbias = tzinfo.Bias;
        break;
    case TIME_ZONE_ID_STANDARD:
        tzbias = tzinfo.Bias + tzinfo.StandardBias;
        break;
    case TIME_ZONE_ID_DAYLIGHT:
        tzbias = tzinfo.Bias + tzinfo.DaylightBias;
        break;
    default:
        tzbias = 0;
        break;
    }

    bias->QuadPart = Int32x32To64(tzbias * 60, 10000000);
}

// Address: 0x00147BEC
// Status: matching
VOID WINAPI GetLocalTime(LPSYSTEMTIME lpLocalTime)
{
    LARGE_INTEGER LocalTime;
    LARGE_INTEGER SystemTime;
    LARGE_INTEGER Bias;
    TIME_FIELDS TimeFields;

    KeQuerySystemTime(&SystemTime);
    XapipGetTimeZoneBias(&Bias);
    LocalTime.QuadPart = SystemTime.QuadPart - Bias.QuadPart;

    RtlTimeToTimeFields(&LocalTime,&TimeFields);

    lpLocalTime->wYear         = TimeFields.Year        ;
    lpLocalTime->wMonth        = TimeFields.Month       ;
    lpLocalTime->wDayOfWeek    = TimeFields.Weekday     ;
    lpLocalTime->wDay          = TimeFields.Day         ;
    lpLocalTime->wHour         = TimeFields.Hour        ;
    lpLocalTime->wMinute       = TimeFields.Minute      ;
    lpLocalTime->wSecond       = TimeFields.Second      ;
    lpLocalTime->wMilliseconds = TimeFields.Milliseconds;
}

// Not in the image: unused, dropped by /OPT:REF (in xapilib's datetime.obj).
BOOL
WINAPI
FileTimeToLocalFileTime(
    CONST FILETIME *lpFileTime,
    LPFILETIME lpLocalFileTime
    )
{
    LARGE_INTEGER FileTime;
    LARGE_INTEGER LocalFileTime;
    LARGE_INTEGER Bias;

    XapipGetTimeZoneBias(&Bias);

    FileTime.LowPart = lpFileTime->dwLowDateTime;
    FileTime.HighPart = lpFileTime->dwHighDateTime;
    LocalFileTime.QuadPart = FileTime.QuadPart - Bias.QuadPart;
    lpLocalFileTime->dwLowDateTime = LocalFileTime.LowPart;
    lpLocalFileTime->dwHighDateTime = LocalFileTime.HighPart;
    return TRUE;
}

// Not in the image: unused, dropped by /OPT:REF (in xapilib's datetime.obj).
BOOL
WINAPI
LocalFileTimeToFileTime(
    CONST FILETIME *lpLocalFileTime,
    LPFILETIME lpFileTime
    )
{
    LARGE_INTEGER FileTime;
    LARGE_INTEGER LocalFileTime;
    LARGE_INTEGER Bias;

    XapipGetTimeZoneBias(&Bias);

    LocalFileTime.LowPart = lpLocalFileTime->dwLowDateTime;
    LocalFileTime.HighPart = lpLocalFileTime->dwHighDateTime;
    FileTime.QuadPart = LocalFileTime.QuadPart + Bias.QuadPart;
    lpFileTime->dwLowDateTime = FileTime.LowPart;
    lpFileTime->dwHighDateTime = FileTime.HighPart;
    return TRUE;
}
