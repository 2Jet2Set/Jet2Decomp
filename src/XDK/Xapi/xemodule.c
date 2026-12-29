// CompileFlags: /O1giy /Gz /Gy
/* XAPI xemodule.c: XBE section access.
   xemodule.c.
   Retail: RIP_ON_NOT_TRUE compiles to nothing. XLoadSectionA and XFreeSectionA
   are not linked into the title. */
#include "fold_xemodule.h"
#include "xapip.h"

// Address: 0x0014B6C4
// Status: matching
HANDLE WINAPI XGetSectionHandleA(LPCSTR lpSectionName)
{
    STRING SearchString;
    PXBEIMAGE_SECTION Section;
    PXBEIMAGE_SECTION EndingSection;
    STRING SectionName;

    RtlInitAnsiString(&SearchString, lpSectionName);

    Section = XeImageHeader()->SectionHeaders;
    EndingSection = Section + XeImageHeader()->NumberOfSections;

    while (Section < EndingSection) {

        RtlInitAnsiString(&SectionName, Section->SectionName);

        if (RtlEqualString(&SearchString, &SectionName, TRUE)) {
            return (HANDLE)Section;
        }

        Section++;
    }

    SetLastError(ERROR_NOT_FOUND);

    return INVALID_HANDLE_VALUE;
}

// Address: 0x0014B72B
// Status: matching
LPVOID WINAPI XLoadSectionByHandle(HANDLE hSection)
{
    NTSTATUS status;
    PXBEIMAGE_SECTION Section;

    Section = (PXBEIMAGE_SECTION)hSection;

    status = XeLoadSection(Section);

    if (!NT_SUCCESS(status)) {
        XapiSetLastNTError(status);
        return NULL;
    }

    return (LPVOID)Section->VirtualAddress;
}

// Address: 0x0014B74C
// Status: matching
BOOL WINAPI XFreeSectionByHandle(HANDLE hSection)
{
    NTSTATUS status;
    PXBEIMAGE_SECTION Section;

    Section = (PXBEIMAGE_SECTION)hSection;

    status = XeUnloadSection(Section);

    if (!NT_SUCCESS(status)) {
        XapiSetLastNTError(status);
        return FALSE;
    }

    return TRUE;
}

// Not in the image: unused, dropped by /OPT:REF (in xapilib's xemodule.obj).
LPVOID WINAPI XLoadSection(LPCSTR lpSectionName)
{
    HANDLE hSection;

    hSection = XGetSectionHandle(lpSectionName);

    if (hSection != INVALID_HANDLE_VALUE) {
        return XLoadSectionByHandle(hSection);
    } else {
        return NULL;
    }
}

// Not in the image: unused, dropped by /OPT:REF (in xapilib's xemodule.obj).
BOOL WINAPI XFreeSection(LPCSTR lpSectionName)
{
    HANDLE hSection;

    hSection = XGetSectionHandle(lpSectionName);

    if (hSection != INVALID_HANDLE_VALUE) {
        return XFreeSectionByHandle(hSection);
    } else {
        return FALSE;
    }
}

// Address: 0x0014B76A
// Status: matching
DWORD WINAPI XGetSectionSize(HANDLE hSection)
{
    return ((PXBEIMAGE_SECTION)hSection)->VirtualSize;
}
