/* JSRF Decompilation: MUSASHI/CTextQuadDraw.cpp
CTextQuad::DrawString and the copy of a glyph, which is written in assembly.
*/
#include "DrawObjects.hpp"

// Address: 0x0015A170
// Status: matching
// A glyph of 24 rows with a background: three times eight pixels in each, from the table of bitRows
__declspec(naked) void __fastcall CopyGlyphColours(float * dest, const BYTE * indices, const float * table, int stride) {
__asm {
	push ebx
	push esi
	push edi
	mov edi, [esp + 0x10]
	mov esi, [esp + 0x14]
	mov ebx, 0x18
again:
	movzx eax, byte ptr [edx]
	shl eax, 4
	movaps xmm0, [eax + edi]
	movups [ecx], xmm0
	movzx eax, byte ptr [edx + 1]
	shl eax, 4
	movaps xmm0, [eax + edi]
	movups [ecx + 0x10], xmm0
	movzx eax, byte ptr [edx + 2]
	shl eax, 4
	movaps xmm0, [eax + edi]
	movups [ecx + 0x20], xmm0
	add edx, 3
	add ecx, esi
	dec ebx
	jne again
	pop edi
	pop esi
	pop ebx
	ret 8
	ALIGN 16
}
}

// Address: 0x0015A1C0
// Status: matching
// Draws the text into the locked texture, from the pixel (x, y) on. With the background left as it is only the pixels of
// the text are written.
void __stdcall CTextQuad::DrawString(int x, int y, const WORD * text) {
	BYTE * dest = (BYTE *)this->bits + this->pitch * y + x * 2;
	if (this->transparent == 0) {
		while (*text != 0) {
			CopyGlyphColours((float *)dest, (const BYTE *)this->data + *text * 0x48, (const float *)this->bitRows,
					this->pitch);
			text++;
			dest += 0x30;
		}
		return;
	}
	UINT color = this->bitRows[1][7];
	while (*text != 0) {
		const BYTE * bits = (const BYTE *)this->data + *text * 0x48;
		BYTE * row = dest;
		for (int y = 0x18; y != 0; y--) {
			WORD * p = (WORD *)row;
			UINT b = bits[0];
			if (b != 0) {
				if (b & 0x80) p[0] = color;
				if (b & 0x40) p[1] = color;
				if (b & 0x20) p[2] = color;
				if (b & 0x10) p[3] = color;
				if (b & 0x08) p[4] = color;
				if (b & 0x04) p[5] = color;
				if (b & 0x02) p[6] = color;
				if (b & 0x01) p[7] = color;
			}
			b = bits[1];
			if (b != 0) {
				if (b & 0x80) p[8] = color;
				if (b & 0x40) p[9] = color;
				if (b & 0x20) p[10] = color;
				if (b & 0x10) p[11] = color;
				if (b & 0x08) p[12] = color;
				if (b & 0x04) p[13] = color;
				if (b & 0x02) p[14] = color;
				if (b & 0x01) p[15] = color;
			}
			b = bits[2];
			if (b != 0) {
				if (b & 0x80) p[16] = color;
				if (b & 0x40) p[17] = color;
				if (b & 0x20) p[18] = color;
				if (b & 0x10) p[19] = color;
				if (b & 0x08) p[20] = color;
				if (b & 0x04) p[21] = color;
				if (b & 0x02) p[22] = color;
				if (b & 0x01) p[23] = color;
			}
			row += this->pitch;
			bits += 3;
		}
		text++;
		dest += 0x30;
	}
}
