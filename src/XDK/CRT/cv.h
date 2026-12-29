/* JSRF Decompilation: XDK/CRT/cv.h
What the conversions between decimal strings and floating-point numbers (fpw32/conv) share: the 10-byte long double, the
12-byte number they calculate in, their parts, and the routines.
*/

#ifndef _INC_CV
#define _INC_CV

#ifdef __cplusplus
extern "C" {
#endif

#define _CALLTYPE5      __cdecl
#define UNALIGNED                       /* the x86 needs no alignment */

typedef unsigned char   u_char;
typedef unsigned short  u_short;
typedef short           s_short;
typedef unsigned long   u_long;
typedef long            s_long;

/* the 10-byte long double: 64 bits of mantissa, then the exponent and the sign */
#pragma pack(push, 4)
typedef struct {
    u_char ld[10];
} _LDOUBLE;
#pragma pack(pop)

/* the same with two bytes more at the low end of the mantissa */
typedef struct {
    u_char ld12[12];
} _LDBL12;

/* a number passed by value without going through the x87 */
typedef struct {
    float f;
} FLOAT;

typedef struct {
    double x;
} DOUBLE;

/* a number as a string of digits with its sign and decimal point */
typedef struct _strflt {
    int sign;
    int decpt;
    int flag;
    char *mantissa;
} *STRFLT;

STRFLT __cdecl _fltout2(DOUBLE x, STRFLT flt, char *resultstr);
void __cdecl _fptostr(char *buf, int digits, STRFLT pflt);

/* the formats (cvt.c) */
void __cdecl _forcdecpt(char *buffer);
void __cdecl _cropzeros(char *buf);
int __cdecl _positive(double *arg);
void __cdecl _fassign(int flag, char *argument, char *number);
char * __cdecl _cftoe(double *pvalue, char *buf, int ndec, int caps);
char * __cdecl _cftof(double *pvalue, char *buf, int ndec);
char * __cdecl _cftog(double *pvalue, char *buf, int ndec, int caps);
void __cdecl _cfltcvt(double *arg, char *buffer, int format, int precision, int caps);

#define MAX_USHORT      ((u_short)0xffff)
#define MSB_USHORT      ((u_short)0x8000)
#define MAX_ULONG       ((u_long)0xffffffff)
#define MSB_ULONG       ((u_long)0x80000000)

#define D_BIAS          0x3ff           /* the exponent of a double */
#define D_MAXEXP        0x7ff
#define LD_BIAS         0x3fff          /* the exponent of a long double */
#define LD_BIASM1       0x3ffe
#define LD_MAXEXP       0x7fff

#define TMAX10          5200            /* the largest decimal exponent a string can have */
#define TMIN10          -5200
#define LD_MAX_MAN_LEN  24              /* the digits of a mantissa __strgtold12 takes */
#define LD_MAX_MAN_LEN1 25

/* the parts of a number: exponent, low word, high and low half of the mantissa */
#define PTR_LD(p)       ((u_char *)(p)->ld)
#define U_EXP_LD(p)     ((u_short *)(PTR_LD(p)+8))
#define UL_MANHI_LD(p)  ((u_long *)(PTR_LD(p)+4))
#define UL_MANLO_LD(p)  ((u_long *)PTR_LD(p))

#define PTR_12(p)       ((u_char *)(p))
#define U_EXP_12(p)     ((u_short *)(PTR_12(p)+10))
#define UL_MANHI_12(p)  ((u_long *)(PTR_12(p)+6))
#define UL_MANLO_12(p)  ((u_long *)(PTR_12(p)+2))
#define U_XT_12(p)      ((u_short *)PTR_12(p))

#define U_SHORT4_D(p)   ((u_short *)(p)+3)
#define UL_HI_D(p)      ((u_long *)(p)+1)
#define UL_LO_D(p)      ((u_long *)(p))

/* the 12 bytes as three words, and as bytes and words at an offset */
#define UL_LO_12(p)     ((u_long *)PTR_12(p))
#define UL_MED_12(p)    ((u_long *)(PTR_12(p)+4))
#define UL_HI_12(p)     ((u_long *)(PTR_12(p)+8))
#define UCHAR_12(p,i)   ((u_char *)(PTR_12(p)+(i)))
#define USHORT_12(p,i)  ((u_short *)(PTR_12(p)+(i)))
#define ULONG_12(p,i)   ((u_long *)(PTR_12(p)+(i)))

#define PUT_INF_12(p,sign)              \
    *UL_HI_12(p) = (sign) ? 0xffff8000 : 0x7fff8000; \
    *UL_MED_12(p) = 0;                  \
    *UL_LO_12(p) = 0;

#define PUT_ZERO_12(p)                  \
    *UL_HI_12(p) = 0;                   \
    *UL_MED_12(p) = 0;                  \
    *UL_LO_12(p) = 0;

#define ISZERO_12(p)                    \
    ((*UL_HI_12(p) & 0x7fffffff) == 0 && *UL_MED_12(p) == 0 && *UL_LO_12(p) == 0)

/* the special mantissas of a long double */
#define NAN_BIT         (1 << 30)

#define _IS_MAN_INF(signbit, manhi, manlo)  ((manhi) == MSB_ULONG && (manlo) == 0x0)
#define _IS_MAN_IND(signbit, manhi, manlo)  ((signbit) && (manhi) == 0xc0000000 && (manlo) == 0)
#define _IS_MAN_QNAN(signbit, manhi, manlo) ((manhi) & NAN_BIT)
#define _IS_MAN_SNAN(signbit, manhi, manlo) \
    (!(_IS_MAN_INF(signbit, manhi, manlo) || _IS_MAN_QNAN(signbit, manhi, manlo)))

/* the decimal digits of a number (x10fout.c) */
#define MAX_MAN_DIGITS  21

typedef struct _FloatOutStruct {
    short exp;
    char sign;
    char ManLen;
    char man[MAX_MAN_DIGITS + 1];
} FOS;

#define SO_FFORMAT      1               /* the digits asked for are those behind the decimal point */

int __cdecl $I10_OUTPUT(_LDOUBLE ld, int ndigits, unsigned output_flags, FOS *fos);
void __cdecl __dtold(_LDOUBLE *pld, double *px);

/* from the 12-byte number (intrncvt.c) */
typedef enum {
    INTRNCVT_OK,
    INTRNCVT_OVERFLOW,
    INTRNCVT_UNDERFLOW
} INTRNCVT_STATUS;

INTRNCVT_STATUS _ld12tod(_LDBL12 *pld12, DOUBLE *d);
INTRNCVT_STATUS _ld12tof(_LDBL12 *pld12, FLOAT *f);
INTRNCVT_STATUS _ld12told(_LDBL12 *pld12, _LDOUBLE *pld);

void _atodbl(DOUBLE *d, char *str);
void _atoldbl(_LDOUBLE *ld, char *str);
void _atoflt(FLOAT *f, char *str);

/* from a string (strgtold.c) */
#define SLD_UNDERFLOW   1
#define SLD_OVERFLOW    2
#define SLD_NODIGITS    4

unsigned int __strgtold12(_LDBL12 *pld12, const char **p_end_ptr, const char *str, int mult12, int scale, int decpt, int implicit_E);
unsigned int __cdecl __STRINGTOLD(_LDOUBLE *pld, const char **p_end_ptr, const char *str, int mult12);

/* the arithmetic of the 12-byte number (mantold.c, tenpow.c) */
int _CALLTYPE5 __addl(u_long x, u_long y, u_long *sum);
void _CALLTYPE5 __add_12(_LDBL12 *x, _LDBL12 *y);
void _CALLTYPE5 __shl_12(_LDBL12 *p);
void _CALLTYPE5 __shr_12(_LDBL12 *p);
void _CALLTYPE5 __mtold12(char *manptr, unsigned manlen, _LDBL12 *ld12);
void _CALLTYPE5 __ld12mul(_LDBL12 *px, _LDBL12 *py);
void _CALLTYPE5 __multtenpow12(_LDBL12 *pld12, int pow, unsigned mult12);

extern _LDBL12 _pow10pos[];             /* constpow.c */
extern _LDBL12 _pow10neg[];

#ifdef __cplusplus
}
#endif

#endif
