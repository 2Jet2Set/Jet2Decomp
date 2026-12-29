/* JSRF Decompilation: XDK/CRT/trnsctrl.h
Routines that do special transfer of control, and the chain of catch frames: the x86 part of
trnsctrl.h. They are defined in trnsctrl.cpp.
*/

#ifndef _INC_TRNSCTRL
#define _INC_TRNSCTRL

#include "oscalls.h"
#include "ehdata.h"

// For calling funclets (including the catch)
extern "C" void * __stdcall _CallSettingFrame(void *, EHRegistrationNode *, unsigned long);
extern void __stdcall _JumpToContinuation(void *, EHRegistrationNode *);

// For calling member functions
extern void __stdcall _CallMemberFunction0(void * pthis, void * pmfn);
extern void __stdcall _CallMemberFunction1(void * pthis, void * pmfn, void * pthat);
extern void __stdcall _CallMemberFunction2(void * pthis, void * pmfn, void * pthat, int val2);

// Call RtlUnwind in a returning fashion
extern void __stdcall _UnwindNestedFrames(EHRegistrationNode *, EHExceptionRecord *);

// Do the nitty-gritty of calling the catch block safely
void * _CallCatchBlock2(EHRegistrationNode *, FuncInfo *, void *, int, unsigned long);

// Link together all existing catch objects to determine when they should be destroyed
typedef struct FrameInfo {
	void             * pExceptionObject;
	struct FrameInfo * pNext;
} FRAMEINFO;

extern FRAMEINFO * _CreateFrameInfo(FRAMEINFO *, void *);
extern int IsExceptionObjectToBeDestroyed(void *);
extern void _FindAndUnlinkFrame(FRAMEINFO *);

// Ditto the SE translator
int _CallSETranslator(EHExceptionRecord *, EHRegistrationNode *, void *, DispatcherContext *, FuncInfo *, int, EHRegistrationNode *);

// The frame handler and its unwinding of a frame (frame.cpp)
extern "C" EXCEPTION_DISPOSITION __cdecl __InternalCxxFrameHandler(EHExceptionRecord *, EHRegistrationNode *, void *, DispatcherContext *,
	FuncInfo *, int, EHRegistrationNode *, unsigned char);
extern "C" void __FrameUnwindToState(EHRegistrationNode *, DispatcherContext *, FuncInfo *, __ehstate_t);

extern TryBlockMapEntry * _GetRangeOfTrysToCheck(FuncInfo *, int, __ehstate_t, unsigned *, unsigned *);

#endif
