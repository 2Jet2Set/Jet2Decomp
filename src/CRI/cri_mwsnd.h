/* The sound output under CRI's renderer (mwRna): what a sound library and its ports give it. There are two, the
   DirectSound one (mw_sdds.c) and the silent one (mw_sddmy.c). The members are named after CRI's functions in the
   tables (mwDsPlay and mwDmyPlay stand in Play). */
#ifndef CRI_MWSND_H
#define CRI_MWSND_H

#include "cri_ext.h"

typedef struct {
	struct _mwsnd_if *vtbl;
} MWSND_OBJ;
typedef MWSND_OBJ *MWSND;

typedef struct _mwsnd_if {
	void (*QueryInterface)();
	void (*AddRef)();
	void (*Release)();
	void (*ClosePort)(MWSND snd);
	void (*Play)(MWSND snd);
	void (*Stop)(MWSND snd);
	Sint32 (*GetBufSize)(MWSND snd);
	void (*SetNumChan)(MWSND snd, Sint32 nch);
	Sint32 (*GetPlayPos)(MWSND snd, Sint32 ch);
	void (*SetSfreq)(MWSND snd, Sint32 sfreq);
	Sint32 (*GetSfreq)(MWSND snd);
	void (*SetBitPerSmpl)(MWSND snd, Sint32 bps);
	Sint32 (*GetBitPerSmpl)(MWSND snd);
	void (*SetVol)(MWSND snd, Sint32 vol);
	Sint32 (*GetVol)(MWSND snd);
	void (*SetPan)(MWSND snd, Sint32 ch, Sint32 pan);
	Sint32 (*GetPan)(MWSND snd, Sint32 ch);
	void (*SetExPrm)(MWSND snd, Sint32 id, void *prm1, Sint32 prm2);
	void (*GetExPrm)(MWSND snd, Sint32 id, Sint32 *prm1, Sint32 *prm2);
	void (*Trns)(MWSND snd, Sint32 ch, Sint32 pos, void *data, Sint32 nsmpl);
	void (*StopTrns)(MWSND snd, Sint32 ch);
	Sint32 (*GetTrnsStat)(MWSND snd, Sint32 ch);
	Sint32 (*AdjstBufPause)(MWSND snd, Sint32 pos, Sint32 *left);
	Sint32 (*AdjstBufDscrd)();
} MWSND_IF;

typedef struct _mwsnd_lib_if {
	void (*QueryInterface)();
	void (*AddRef)();
	void (*Release)();
	void (*Init)(void *obj);
	void (*Finish)(void);
	MWSND (*OpenPort)(Sint32 maxnch);
} MWSND_LIB_IF;

#endif
