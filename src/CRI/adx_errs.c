// CompileFlags: /O2 /Gy
/* CRI ADX's error messages (ADXERR): adx_errs.obj of the CRI ADX library. A message is collected in a 256 byte
   buffer and handed to the registered error function and the platform's error output. */
#include "cri_ext.h"

extern char *strncpy(char *, const char *, unsigned int);
extern char *strncat(char *, const char *, unsigned int);
extern unsigned int strlen(const char *);
#pragma intrinsic(strlen)
extern void SVM_CallErr(const char *msg);

extern void (*adxerr_func)(void *obj, const char *msg);
extern void *adxerr_obj;

// Address: 0x0027BC20
char adxerr_msg[256];

// Address: 0x0013C870
// Status: matching
void ADXERR_Init(void)
{
	memset(adxerr_msg, 0, sizeof(adxerr_msg));
	adxerr_func = 0;
	adxerr_obj = 0;
}

// Not in the image: unused, dropped by /OPT:REF (in CRI's adx_errs.obj). The body of the function above
// again; the linker keeps one copy of the two.
void ADXERR_Finish(void)
{
	memset(adxerr_msg, 0, sizeof(adxerr_msg));
	adxerr_func = 0;
	adxerr_obj = 0;
}

// Address: 0x0013C890
// Status: matching
void ADXERR_CallErrFunc1(const char *msg)
{
	strncpy(adxerr_msg, msg, 0xff);
	if (adxerr_func != 0)
		adxerr_func(adxerr_obj, adxerr_msg);
	SVM_CallErr(adxerr_msg);
}

// Address: 0x0013C8D0
// Status: matching
void ADXERR_CallErrFunc2(const char *msg, const char *path)
{
	strncpy(adxerr_msg, msg, 0xff);
	strncat(adxerr_msg, path, 0xff);
	if (adxerr_func != 0)
		adxerr_func(adxerr_obj, adxerr_msg);
	SVM_CallErr(adxerr_msg);
}

// Address: 0x0013C930
// Status: matching
// Symbol: _ADXERR_ItoA
// Puts the digits of n into str, least significant first and as raw values, the one that ends the number
// zeroed as it is stored. The text of buf is then written reversed over the start of str, clipped to
// size - 1; nothing fills buf, so str ends up "".
void ADXERR_ItoA(Sint32 n, char *str, Sint32 size)
{
	static char buf[32];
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

// Address: 0x0013C9A0
// Status: matching
// Two numbers with a space between them; the second gets what is left of a 4 byte field.
void ADXERR_ItoA2(Sint32 n1, Sint32 n2, char *str, Sint32 size)
{
	ADXERR_ItoA(n1, str, size);
	strncat(str, " ", size - strlen(str) - 1);
	ADXERR_ItoA(n2, str + strlen(str), 4 - strlen(str));
}

// Address: 0x0025F020
void (*adxerr_func)(void *obj, const char *msg) = 0;

// Address: 0x0025F024
void * adxerr_obj = 0;
