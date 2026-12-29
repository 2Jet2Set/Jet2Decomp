// CompileFlags: /O2 /Gy
/* CRI ADXB's AIFF support: adx_baif.obj of the CRI ADX library. The chunk walker, the magic check, the header
   parser and setup and the converters. AIFF_GetInfo takes the buffer in eax: a static function of this unit, so the
   compiler picks a register convention for it. An AIFF word is read as a little-endian value assembled from bytes
   into its destination and swapped there, like the AU header (adx_bau.c has what the swap compiles to). The magic
   words are read from the literal pool through a register, like ADXB_CheckAu. */
#include "cri_ext.h"
#include "cri_adxb.h"

#define LE16(p) ((p)[0] | ((p)[1] << 8))
#define LE32(p) ((Uint32)((p)[0] | ((p)[1] << 8) | ((p)[2] << 16) | ((p)[3] << 24)))
#define SWAP16(x) ((((x) << 8) & 0xff00) | (((x) >> 8) & 0xff))
#define SWAP32(x) ((((x) << 24) & 0xff000000) | (((x) << 8) & 0xff0000) | (((x) >> 8) & 0xff00) | (((x) >> 24) & 0xff))

extern Sint32 ADXPD_GetStat(void *pd);
extern int memcmp(const void *, const void *, unsigned int);

// Walks the chunks of an AIFF file: the COMM chunk gives the channel count, the sample
// count, the bits per sample and the sample rate (80 bit extended float, converted by a
// shift); the SSND chunk gives the sample data. Returns the address of the sample data or 0.
// A COMM chunk longer than 0x12 bytes is not skipped (original defect).
// Address: 0x00144210
// Status: matching
// The chunk dispatch is a switch (the original tests SSND, then COMM, default inline).
static Uint8 *AIFF_GetInfo(Uint8 *buf, Sint32 *sfreq, Sint32 *nch, Sint32 *bps, Sint32 *nsmpl)
{
	Uint8 *p = buf;
	Sint32 comm = 0;
	Sint32 ssnd = 0;
	Uint8 *data = 0;
	Uint8 *end;
	Uint32 form = LE32(p);
	Sint32 len;
	Uint32 type;
	Uint32 ofst;
	p += 4;
	len = LE32(p);
	p += 4;
	type = LE32(p);
	p += 4;
	if (form != 0x4d524f46)
		return 0;
	if (type != 0x46464941)
		return 0;
	end = p + SWAP32(len) - 4;
	while (p < end) {
		Uint32 tag = LE32(p);
		p += 4;
		len = LE32(p);
		len = SWAP32(len);
		p += 4;
		switch (tag) {
		case 0x444e5353:
			if (!ssnd) {
				ofst = LE32(p);
				ofst = SWAP32(ofst);
				p += 4;
				ssnd = 1;
				data = (Uint8 *)ofst + (Uint32)p;
				if (comm)
					goto done;
			}
			break;
		case 0x4d4d4f43:
			if (!comm) {
				Uint16 e;
				Uint16 m;
				if (len < 0x12)
					return 0;
				*nch = LE16(p);
				*nch = SWAP16(*nch);
				p += 2;
				*nsmpl = LE32(p);
				*nsmpl = SWAP32(*nsmpl);
				p += 4;
				*bps = LE16(p);
				*bps = SWAP16(*bps);
				p += 2;
				e = LE16(p);
				e = SWAP16(e);
				p += 2;
				m = LE16(p);
				m = SWAP16(m);
				p += 8;
				*sfreq = m >> (0x400e - e);
				comm = 1;
				if (ssnd)
					goto done;
			}
			break;
		default:
			p += (len + 1) & ~1;
			break;
		}
	}
done:
	return data;
}
// Address: 0x00144480
// Status: matching
// Checks for "FORM" and "AIFF". The four byte memcmp is expanded inline as a dword
// compare through the literal's address, as in ADXB_CheckAu.
Sint32 ADXB_CheckAiff(Sint32 *buf)
{
	if (memcmp(buf, "FORM", 4) == 0) {
		buf += 2;
		if (memcmp(buf, "AIFF", 4) == 0)
			return 1;
	}
	return 0;
}

// Parses the header of an AIFF file; the same output contract as ADX_DecodeInfoAu.
// Address: 0x001444B0
// Status: matching
Sint32 ADX_DecodeInfoAiff(Uint8 *buf, Sint32 siz, Sint16 *dataofst, Sint8 *fmt, Sint8 *bps, Sint8 *bsize, Sint8 *nch, Sint32 *sfreq, Sint32 *nsmpl, Sint32 *smplblk)
{
	Sint32 chans;
	Sint32 bits;
	Sint32 nsm;
	Uint8 *end;
	if (siz < 0x1000) {
		*dataofst = 0;
		return -1;
	}
	end = AIFF_GetInfo(buf, &siz, &chans, &bits, &nsm);
	if (end == 0)
		return -1;
	*dataofst = (Sint16)(end - buf);
	if (*dataofst <= 0)
		return -1;
	*sfreq = siz;
	*nch = (Sint8)chans;
	*bps = (Sint8)bits;
	*nsmpl = nsm;
	*fmt = -1;
	*bsize = *bps * *nch / 8;
	*smplblk = 1;
	return 0;
}

// Fills the ADXB handle from an AIFF header; returns the data offset or 0.
// Address: 0x00144570
// Status: matching
// The copies follow the order of ADXB_DecodeHeaderAu (adx_bau.c): dec.nch, cof, dec.bsize ... dec.stride.
Sint32 ADXB_DecodeHeaderAiff(ADXB_OBJ *b, Uint8 *buf, Sint32 siz)
{
	Sint16 dataofst;
	b->hdrset = 1;
	if (ADX_DecodeInfoAiff(buf, siz, &dataofst, &b->fmt, &b->bps, &b->bsize, &b->nch, &b->sfreq, &b->nsmpl, &b->smplblk) < 0)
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
	b->format = 3;
	b->enc = (b->bps == 8);
	*b->pcnt = 0;
	return dataofst;
}

// The linker folds the two converters into ADXB_ExecOneAu16 and ADXB_ExecOneAu8.
void ADXB_ExecOneAiff16(ADXB_OBJ *b)
{
	Uint16 *src = (Uint16 *)b->dec.src;
	if (b->stat == 1) {
		if (ADXPD_GetStat(b->pd) == 0) {
			Sint32 n;
			Sint32 i;
			Uint16 *dst;
			b->getwr(b->getwr_obj, &b->dec.pos, &b->dec.room, &b->dec.total);
			n = b->dec.end - b->dec.pos;
			if (n > b->dec.room)
				n = b->dec.room;
			if (n > b->dec.srcblk)
				n = b->dec.srcblk;
			dst = (Uint16 *)b->dec.buf + b->dec.pos;
			if (b->nch == 2) {
				Uint16 *dst2 = (Uint16 *)b->dec.buf + b->dec.stride + b->dec.pos;
				for (i = 0; i < n; i++) {
					Uint16 l = src[i * 2];
					dst[i] = (Uint16)((l >> 8) | (l << 8));
					l = src[i * 2 + 1];
					dst2[i] = (Uint16)((l >> 8) | (l << 8));
				}
			} else {
				for (i = 0; i < n; i++) {
					Uint16 v = src[i];
					dst[i] = (Uint16)((v >> 8) | (v << 8));
				}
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

void ADXB_ExecOneAiff8(ADXB_OBJ *b)
{
	Uint8 *src = (Uint8 *)b->dec.src;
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
					dst[i] = (Sint16)(src[i * 2] << 8);
					dst2[i] = (Sint16)(src[i * 2 + 1] << 8);
				}
			} else {
				for (i = 0; i < n; i++)
					dst[i] = (Sint16)(src[i] << 8);
			}
			b->decnsmpl = n;
			b->decdtlen = b->nch * n;
			b->stat = 2;
		}
	}
	if (b->stat == 2) {
		b->addwr(b->addwr_obj, b->decdtlen, b->decnsmpl);
		b->stat = 3;
	}
}

// Selects the sample converter of an AIFF stream (8 bit or 16 bit big-endian).
// Address: 0x00144650
// Status: matching
void ADXB_ExecOneAiff(ADXB_OBJ *b)
{
	if (b->enc == 1)
		ADXB_ExecOneAiff8(b);
	else
		ADXB_ExecOneAiff16(b);
}
