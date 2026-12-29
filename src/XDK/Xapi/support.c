// CompileFlags: /O1giy /Gz /Gy
/* XAPI support.c: object attribute and timeout helpers.
   support.c. */
#include "fold_support.h"
#include "xapip.h"

// Address: 0x0014A879
// Status: matching
POBJECT_ATTRIBUTES NTAPI XapiFormatObjectAttributes(
    POBJECT_ATTRIBUTES ObjectAttributes,
    POBJECT_STRING ObjectName,
    PCOSTR lpName)
{
    RtlInitObjectString(ObjectName, lpName);
    InitializeObjectAttributes(
        ObjectAttributes,
        ObjectName,
        OBJ_OPENIF,
        ObWin32NamedObjectsDirectory(),
        NULL
        );
    return ObjectAttributes;
}

// Address: 0x0014A8A1
// Status: matching
PLARGE_INTEGER NTAPI XapiFormatTimeOut(PLARGE_INTEGER TimeOut, DWORD Milliseconds)
{
    if ( (LONG) Milliseconds == -1 ) {
        return( NULL );
        }
    TimeOut->QuadPart = UInt32x32To64( Milliseconds, 10000 );
    TimeOut->QuadPart *= -1;
    return TimeOut;
}
