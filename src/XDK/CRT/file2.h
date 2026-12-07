/* JSRF Decompilation: XDK/CRT/file2.h
The CRT's internal stream flags and tests beside stdio.h's, and the stream of the multithread build with its lock.
*/

#ifndef _INC_FILE2
#define _INC_FILE2

#include <stdio.h>

#ifdef __cplusplus
extern "C" {
#endif

/* the flags of FILE's _flag that stdio.h doesn't have */
#define _IOYOURBUF      0x0100
#define _IOSETVBUF      0x0400
#define _IOFEOF         0x0800
#define _IOFLRTN        0x1000
#define _IOCTRLZ        0x2000
#define _IOCOMMIT       0x4000

/* the tests of a stream's buffer */
#define inuse(s)        ((s)->_flag & (_IOREAD|_IOWRT|_IORW))
#define mbuf(s)         ((s)->_flag & _IOMYBUF)
#define nbuf(s)         ((s)->_flag & _IONBF)
#define ybuf(s)         ((s)->_flag & _IOYOURBUF)
#define bigbuf(s)       ((s)->_flag & (_IOMYBUF|_IOYOURBUF))
#define anybuf(s)       ((s)->_flag & (_IOMYBUF|_IONBF|_IOYOURBUF))

#ifdef _MT
/* a stream past _iob[] carries its own lock */
typedef struct {
        FILE f;
        CRITICAL_SECTION lock;
}   _FILEX;
#endif

#ifdef __cplusplus
}
#endif

#endif
