/* JSRF Decompilation: XDK/CRT/mtdll.h
The per-thread data of the multithread CRT: the _XBOX x86 part of mtdll.h. _getptd (tidtable.c) hands out the block of the current thread.
*/

#ifndef _INC_MTDLL
#define _INC_MTDLL

#include <stdio.h>

#ifdef __cplusplus
extern "C" {
#endif

#ifndef _UINTPTR_T_DEFINED
typedef unsigned int uintptr_t;
#define _UINTPTR_T_DEFINED
#endif

#ifndef _WCHAR_T_DEFINED
typedef unsigned short wchar_t;
#define _WCHAR_T_DEFINED
#endif

// The locks of _lock and _unlock (mlock.c)
#define _SIGNAL_LOCK      0  // lock for signal()
#define _IOB_SCAN_LOCK    1  // _iob[] table lock
#define _TMPNAM_LOCK      2  // lock global tempnam variables
#define _CONIO_LOCK       3  // lock for conio routines
#define _HEAP_LOCK        4  // lock for heap allocator routines
#define _UNDNAME_LOCK     5  // lock for unDName() routine
#define _TIME_LOCK        6  // lock for time functions
#define _ENV_LOCK         7  // lock for environment variables
#define _EXIT_LOCK1       8  // lock #1 for exit code
#define _POPEN_LOCK       9  // lock for _popen/_pclose database
#define _LOCKTAB_LOCK    10  // lock to protect semaphore lock table
#define _OSFHND_LOCK     11  // lock to protect _osfhnd array
#define _SETLOCALE_LOCK  12  // lock for locale handles, etc.
#define _MB_CP_LOCK      13  // lock for multibyte code page
#define _TYPEINFO_LOCK   14  // lock for type_info access
#define _DEBUG_LOCK      15  // lock for debug global structs

#define _STREAM_LOCKS    16  // table of stream locks
#define _LAST_STREAM_LOCK  (_STREAM_LOCKS + 19)  // the last stream lock, of _iob[19]
#define _TOTAL_LOCKS       (_LAST_STREAM_LOCK + 1)

#define _CRT_SPINCOUNT   4000

void __cdecl _lock(int);
void __cdecl _unlock(int);
int  __cdecl _mtinitlocknum(int);

#define _mlock(l)   _lock(l)
#define _munlock(l) _unlock(l)

// The locks of a stream and of a low-level file handle (file.c, osfinfo.c)
void __cdecl _lock_file(FILE *);
void __cdecl _lock_file2(int, void *);
void __cdecl _unlock_file(FILE *);
void __cdecl _unlock_file2(int, void *);
int  __cdecl _lock_fhandle(int);
void __cdecl _unlock_fhandle(int);

#define _lock_str(s)        _lock_file(s)
#define _lock_str2(i, s)    _lock_file2(i, s)
#define _unlock_str(s)      _unlock_file(s)
#define _unlock_str2(i, s)  _unlock_file2(i, s)
#define _lock_fh(fh)        _lock_fhandle(fh)
#define _unlock_fh(fh)      _unlock_fhandle(fh)

// The multibyte code page of a thread (mbctype.c fills it in)
typedef struct threadmbcinfostruct {
	int            refcount;
	int            mbcodepage;
	int            ismbcodepage;
	int            mblcid;
	unsigned short mbulinfo[6];
	char           mbctype[257];
	char           mbcasemap[256];
} threadmbcinfo;
typedef threadmbcinfo * pthreadmbcinfo;

// Structure for each thread's data
struct _tiddata {
	unsigned long    _tid;             // thread ID
	uintptr_t        _thandle;         // thread handle
	int              _terrno;          // errno value
	unsigned long    _tdoserrno;       // _doserrno value
	unsigned int     _fpds;            // Floating Point data segment
	unsigned long    _holdrand;        // rand() seed value
	char           * _token;           // ptr to strtok() token
	wchar_t        * _wtoken;          // ptr to wcstok() token
	unsigned char  * _mtoken;          // ptr to _mbstok() token
	// following pointers get malloc'd at runtime
	char           * _errmsg;          // ptr to strerror()/_strerror() buff
	wchar_t        * _werrmsg;         // ptr to _wcserror()/__wcserror() buff
	char           * _namebuf0;        // ptr to tmpnam() buffer
	wchar_t        * _wnamebuf0;       // ptr to _wtmpnam() buffer
	char           * _namebuf1;        // ptr to tmpfile() buffer
	wchar_t        * _wnamebuf1;       // ptr to _wtmpfile() buffer
	char           * _asctimebuf;      // ptr to asctime() buffer
	wchar_t        * _wasctimebuf;     // ptr to _wasctime() buffer
	void           * _gmtimebuf;       // ptr to gmtime() structure
	char           * _cvtbuf;          // ptr to ecvt()/fcvt buffer
	// following fields are needed by _beginthread code
	void           * _initaddr;        // initial user thread address
	void           * _initarg;         // initial user thread argument
	// following three fields are needed to support signal handling and runtime errors
	void           * _pxcptacttab;     // ptr to exception-action table
	void           * _tpxcptinfoptrs;  // ptr to exception info pointers
	int              _tfpecode;        // float point exception code
	// pointer to the copy of the multibyte character information used by the thread
	pthreadmbcinfo   ptmbcinfo;
	// following field is needed by NLG routines
	unsigned long    _NLG_dwCode;
	// Per-thread data needed by C++ exception handling
	void           * _terminate;       // terminate() routine
	void           * _unexpected;      // unexpected() routine
	void           * _translator;      // S.E. translator
	void           * _curexception;    // current exception
	void           * _curcontext;      // current exception context
	int              _ProcessingThrow; // for uncaught_exception
	void           * _pFrameInfoChain;
};
typedef struct _tiddata * _ptiddata;

_ptiddata __cdecl _getptd(void);  // return address of per-thread CRT data
void __cdecl _freeptd(_ptiddata); // free up a per-thread CRT data block
void __cdecl _initptd(_ptiddata); // initialize a per-thread CRT data block
int  __cdecl _mtinit(void);
void __cdecl _mtterm(void);
void __cdecl _mtdeletelocks(void);

extern pthreadmbcinfo __ptmbcinfo; // the current multibyte code page (mbctype.c)

#ifdef __cplusplus
}
#endif

#endif
