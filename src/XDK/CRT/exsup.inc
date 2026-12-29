; The structures and constants of the frame handlers of __try (exsup.asm, exsup3.asm): the registration record a
; function links into the exception list, the scope table it points to, and the exception dispatcher's values.

        option  oldstructs              ; a field's name is its offset

; EXCEPTION_RECORD, as far as the handlers read it
_EXCEPTION_RECORD struc
exception_number        dd      ?
exception_flags         dd      ?
_EXCEPTION_RECORD ends

EXCEPTION_UNWINDING             equ     2
EXCEPTION_EXIT_UNWIND           equ     4
EXCEPTION_UNWIND_CONTEXT        equ     EXCEPTION_UNWINDING or EXCEPTION_EXIT_UNWIND

; What a handler returns to the dispatcher
DISPOSITION_DISMISS             equ     0
DISPOSITION_CONTINUE_SEARCH     equ     1
DISPOSITION_COLLIDED_UNWIND     equ     3

; The registration record of a frame
_EXCEPTION_REGISTRATION struc
prev                    dd      ?
handler                 dd      ?
scopetable              dd      ?
trylevel                dd      ?
_ebp                    dd      ?
_EXCEPTION_REGISTRATION ends

FRAME_EBP_OFFSET                equ     _ebp

TRYLEVEL_NONE                   equ     -1
TRYLEVEL_INVALID                equ     -2

; One __try of a function
_SCOPETABLE_ENTRY struc
enclosing_level         dd      ?
filter                  dd      ?
specific_handler        dd      ?
_SCOPETABLE_ENTRY ends

; Where control goes next, for the debugger
_NLG_INFO struc
dwSig                   dd      ?
uoffDestination         dd      ?
dwCode                  dd      ?
uoffFramePointer        dd      ?
_NLG_INFO ends

NLG_MAGIC                       equ     019930520h
