// CompileFlags: /O2 /Ob0 /Gy
/* CRI's renderer errors (mwRnaErr): the error function, which mwRnaInit clears, and its call with a formatted
   message by mwRna (mw_rna.c) and mwDsOpenPort (mw_sdds.c). */
#include "fold_mw_rnaer.h"
#include "cri_ext.h"
#include <stdarg.h>

extern void (*mwg_rna_err_func)(void *obj, Char8 *msg);
extern void *mwg_rna_err_obj;
extern Char8 mwg_rna_err_msg[256];
extern int __cdecl vsprintf(char *, const char *, va_list);

// Address: 0x001431F0
// Status: matching
// Registers the error function and object (a null function clears both) and
// clears the message buffer.
void mwRnaErrEntryFunc(void (*func)(void *obj, Char8 *msg), void *obj)
{
	if (func == 0) {
		mwg_rna_err_func = 0;
		mwg_rna_err_obj = 0;
	} else {
		mwg_rna_err_func = func;
		mwg_rna_err_obj = obj;
	}
	memset(mwg_rna_err_msg, 0, sizeof(mwg_rna_err_msg));
}

// Address: 0x00143240
// Status: matching
// Formats the message into the buffer and hands it to the registered function.
void mwRnaErrCallFunc(const char *fmt, ...)
{
	va_list args;
	va_start(args, fmt);
	vsprintf(mwg_rna_err_msg, fmt, args);
	if (mwg_rna_err_func != 0)
		mwg_rna_err_func(mwg_rna_err_obj, mwg_rna_err_msg);
}

// Address: 0x0026177C
void (*mwg_rna_err_func)(void *obj, Char8 *msg) = {0};

// Address: 0x00261780
void * mwg_rna_err_obj = 0;
