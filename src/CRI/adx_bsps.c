// CompileFlags: /O2 /Gy
/* CRI ADXB's SPSD support: adx_bsps.obj of the CRI ADX library. The header parser and setup, the converter and
   the magic check. */
#include "cri_ext.h"
#include "cri_adxb.h"

extern Sint32 ADXPD_GetStat(void *pd);
extern int memcmp(const void *, const void *, unsigned int);

// Parses an SPSD header (fields at fixed offsets). The switch only sets *enc usefully: the
// stores after it overwrite the case values (original behaviour).
// Address: 0x00144B20
// Status: matching
Sint32 ADX_DecodeInfoSpsd(Uint8 *buf, Sint32 siz, Sint16 *dataofst, Sint8 *fmt, Sint8 *bps, Sint8 *bsize, Sint8 *nch, Sint32 *sfreq, Sint32 *nsmpl, Sint32 *smplblk, Sint16 *enc)
{
	*dataofst = (Sint16)(buf[7] << 4);
	*nch = (buf[9] & 3) + 1;
	*sfreq = *(Uint16 *)(buf + 0x2a);
	switch (buf[8]) {
	case 0:
		*bps = 16;
		*bsize = *nch << 1;
		*smplblk = 1;
		*nsmpl = *(Sint32 *)(buf + 0xc) / 2;
		*enc = 0;
		break;
	case 1:
		*bps = 8;
		*bsize = *nch;
		*smplblk = 1;
		*nsmpl = *(Sint32 *)(buf + 0xc);
		*enc = 1;
		break;
	case 2:
	case 3:
		*bps = 4;
		*bsize = *nch;
		*smplblk = 2;
		*nsmpl = *(Sint32 *)(buf + 0xc) * 2;
		*enc = 2;
		break;
	}
	*bsize = 2;
	*smplblk = 1;
	*nsmpl = *(Sint32 *)(buf + 0xc) / 2;
	*bps = 16;
	*fmt = -1;
	return 0;
}

// Fills the ADXB handle from an SPSD header; returns the data offset or 0.
// Address: 0x00144C10
// Status: matching
// The copies are in the order of ADXB_DecodeHeaderAiff.
Sint32 ADXB_DecodeHeaderSpsd(ADXB_OBJ *b, Uint8 *buf, Sint32 siz)
{
	Sint16 dataofst;
	b->hdrset = 1;
	if (ADX_DecodeInfoSpsd(buf, siz, &dataofst, &b->fmt, &b->bps, &b->bsize, &b->nch, &b->sfreq, &b->nsmpl, &b->smplblk, &b->enc) < 0)
		return 0;
	b->dec.nch = b->nch;
	b->cof = 0;
	b->dec.bsize = b->bsize;
	b->dec.smplblk = b->smplblk;
	b->dec.buf = (Sint16 *)b->pcmbuf;
	b->dec.end = b->pcmhalf;
	b->dec.stride = b->pcmstride;
	b->idly1 = 0;
	b->idly0 = 0;
	b->lptype = 0;
	b->numloop = 0;
	b->lpendofst = 0;
	b->lpendpos = 0;
	b->lpstartofst = 0;
	b->lpstartpos = 0;
	b->lpinsnsmpl = 0;
	b->dly0 = 0;
	b->dly1 = 0;
	b->wrofst = 0;
	b->wrtotal = 0;
	b->pcnt = &b->cnt;
	b->format = 2;
	*b->pcnt = 0;
	return dataofst;
}

// Copies 16 bit SPSD samples without conversion.
// Address: 0x00144CE0
// Status: matching
void ADXB_ExecOneSpsd(ADXB_OBJ *b)
{
	Sint16 *src = (Sint16 *)b->dec.src;
	if (b->stat == 1) {
		if (ADXPD_GetStat(b->pd) == 0) {
			Sint32 n;
			Sint32 i;
			Sint16 *dst;
			b->getwr(b->getwr_obj, &b->dec.pos, &b->dec.room, &b->dec.total);
			n = b->dec.end - b->dec.pos;
			if (n > b->dec.room)
				n = b->dec.room;
			if (n > b->dec.srcblk)
				n = b->dec.srcblk;
			dst = b->dec.buf + b->dec.pos;
			if (b->nch == 2) {
				Sint16 *dst2 = b->dec.buf + b->dec.stride + b->dec.pos;
				for (i = 0; i < n; i++) {
					dst[i] = src[i * 2];
					dst2[i] = src[i * 2 + 1];
				}
			} else {
				for (i = 0; i < n; i++)
					dst[i] = src[i];
			}
			b->decnsmpl = n;
			b->decdtlen = b->nch * n * 2;
			b->stat = 2;
		}
	}
	if (b->stat == 2) {
		b->addwr(b->addwr_obj, b->decdtlen, b->decnsmpl);
		b->stat = 3;
	}
}

// Checks for the SPSD magic (the counterpart of ADXB_CheckAiff for the SPSD header).
// Address: 0x00144DE0
// Status: matching
Sint32 ADXB_CheckSpsd(Uint8 *buf)
{
	return memcmp(buf, "SPSD", 4) == 0;
}
