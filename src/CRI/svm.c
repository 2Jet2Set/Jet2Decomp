// CompileFlags: /O2 /Gy
/* CRI's server manager (SVM): svm.obj of the CRI ADX library. Server functions are registered by server id, four
   slots each, and run by SVM_ExecSvrFunc; a pair of lock and unlock functions brackets the changes of the table. */
#include "cri.h"
#include <stdarg.h>

extern void *memset(void *, int, unsigned int);
#pragma intrinsic(memset)
extern char *strncpy(char *, const char *, unsigned int);
extern char *strncat(char *, const char *, unsigned int);
extern unsigned int strlen(const char *);
#pragma intrinsic(strlen)
extern int __cdecl vsprintf(char *, const char *, va_list);

typedef struct {
	void (*func)(void *obj);
	void *obj;
} SVM_CB;

typedef struct {
	void (*func)(void *obj, char *msg);
	void *obj;
} SVM_ERRCB;

typedef struct {
	Sint32 (*func)(void *obj);
	void *obj;
} SVM_SVR;

// Set while a function of the server runs. Volatile, as the counters below and adx_mwin.c's flags are, for the other
// threads: in SVM_ExecSvrFunc the flag goes up ahead of the push of the argument, and in SVM_Init the counters' loop
// stays a loop.
// Address: 0x002727A0
volatile Sint32 svm_svr_exec_flag[7];

// Address: 0x002727C0
char svmerr_msg[256];

// Address: 0x002728C0
volatile Sint32 svm_exec_cnt[7];

// Address: 0x002615E8
static SVM_CB svm_lock_func = {0};

// Address: 0x002615F0
static SVM_CB svm_unlock_func = {0};

// Address: 0x002615F8
static SVM_SVR svm_svr_ftbl[7][4] = {0};

// Address: 0x002616D8
static SVM_ERRCB svm_err_func = {0};

// Address: 0x002616E0
static SVM_CB svm_goto_border_func[7] = {0};

extern Sint32 svm_init_level;

// Address: 0x00141B60
// Status: matching
void SVM_Lock(void)
{
	if (svm_lock_func.func != 0)
		svm_lock_func.func(svm_lock_func.obj);
}

// Address: 0x00141B80
// Status: matching
void SVM_Unlock(void)
{
	if (svm_unlock_func.func != 0)
		svm_unlock_func.func(svm_unlock_func.obj);
}

// Address: 0x00141BA0
// Status: matching
// Symbol: _SVM_CallErr
void SVM_CallErr(const char *fmt, ...)
{
	va_list args;
	memset(svmerr_msg, 0, sizeof(svmerr_msg));
	va_start(args, fmt);
	vsprintf(svmerr_msg, fmt, args);
	if (svm_err_func.func != 0)
		svm_err_func.func(svm_err_func.obj, svmerr_msg);
}

// Address: 0x00141BF0
// Status: matching
void SVM_CallErr1(const char *msg)
{
	strncpy(svmerr_msg, msg, 255);
	if (svm_err_func.func != 0)
		svm_err_func.func(svm_err_func.obj, svmerr_msg);
}

// Not in the image: unused, dropped by /OPT:REF.
void SVM_CallErr2(const char *msg1, const char *msg2)
{
	strncpy(svmerr_msg, msg1, 255);
	strncat(svmerr_msg, msg2, 255);
	if (svm_err_func.func != 0)
		svm_err_func.func(svm_err_func.obj, svmerr_msg);
}

// Not in the image: unused, dropped by /OPT:REF (in CRI's svm.obj). The same function as ADXERR_ItoA.
void SVM_ItoA(Sint32 n, char *str, Sint32 size)
{
	static char buf[32] = {0};
	Sint32 i;
	Sint32 len;
	for (i = 0; i < 32; i++) {
		str[i] = (char)(n % 10);
		n /= 10;
		if (n == 0) {
			str[i] = 0;
			break;
		}
	}
	len = strlen(buf);
	if (len >= size - 1)
		len = size - 1;
	for (i = 0; i < len; i++)
		str[i] = buf[len - 1 - i];
	str[i] = 0;
}

// Not in the image: unused, dropped by /OPT:REF.
void SVM_ItoA2(Sint32 a, Sint32 b, char *str, Sint32 size)
{
	SVM_ItoA(a, str, size);
	strncat(str, " ", size - strlen(str) - 1);
	SVM_ItoA(b, str + strlen(str), 4 - strlen(str));
}

// Address: 0x00141C30
// Status: matching
Sint32 SVM_SetCbSvr(Sint32 id, Sint32 (*func)(void *obj), void *obj)
{
	Sint32 i;
	SVM_SVR *p;
	SVM_Lock();
	i = 0;
	p = svm_svr_ftbl[id];
	for (; i < 4; i++, p++) {
		if (p->func == 0) {
			p->func = func;
			p->obj = obj;
			break;
		}
	}
	if (i == 4)
		SVM_CallErr1("1051001:SVM_SetCbSvr:too many server function");
	SVM_Unlock();
	if (i == 4)
		return -1;
	return i;
}

// Address: 0x00141CD0
// Status: matching
void SVM_DelCbSvr(Sint32 id, Sint32 handle)
{
	if (handle < 0 || handle >= 4)
		SVM_CallErr1("1051002:SVM_DelCbSvr:illegal id");
	SVM_Lock();
	svm_svr_ftbl[id][handle].func = 0;
	svm_svr_ftbl[id][handle].obj = 0;
	SVM_Unlock();
}

// Address: 0x00141D60
// Status: matching
void SVM_SetCbBdr(Sint32 id, void (*func)(void *obj), void *obj)
{
	SVM_Lock();
	svm_goto_border_func[id].func = func;
	svm_goto_border_func[id].obj = obj;
	SVM_Unlock();
}

// Not in the image: unused, dropped by /OPT:REF.
void SVM_SetCbErr(void (*func)(void *obj, char *msg), void *obj)
{
	SVM_Lock();
	svm_err_func.func = func;
	svm_err_func.obj = obj;
	SVM_Unlock();
}

// Address: 0x00141DB0
// Status: matching
void SVM_SetCbLock(void (*func)(void *obj), void *obj)
{
	svm_lock_func.func = func;
	svm_lock_func.obj = obj;
}

// Address: 0x00141DD0
// Status: matching
void SVM_SetCbUnlock(void (*func)(void *obj), void *obj)
{
	svm_unlock_func.func = func;
	svm_unlock_func.obj = obj;
}

// Address: 0x00141DF0
// Status: matching
Sint32 SVM_ExecSvrFunc(Sint32 id)
{
	Sint32 i;
	Sint32 r = 0;
	for (i = 0; i < 4; i++) {
		if (svm_svr_ftbl[id][i].func != 0) {
			svm_svr_exec_flag[id] = 1;
			r |= svm_svr_ftbl[id][i].func(svm_svr_ftbl[id][i].obj);
			svm_svr_exec_flag[id] = 0;
		}
	}
	svm_exec_cnt[id]++;
	return r;
}

// Runs one callback of a server.
Sint32 SVM_ExecSvrFuncId(Sint32 id, Sint32 no)
{
	Sint32 r = 0;
	if (svm_svr_ftbl[id][no].func != 0)
		r = svm_svr_ftbl[id][no].func(svm_svr_ftbl[id][no].obj);
	return r;
}

// Address: 0x00141E50
// Status: matching
Sint32 SVM_ExecSvrVsync0(void)
{
	return SVM_ExecSvrFuncId(2, 0);
}

// Address: 0x00141E70
// Status: matching
Sint32 SVM_ExecSvrVsync1(void)
{
	return SVM_ExecSvrFuncId(2, 1);
}

// Address: 0x00141E90
// Status: matching
Sint32 SVM_ExecSvrMwIdle(void)
{
	return SVM_ExecSvrFunc(5);
}

// Not in the image: unused, dropped by /OPT:REF.
void svm_reset_variable(void)
{
	Sint32 i;
	memset((void *)svm_svr_exec_flag, 0, sizeof(svm_svr_exec_flag));
	memset(&svm_lock_func, 0, sizeof(svm_lock_func));
	memset(&svm_unlock_func, 0, sizeof(svm_unlock_func));
	for (i = 0; i < 4; i++)
		svm_exec_cnt[i] = 0;
}

// Address: 0x00141EA0
// Status: matching
void SVM_Init(void)
{
	Sint32 i;
	if (svm_init_level == 0) {
		memset((void *)svm_svr_exec_flag, 0, sizeof(svm_svr_exec_flag));
		memset(&svm_lock_func, 0, sizeof(svm_lock_func));
		memset(&svm_unlock_func, 0, sizeof(svm_unlock_func));
		for (i = 0; i < 4; i++)
			svm_exec_cnt[i] = 0;
	}
	svm_init_level++;
}

// Address: 0x00141F00
// Status: matching
void SVM_Finish(void)
{
	svm_init_level--;
}

// Address: 0x00261738
Sint32 svm_init_level = 0;

extern char * const volatile svm_build;
// Address: 0x001DFECC
char * const volatile svm_build = "\nSVM/XB Ver.1.06 Build:Dec 10 2001 17:51:36\n";

