/* JSRF Decompilation: XDK/Xapi/xapi0.c
Entrypoint for Xbox programs.
Awkwardly, the placement in the .xbe suggests this is not part of the C runtime
(which is normally what provides mainCRTStartup()), but rather part of Xapi.
It's been named xapi0 in analogy to crt0 in a C runtime.
*/
#include "xapip.h"
#include "../dm.h"

// Every program is supposed to have a main(), so we can just assume its
// existence with a declaration here.  Interestingly, it's called with
// arguments here despite being declared without any on the developer's side.
int __cdecl main(
	int      argc,
	char * * argv,
	char * * envp
);

void __stdcall _cinit(void);
void __stdcall _rtinit(void);

DWORD __stdcall mainXapiStartup(LPVOID lpThreadParameter);

// Address: 0x00147FB4
// Status: matching
DWORD __stdcall mainXapiStartup(LPVOID lpThreadParameter) {
	XapiInitProcess();

	{
		/* Tell the debugger where some of our data is*/
		PDMXAPI pdmxapi;
		pdmxapi = DmGetCurrentXapi();
		if(pdmxapi) {
			extern __declspec(thread) DWORD XapiLastErrorCode;
			pdmxapi->LastErrorTlsOff = (ULONG_PTR)&XapiLastErrorCode -
				(ULONG_PTR)KeGetCurrentThread()->TlsData;
			pdmxapi->XapiStarted = TRUE;
		}
	}

	_rtinit();
	_cinit();

	main(0, NULL, NULL);

	XapiBootToDash(XLD_LAUNCH_DASHBOARD_ERROR, XLD_ERROR_INVALID_XBE, 0);

	return 0;
}

// Address: 0x00148023
// Status: matching
void mainCRTStartup(void) {
/* The true entrypoint of the game, spawning a thread for the rest to run in
The linker automatically sets this function to the entrypoint.
*/
	HANDLE thread;

	// Figure out available thread-local storage (used by CreateThread())
	XapiTlsSize = 4 + ((
		(_tls_used.EndAddressOfRawData - _tls_used.StartAddressOfRawData) +
		_tls_used.SizeOfZeroFill
	) + 15 & 0xFFFFFFF0); // Round up to nearest 0x10
	*(PULONG)_tls_used.AddressOfIndex = -(int)XapiTlsSize / (int)sizeof(ULONG);

	// Launch program as a thread
	thread = CreateThread(NULL, 0, mainXapiStartup, NULL, 0, NULL);

	// Boot back to dashboard with an error message if launching failed
	if (thread == NULL)
		XapiBootToDash(XLD_LAUNCH_DASHBOARD_ERROR, XLD_ERROR_INVALID_XBE, 0);

	CloseHandle(thread);
}
