/* JSRF Decompilation: XDK/CRT/rterr.h
The CRT's run-time error numbers, which _amsg_exit and _NMSG_WRITE take (the texts are in crt0msg.cpp).
*/

#ifndef _INC_RTERR
#define _INC_RTERR

#define _RT_STACK       0       /* stack overflow */
#define _RT_NULLPTR     1       /* null pointer assignment */
#define _RT_FLOAT       2       /* floating point not loaded */
#define _RT_INTDIV      3       /* integer divide by 0 */
#define _RT_EXECMEM     5       /* not enough memory on exec */
#define _RT_EXECFORM    6       /* invalid format on exec */
#define _RT_EXECENV     7       /* invalid environment on exec */
#define _RT_SPACEARG    8       /* not enough space for arguments */
#define _RT_SPACEENV    9       /* not enough space for environment */
#define _RT_ABORT       10      /* abnormal program termination */
#define _RT_NPTR        12      /* illegal near pointer use */
#define _RT_FPTR        13      /* illegal far pointer use */
#define _RT_BREAK       14      /* control-BREAK encountered */
#define _RT_INT         15      /* unexpected interrupt */
#define _RT_THREAD      16      /* not enough space for thread data */
#define _RT_LOCK        17      /* unexpected multi-thread lock error */
#define _RT_HEAP        18      /* unexpected heap error */
#define _RT_OPENCON     19      /* unable to open console device */
#define _RT_QWIN        20      /* unexpected QuickWin error */
#define _RT_NOMAIN      21      /* no main procedure */
#define _RT_NONCONT     22      /* non-continuable exception */
#define _RT_INVALDISP   23      /* invalid disposition of exception */
#define _RT_ONEXIT      24      /* insufficient heap to allocate the initial table of function pointers */
#define _RT_PUREVIRT    25      /* pure virtual function call attempted */
#define _RT_STDIOINIT   26      /* not enough space for stdio initialization */
#define _RT_LOWIOINIT   27      /* not enough space for lowio initialization */
#define _RT_HEAPINIT    28      /* heap failed to initialize */

#define _RT_DOMAIN      120     /* math errors */
#define _RT_SING        121
#define _RT_TLOSS       122

#define _RT_CRNL        252     /* the line break and the banner of a message */
#define _RT_BANNER      255

#endif
