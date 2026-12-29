/* CRI ADX file system (ADXF): the handle and the command history, as in the public cri_adxf.h; the game's
   revision keeps the file name in the handle. */
#ifndef CRI_ADXF_H
#define CRI_ADXF_H

#include "cri_ext.h"

#define ADXF_FNAME_MAX 256

typedef struct _adx_fs {
	Sint8 used;
	Sint8 stat;
	Sint8 sjflag;
	Sint8 stopnw_flg;
	ADXSTM stm;
	SJ sj;
	Sint32 fnsct;
	Sint32 fsize;
	Sint32 skpos;
	Sint32 rdstpos;
	Sint32 rqsct;
	Sint32 rdsct;
	Sint8 *buf;
	Sint32 bsize;
	Sint32 rqrdsct;
	Sint32 ofst;
	Sint8 fname[ADXF_FNAME_MAX];
	void *dir;
} ADX_FS;
typedef ADX_FS *ADXF;

typedef struct _adxf_ptinfo {
	struct _adxf_ptinfo *next;
	Sint32 size;
	Sint32 nfile;
	Uint16 nentry;
	Sint8 type;
	Sint8 rev;
	Sint8 fname[ADXF_FNAME_MAX];
	void *curdir;
	Sint32 ofst;
	Uint16 top;
	Uint16 nsct[1];
} ADXF_PTINFO;

typedef struct _adxf_cmd_hstry {
	Uint8 cmdid;
	Uint8 fg;
	Uint16 ncall;
	Sint32 prm[3];
} ADXF_CMD_HSTRY;

extern ADX_FS adxf_obj[16];
extern ADXF_PTINFO *adxf_ptinfo[256];
extern ADXF_CMD_HSTRY adxf_cmd_hstry[256];
extern Sint32 adxf_hstry_no;
extern Uint16 adxf_cmd_ncall[16];
extern Sint32 adxf_ocbi_fg;

#endif
