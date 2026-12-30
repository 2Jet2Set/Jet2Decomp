/* JSRF Decompilation: MUSASHI/CBufferEntryListMesh.cpp
How a CBufferEntryList makes, joins, skins and interpolates its entries. The loops over the vertices are written in
assembly.
*/
#include "DrawObjects.hpp"

// The first free entry, or NULL.
static inline BufferEntry * freeEntry(CBufferEntryList * self) {
	for (UINT i = 0; i < self->count; i++) {
		if (self->entries[i].buffer == NULL) {
			return &self->entries[i];
		}
	}
	return NULL;
}

// Address: 0x0015C730
// Status: matching
// Makes one entry of several, whose layouts must be the same; the strips are joined by triangles without an area. NULL when
// that can't be done.
BufferEntry * __stdcall CBufferEntryList::JoinEntries(BufferEntry * * parts, UINT partCount, DWORD unused) {
	BufferEntry * entry = freeEntry(this);
	if (entry != NULL) {
		UINT layout = parts[0]->buffer->GetBufferProperty(eBUFFERPROPERTY_FORMAT);
		UINT stride = parts[0]->buffer->GetBufferProperty(eBUFFERPROPERTY_STRIDE);
		BufferEntry * first = parts[0];
		BYTE * data0 = first->data;
		UINT format = first->format;
		UINT vertexSize = first->vertexSize;
		DWORD flags0 = first->flags;
		DWORD bufferFlags = first->bufferFlags;
		for (UINT i = 1; i < partCount; i++) {
			if (layout != parts[i]->buffer->GetBufferProperty(eBUFFERPROPERTY_FORMAT)) {
				return NULL;
			}
			if (data0 != NULL) {
				if (parts[i]->data == NULL) {
					return NULL;
				}
			} else if (parts[i]->data != NULL) {
				return NULL;
			}
			if (format != parts[i]->format || flags0 != parts[i]->flags || bufferFlags != parts[i]->bufferFlags) {
				return NULL;
			}
		}
		UINT vertexTotal = 0;
		UINT indexTotal = 0;
		for (UINT i = 0; i < partCount; i++) {
			CVertexBuffer * part = parts[i]->buffer;
			vertexTotal += part->GetBufferProperty(eBUFFERPROPERTY_VERTEXCOUNT);
			indexTotal += part->GetBufferProperty(eBUFFERPROPERTY_INDEXCOUNT);
			if (flags0 == eMESHKIND_STRIP && i < partCount - 1) {
				indexTotal += (part->GetBufferProperty(eBUFFERPROPERTY_INDEXCOUNT) & 1) | 2;
			}
		}
		if (parts[0]->buffer->GetBufferProperty(eBUFFERPROPERTY_INDEXCOUNT) == 0) {
			indexTotal = 0;
		}
		CVertexBuffer * buffer = NULL;
		HRESULT res = g_drawGraphics->CreateBuffers(layout, vertexTotal, indexTotal, bufferFlags, &buffer);
		if (res >= 0) {
			BYTE * locked = NULL;
			res = buffer->LockVertices(&locked, 0);
			if (res >= 0) {
				BYTE * cursor = locked;
				for (UINT i = 0; i < partCount; i++) {
					CVertexBuffer * part = parts[i]->buffer;
					UINT bytes = part->GetBufferProperty(eBUFFERPROPERTY_VERTEXCOUNT) * stride;
					BYTE * source = NULL;
					res = part->LockVertices(&source, 0);
					if (res >= 0) {
						memcpy(cursor, source, bytes);
						part->UnlockVertices();
					}
					cursor += bytes;
				}
				buffer->UnlockVertices();
				if (res >= 0 && indexTotal != 0) {
					res = buffer->GetIndexData((WORD * *)&locked, 0);
					if (res >= 0) {
						WORD * dest = (WORD *)locked;
						DWORD last = 0;
						UINT offset = 0;
						UINT previous = 0;
						for (UINT i = 0; i < partCount; i++) {
							CVertexBuffer * part = parts[i]->buffer;
							UINT n = part->GetBufferProperty(eBUFFERPROPERTY_INDEXCOUNT);
							WORD * source = NULL;
							res = part->GetIndexData(&source, 0);
							if (res >= 0) {
								if (flags0 == eMESHKIND_STRIP && i != 0) {
									if (previous & 1) {
										dest[0] = last;
										dest[1] = last;
										dest[2] = source[0] + offset;
										dest += 3;
									} else {
										dest[0] = last;
										dest[1] = source[0] + offset;
										dest += 2;
									}
								}
								for (UINT k = 0; k < n; k++) {
									dest[k] = source[k] + offset;
								}
								last = source[n - 1] + offset;
								previous = n;
								part->UnlockIndices();
							}
							offset += part->GetBufferProperty(eBUFFERPROPERTY_VERTEXCOUNT);
							dest += n;
						}
						buffer->UnlockIndices();
					}
				}
			}
			BYTE * data = NULL;
			if (res >= 0) {
				if (data0 != NULL) {
					data = (BYTE *)AllocZeroedMemory(vertexTotal * vertexSize);
					if (data == NULL) {
						goto fail;
					}
					BYTE * cursor = data;
					for (UINT i = 0; i < partCount; i++) {
						UINT bytes = parts[i]->buffer->GetBufferProperty(eBUFFERPROPERTY_VERTEXCOUNT) * vertexSize;
						memcpy(cursor, parts[i]->data, bytes);
						cursor += bytes;
					}
				}
				if (data != NULL) {
					DWORD old = 0;
					VirtualProtect(data, vertexTotal * vertexSize, PAGE_READONLY, &old);
				}
				entry->buffer = buffer;
				entry->data = data;
				entry->format = format;
				entry->vertexSize = vertexSize;
				entry->flags = flags0;
				entry->bufferFlags = bufferFlags;
				return entry;
			}
fail:
			while (buffer->Release() != 0) {}
		}
	}
	return NULL;
}

// Address: 0x0015CBF0
// Status: matching
// The place and the direction by two bones, blended by the weight behind the place
__declspec(naked) void SkinVertices(float * dest, const float * source, const float * matrices, UINT count, int stride) {
__asm {
	push ebx
	push esi
	push edi
	push ebp
	mov edi, dword ptr [esp + 0x14]
	mov esi, dword ptr [esp + 0x18]
	mov ebp, dword ptr [esp + 0x1c]
	mov ecx, dword ptr [esp + 0x20]
	mov edx, dword ptr [esp + 0x24]
L15CC08:
	mov ebx, dword ptr [esi + 0x10]
	mov eax, ebx
	sar ebx, 8
	and eax, 0xff
	and ebx, 0xff
	shl eax, 6
	shl ebx, 6
	lea eax, [ebp + eax]
	lea ebx, [ebp + ebx]
	movss xmm0, dword ptr [esi]
	movss xmm1, dword ptr [esi + 4]
	movss xmm2, dword ptr [esi + 8]
	shufps xmm0, xmm0, 0
	shufps xmm1, xmm1, 0
	shufps xmm2, xmm2, 0
	mulps xmm0, xmmword ptr [eax]
	mulps xmm1, xmmword ptr [eax + 0x10]
	mulps xmm2, xmmword ptr [eax + 0x20]
	addps xmm0, xmmword ptr [eax + 0x30]
	addps xmm1, xmm2
	addps xmm0, xmm1
	movss xmm1, dword ptr [esi + 0x14]
	movss xmm2, dword ptr [esi + 0x18]
	movss xmm3, dword ptr [esi + 0x1c]
	shufps xmm1, xmm1, 0
	shufps xmm2, xmm2, 0
	shufps xmm3, xmm3, 0
	mulps xmm1, xmmword ptr [eax]
	mulps xmm2, xmmword ptr [eax + 0x10]
	mulps xmm3, xmmword ptr [eax + 0x20]
	addps xmm1, xmm2
	addps xmm1, xmm3
	movss xmm2, dword ptr [esi]
	movss xmm3, dword ptr [esi + 4]
	movss xmm4, dword ptr [esi + 8]
	shufps xmm2, xmm2, 0
	shufps xmm3, xmm3, 0
	shufps xmm4, xmm4, 0
	mulps xmm2, xmmword ptr [ebx]
	mulps xmm3, xmmword ptr [ebx + 0x10]
	mulps xmm4, xmmword ptr [ebx + 0x20]
	addps xmm2, xmmword ptr [ebx + 0x30]
	addps xmm3, xmm4
	addps xmm2, xmm3
	movss xmm3, dword ptr [esi + 0x14]
	movss xmm4, dword ptr [esi + 0x18]
	movss xmm5, dword ptr [esi + 0x1c]
	shufps xmm3, xmm3, 0
	shufps xmm4, xmm4, 0
	shufps xmm5, xmm5, 0
	mulps xmm3, xmmword ptr [ebx]
	mulps xmm4, xmmword ptr [ebx + 0x10]
	mulps xmm5, xmmword ptr [ebx + 0x20]
	addps xmm3, xmm4
	addps xmm3, xmm5
	movss xmm7, dword ptr [esi + 0xc]
	shufps xmm7, xmm7, 0
	subps xmm0, xmm2
	mulps xmm0, xmm7
	addps xmm2, xmm0
	movss dword ptr [edi], xmm2
	shufps xmm2, xmm2, 0x39
	movss dword ptr [edi + 4], xmm2
	shufps xmm2, xmm2, 0x39
	movss dword ptr [edi + 8], xmm2
	subps xmm1, xmm3
	mulps xmm1, xmm7
	addps xmm3, xmm1
	movss dword ptr [edi + 0xc], xmm3
	shufps xmm3, xmm3, 0x39
	movss dword ptr [edi + 0x10], xmm3
	shufps xmm3, xmm3, 0x39
	movss dword ptr [edi + 0x14], xmm3
	add edi, edx
	add esi, edx
	sub edi, 8
	dec ecx
	jne L15CC08
	pop ebp
	pop edi
	pop esi
	pop ebx
	ret
	ALIGN 16
}
}

// Address: 0x0015CD40
// Status: matching
// The same for vertices without a direction
__declspec(naked) void SkinPositions(float * dest, const float * source, const float * matrices, UINT count, int stride) {
__asm {
	push ebx
	push esi
	push edi
	push ebp
	mov edi, dword ptr [esp + 0x14]
	mov esi, dword ptr [esp + 0x18]
	mov ebp, dword ptr [esp + 0x1c]
	mov ecx, dword ptr [esp + 0x20]
	mov edx, dword ptr [esp + 0x24]
L15CD58:
	mov ebx, dword ptr [esi + 0x10]
	mov eax, ebx
	sar ebx, 8
	and eax, 0xff
	and ebx, 0xff
	shl eax, 6
	shl ebx, 6
	lea eax, [ebp + eax]
	lea ebx, [ebp + ebx]
	movss xmm0, dword ptr [esi]
	movss xmm1, dword ptr [esi + 4]
	movss xmm2, dword ptr [esi + 8]
	shufps xmm0, xmm0, 0
	shufps xmm1, xmm1, 0
	shufps xmm2, xmm2, 0
	mulps xmm0, xmmword ptr [eax]
	mulps xmm1, xmmword ptr [eax + 0x10]
	mulps xmm2, xmmword ptr [eax + 0x20]
	addps xmm0, xmmword ptr [eax + 0x30]
	addps xmm1, xmm2
	addps xmm0, xmm1
	movss xmm2, dword ptr [esi]
	movss xmm3, dword ptr [esi + 4]
	movss xmm4, dword ptr [esi + 8]
	shufps xmm2, xmm2, 0
	shufps xmm3, xmm3, 0
	shufps xmm4, xmm4, 0
	mulps xmm2, xmmword ptr [ebx]
	mulps xmm3, xmmword ptr [ebx + 0x10]
	mulps xmm4, xmmword ptr [ebx + 0x20]
	addps xmm2, xmmword ptr [ebx + 0x30]
	addps xmm3, xmm4
	addps xmm2, xmm3
	movss xmm7, dword ptr [esi + 0xc]
	shufps xmm7, xmm7, 0
	subps xmm0, xmm2
	mulps xmm0, xmm7
	addps xmm2, xmm0
	movss dword ptr [edi], xmm2
	shufps xmm2, xmm2, 0x39
	movss dword ptr [edi + 4], xmm2
	shufps xmm2, xmm2, 0x39
	movss dword ptr [edi + 8], xmm2
	add edi, edx
	add esi, edx
	sub edi, 8
	dec ecx
	jne L15CD58
	pop ebp
	pop edi
	pop esi
	pop ebx
	ret
	ALIGN 16
}
}

// Address: 0x0015CE20
// Status: matching
// Writes the vertices of the copy into the buffer, moved by their bones.
void __stdcall CBufferEntryList::SkinEntry(BufferEntry * entry, const float * matrices, DWORD unused) {
	BYTE * data = NULL;
	UINT count = 0;
	UINT flags = 0;
	if (this->LockVertices(entry, &data, &count, &flags) >= 0) {
		if (flags & D3DFVF_NORMAL) {
			SkinVertices((float *)data, (const float *)entry->data, matrices, count, entry->vertexSize);
		} else {
			SkinPositions((float *)data, (const float *)entry->data, matrices, count, entry->vertexSize);
		}
		this->UnlockVertices(entry);
	}
}

// Address: 0x0015CEC0
// Status: matching
// The place and the direction by one bone
__declspec(naked) void TransformVerticesByBone(float * dest, const float * source, const float * matrices, UINT count,
		int stride) {
__asm {
	push esi
	push edi
	push ebx
	mov edi, dword ptr [esp + 0x10]
	mov esi, dword ptr [esp + 0x14]
	mov ebx, dword ptr [esp + 0x18]
	mov ecx, dword ptr [esp + 0x1c]
	mov edx, dword ptr [esp + 0x20]
L15CED7:
	mov eax, dword ptr [esi + 0xc]
	and eax, 0xff
	shl eax, 6
	lea eax, [ebx + eax]
	movss xmm0, dword ptr [esi]
	movss xmm1, dword ptr [esi + 4]
	movss xmm2, dword ptr [esi + 8]
	shufps xmm0, xmm0, 0
	shufps xmm1, xmm1, 0
	shufps xmm2, xmm2, 0
	mulps xmm0, xmmword ptr [eax]
	mulps xmm1, xmmword ptr [eax + 0x10]
	mulps xmm2, xmmword ptr [eax + 0x20]
	addps xmm0, xmmword ptr [eax + 0x30]
	addps xmm1, xmm2
	addps xmm0, xmm1
	movss xmm1, dword ptr [esi + 0x10]
	movss xmm2, dword ptr [esi + 0x14]
	movss xmm3, dword ptr [esi + 0x18]
	shufps xmm1, xmm1, 0
	shufps xmm2, xmm2, 0
	shufps xmm3, xmm3, 0
	mulps xmm1, xmmword ptr [eax]
	mulps xmm2, xmmword ptr [eax + 0x10]
	mulps xmm3, xmmword ptr [eax + 0x20]
	addps xmm1, xmm2
	addps xmm1, xmm3
	movss dword ptr [edi], xmm0
	shufps xmm0, xmm0, 0x39
	movss dword ptr [edi + 4], xmm0
	shufps xmm0, xmm0, 0x39
	movss dword ptr [edi + 8], xmm0
	movss dword ptr [edi + 0xc], xmm1
	shufps xmm1, xmm1, 0x39
	movss dword ptr [edi + 0x10], xmm1
	shufps xmm1, xmm1, 0x39
	movss dword ptr [edi + 0x14], xmm1
	add edi, edx
	add esi, edx
	sub edi, 4
	dec ecx
	jne L15CED7
	pop ebx
	pop edi
	pop esi
	ret
}
}

// Address: 0x0015CF80
// Status: matching
// The same for vertices without a direction
__declspec(naked) void TransformPositionsByBone(float * dest, const float * source, const float * matrices, UINT count,
		int stride) {
__asm {
	push esi
	push edi
	push ebx
	mov edi, dword ptr [esp + 0x10]
	mov esi, dword ptr [esp + 0x14]
	mov ebx, dword ptr [esp + 0x18]
	mov ecx, dword ptr [esp + 0x1c]
	mov edx, dword ptr [esp + 0x20]
L15CF97:
	mov eax, dword ptr [esi + 0xc]
	and eax, 0xff
	shl eax, 6
	lea eax, [ebx + eax]
	movss xmm0, dword ptr [esi]
	movss xmm1, dword ptr [esi + 4]
	movss xmm2, dword ptr [esi + 8]
	shufps xmm0, xmm0, 0
	shufps xmm1, xmm1, 0
	shufps xmm2, xmm2, 0
	mulps xmm0, xmmword ptr [eax]
	mulps xmm1, xmmword ptr [eax + 0x10]
	mulps xmm2, xmmword ptr [eax + 0x20]
	addps xmm0, xmmword ptr [eax + 0x30]
	addps xmm1, xmm2
	addps xmm0, xmm1
	movss dword ptr [edi], xmm0
	shufps xmm0, xmm0, 0x39
	movss dword ptr [edi + 4], xmm0
	shufps xmm0, xmm0, 0x39
	movss dword ptr [edi + 8], xmm0
	add edi, edx
	add esi, edx
	sub edi, 4
	dec ecx
	jne L15CF97
	pop ebx
	pop edi
	pop esi
	ret
	ALIGN 16
}
}

// Address: 0x0015D000
// Status: matching
// As SkinEntry, for vertices with a single bone.
void __stdcall CBufferEntryList::SkinEntryByBone(BufferEntry * entry, const float * matrices, DWORD unused) {
	BYTE * data = NULL;
	UINT count = 0;
	UINT flags = 0;
	if (this->LockVertices(entry, &data, &count, &flags) >= 0) {
		if (flags & D3DFVF_NORMAL) {
			TransformVerticesByBone((float *)data, (const float *)entry->data, matrices, count, entry->vertexSize);
		} else {
			TransformPositionsByBone((float *)data, (const float *)entry->data, matrices, count, entry->vertexSize);
		}
		this->UnlockVertices(entry);
	}
}

// Address: 0x0015D0A0
// Status: matching
__declspec(naked) void InterpolatePositions(float * dest, const float * from, const float * to, UINT count, int stride,
		float t) {
__asm {
	push ebx
	push edi
	mov edi, dword ptr [esp + 0xc]
	mov eax, dword ptr [esp + 0x10]
	mov ebx, dword ptr [esp + 0x14]
	mov ecx, dword ptr [esp + 0x18]
	mov edx, dword ptr [esp + 0x1c]
	movss xmm7, dword ptr [esp + 0x20]
	shufps xmm7, xmm7, 0
L15D0C0:
	movups xmm0, xmmword ptr [eax]
	movups xmm1, xmmword ptr [ebx]
	subps xmm1, xmm0
	mulps xmm1, xmm7
	addps xmm1, xmm0
	movss dword ptr [edi], xmm1
	shufps xmm1, xmm1, 0x39
	movss dword ptr [edi + 4], xmm1
	shufps xmm1, xmm1, 0x39
	movss dword ptr [edi + 8], xmm1
	add eax, edx
	add ebx, edx
	add edi, edx
	dec ecx
	jne L15D0C0
	pop edi
	pop ebx
	ret
	ALIGN 16
}
}

// Address: 0x0015D100
// Status: matching
// directionOffset is that of the direction, which gets the length 1 again.
__declspec(naked) void InterpolateVertices(float * dest, const float * from, const float * to, UINT count, int stride,
		float t, int directionOffset) {
__asm {
	push ebx
	push esi
	push edi
	mov edi, dword ptr [esp + 0x10]
	mov eax, dword ptr [esp + 0x14]
	mov ebx, dword ptr [esp + 0x18]
	mov ecx, dword ptr [esp + 0x1c]
	mov edx, dword ptr [esp + 0x20]
	mov esi, dword ptr [esp + 0x28]
	movss xmm7, dword ptr [esp + 0x24]
	shufps xmm7, xmm7, 0
L15D125:
	movups xmm0, xmmword ptr [eax]
	movups xmm1, xmmword ptr [ebx]
	movups xmm2, xmmword ptr [eax + esi]
	movups xmm3, xmmword ptr [ebx + esi]
	prefetchnta byte ptr [edi]
	subps xmm1, xmm0
	subps xmm3, xmm2
	mulps xmm1, xmm7
	mulps xmm3, xmm7
	addps xmm0, xmm1
	addps xmm3, xmm2
	movss xmm1, xmm3
	shufps xmm3, xmm3, 0x39
	movss xmm2, xmm3
	shufps xmm3, xmm3, 0x39
	movss xmm4, xmm1
	movss xmm5, xmm2
	movss xmm6, xmm3
	mulss xmm4, xmm1
	mulss xmm5, xmm2
	mulss xmm6, xmm3
	addss xmm4, xmm5
	addss xmm4, xmm6
	rsqrtss xmm4, xmm4
	mulss xmm1, xmm4
	mulss xmm2, xmm4
	mulss xmm3, xmm4
	movss dword ptr [edi], xmm0
	shufps xmm0, xmm0, 0x39
	movss dword ptr [edi + 4], xmm0
	shufps xmm0, xmm0, 0x39
	movss dword ptr [edi + 8], xmm0
	movss dword ptr [edi + esi], xmm1
	movss dword ptr [edi + esi + 4], xmm2
	movss dword ptr [edi + esi + 8], xmm3
	add eax, edx
	add ebx, edx
	add edi, edx
	dec ecx
	jne L15D125
	pop edi
	pop esi
	pop ebx
	ret
}
}

// Address: 0x0015D1C0
// Status: matching
// Writes the vertices between the copies of the two entries into the buffer of the first.
void __stdcall CBufferEntryList::InterpolateEntries(BufferEntry * from, BufferEntry * to, float t) {
	CVertexBuffer * buffer = from->buffer;
	{
		BYTE * data = NULL;
		if (buffer->LockVertices(&data, 0) >= 0) {
			UINT count = buffer->GetBufferProperty(eBUFFERPROPERTY_VERTEXCOUNT);
			UINT stride = buffer->GetBufferProperty(eBUFFERPROPERTY_STRIDE);
			UINT flags = buffer->GetBufferProperty(eBUFFERPROPERTY_FORMAT);
			if (flags & D3DFVF_NORMAL) {
				switch (flags & D3DFVF_POSITION_MASK) {
				case D3DFVF_XYZB1:
					InterpolateVertices((float *)data, (const float *)from->data, (const float *)to->data, count, stride, t,
							4 * sizeof(float));
					break;
				case D3DFVF_XYZB2:
					InterpolateVertices((float *)data, (const float *)from->data, (const float *)to->data, count, stride, t,
							5 * sizeof(float));
					break;
				default:
					InterpolateVertices((float *)data, (const float *)from->data, (const float *)to->data, count, stride, t,
							3 * sizeof(float));
					break;
				}
			} else {
				InterpolatePositions((float *)data, (const float *)from->data, (const float *)to->data, count, stride, t);
			}
			buffer->UnlockVertices();
		}
	}
}

// Address: 0x0015D2E0
// Status: matching
// Puts the vertices of the copy back, after skinning.
void __stdcall CBufferEntryList::CopyEntryToBuffer(BufferEntry * entry) {
	CVertexBuffer * buffer = entry->buffer;
	UINT stride = buffer->GetBufferProperty(eBUFFERPROPERTY_STRIDE);
	UINT count = buffer->GetBufferProperty(eBUFFERPROPERTY_VERTEXCOUNT);
	{
		BYTE * data = NULL;
		HRESULT hr = buffer->LockVertices(&data, 0);
		if (hr >= 0) {
			DWORD flags = buffer->GetBufferProperty(eBUFFERPROPERTY_FORMAT);
			const BYTE * source;
			if (flags & D3DFVF_NORMAL) {
				int offset;
				switch (flags & D3DFVF_POSITION_MASK) {
				case D3DFVF_XYZB1:
					offset = 4 * sizeof(float);
					break;
				case D3DFVF_XYZB2:
					offset = 5 * sizeof(float);
					break;
				default:
					offset = 3 * sizeof(float);
					break;
				}
				source = (const BYTE *)entry->data;
				do {
					vCopy(data, source);
					vCopy(data + offset, source + offset);
					source += stride;
					data += stride;
				} while (--count != 0);
			} else {
				source = (const BYTE *)entry->data;
				do {
					vCopy(data, source);
					source += stride;
					data += stride;
				} while (--count != 0);
			}
			buffer->UnlockVertices();
		}
	}
}

// Address: 0x0015D3F0
// Status: matching
// Whether an outline can be made of a mesh with this layout: it needs the normals. The tests that break put the failure
// behind the inner switch.
HRESULT __fastcall IsLayoutSupported(DWORD flags) {
	switch (flags & D3DFVF_POSITION_MASK) {
	case D3DFVF_XYZB2:
		if (!(flags & eVERTEXFORMAT_LASTBETAPBYTE4)) {
			break;
		}
	case D3DFVF_XYZ:
	case D3DFVF_XYZB1:
		if (!(flags & D3DFVF_NORMAL)) {
			break;
		}
		switch (flags & D3DFVF_TEXCOUNT_MASK) {
		case D3DFVF_TEX0:
		case D3DFVF_TEX1:
		case D3DFVF_TEX2:
		case D3DFVF_TEX3:
		case D3DFVF_TEX4:
			return 0;
		}
	}
	return E_NOTIMPL;
}

// The floats of a set of texture coordinates (D3DFVF_TEXCOORDSIZE). The outlines have their own, as they have their own
// check of the layout: were it the TexCoordFloatCount below, WriteOutlineVertices would wait for that and come out last.
static inline int TexCoordSize(DWORD flags, int set) {
	switch ((flags >> (set * 2 + 16)) & 3) {
	case D3DFVF_TEXTUREFORMAT3:
		return 3;
	case D3DFVF_TEXTUREFORMAT4:
		return 4;
	case D3DFVF_TEXTUREFORMAT1:
		return 1;
	}
	return 2;
}

// Address: 0x0015D450
// Status: matching
// Writes the vertices moved by width along their normals, all in one colour. The other parts of the vertex are left out.
// The sets are counted by a chain of ifs; a switch gives another order of tests.
HRESULT __stdcall WriteOutlineVertices(CBufferEntryList * self, float * destBuffer, DWORD destFlags,
		const MeshDescription * mesh, DWORD color, float width) {
	UINT i;
	const float * source = (const float *)mesh->vertices;
	float * dest = destBuffer;
	for (i = 0; i < mesh->vertexCount; i++) {
		DWORD kind = mesh->flags & D3DFVF_POSITION_MASK;
		DWORD destKind = destFlags & D3DFVF_POSITION_MASK;
		if (destKind == D3DFVF_XYZ) {
			if (kind == D3DFVF_XYZ) {
				dest[0] = width * source[3] + source[0];
				dest[1] = width * source[4] + source[1];
				dest[2] = width * source[5] + source[2];
				source += 3;
			} else if (kind == D3DFVF_XYZB1) {
				dest[0] = width * source[4] + source[0];
				dest[1] = width * source[5] + source[1];
				dest[2] = width * source[6] + source[2];
				source += 4;
			} else {
				dest[0] = width * source[5] + source[0];
				dest[1] = width * source[6] + source[1];
				dest[2] = width * source[7] + source[2];
				source += 5;
			}
			dest += 3;
		} else if (destKind == D3DFVF_XYZB1) {
			if (kind == D3DFVF_XYZ) {
				dest[0] = width * source[3] + source[0];
				dest[1] = width * source[4] + source[1];
				dest[2] = width * source[5] + source[2];
				dest[3] = 0.0f;
				source += 3;
			} else if (kind == D3DFVF_XYZB1) {
				dest[0] = width * source[4] + source[0];
				dest[1] = width * source[5] + source[1];
				dest[2] = width * source[6] + source[2];
				if (mesh->flags & eVERTEXFORMAT_LASTBETAPBYTE4) {
					if (destFlags & eVERTEXFORMAT_LASTBETAPBYTE4) {
						dest[3] = source[3];
					} else {
						dest[3] = 0.0f;
					}
				} else {
					if (destFlags & eVERTEXFORMAT_LASTBETAPBYTE4) {
						dest[3] = 0.0f;
					} else {
						dest[3] = source[3];
					}
				}
				source += 4;
			} else {
				dest[0] = width * source[5] + source[0];
				dest[1] = width * source[6] + source[1];
				dest[2] = width * source[7] + source[2];
				if (mesh->flags & eVERTEXFORMAT_LASTBETAPBYTE4) {
					if (destFlags & eVERTEXFORMAT_LASTBETAPBYTE4) {
						dest[3] = source[4];
					} else {
						dest[3] = source[3];
					}
				} else {
					if (destFlags & eVERTEXFORMAT_LASTBETAPBYTE4) {
						dest[3] = 0.0f;
					} else {
						dest[3] = source[3];
					}
				}
				source += 5;
			}
			dest += 4;
		} else {
			if (kind == D3DFVF_XYZ) {
				dest[0] = width * source[3] + source[0];
				dest[1] = width * source[4] + source[1];
				dest[2] = width * source[5] + source[2];
				dest[3] = 0.0f;
				dest[4] = 0.0f;
				source += 3;
			} else if (kind == D3DFVF_XYZB1) {
				dest[0] = width * source[4] + source[0];
				dest[1] = width * source[5] + source[1];
				dest[2] = width * source[6] + source[2];
				if (mesh->flags & eVERTEXFORMAT_LASTBETAPBYTE4) {
					if (destFlags & eVERTEXFORMAT_LASTBETAPBYTE4) {
						dest[3] = 0.0f;
						dest[4] = source[3];
					} else {
						dest[3] = source[3];
						dest[4] = source[3];
					}
				} else {
					if (destFlags & eVERTEXFORMAT_LASTBETAPBYTE4) {
						dest[3] = source[3];
						dest[4] = 0.0f;
					} else {
						dest[3] = source[3];
						dest[4] = source[3];
					}
				}
				source += 4;
			} else {
				dest[0] = width * source[5] + source[0];
				dest[1] = width * source[6] + source[1];
				dest[2] = width * source[7] + source[2];
				dest[3] = source[3];
				dest[4] = source[4];
				source += 5;
			}
			dest += 5;
		}
		*(DWORD *)dest = color;
		dest++;
		if (mesh->flags & D3DFVF_NORMAL) {
			source += 3;
		}
		if (mesh->flags & D3DFVF_DIFFUSE) {
			source += 1;
		}
		if (mesh->flags & D3DFVF_SPECULAR) {
			source += 1;
		}
		DWORD sets = mesh->flags & D3DFVF_TEXCOUNT_MASK;
		if (sets == D3DFVF_TEX1) {
			source += TexCoordSize(mesh->flags, 0);
		} else if (sets == D3DFVF_TEX2) {
			source += TexCoordSize(mesh->flags, 0);
			source += TexCoordSize(mesh->flags, 1);
		} else if (sets == D3DFVF_TEX3) {
			source += TexCoordSize(mesh->flags, 0);
			source += TexCoordSize(mesh->flags, 1);
			source += TexCoordSize(mesh->flags, 2);
		} else if (sets == D3DFVF_TEX4) {
			source += TexCoordSize(mesh->flags, 0);
			source += TexCoordSize(mesh->flags, 1);
			source += TexCoordSize(mesh->flags, 2);
			source += TexCoordSize(mesh->flags, 3);
		}
	}
	return 0;
}

// Address: 0x0015D950
// Status: matching
// The sign bit of flags wraps the memory of the caller (SetMemory).
HRESULT CBufferEntryList::MakeMeshBuffer(const MeshDescription * mesh, DWORD format, DWORD bufferFlags, int flags,
		CVertexBuffer * * out) {
	if (!((DWORD)flags & eMESHENTRY_WRAPMEMORY)) {
		return g_drawGraphics->CreateBuffers(format, mesh->vertexCount, mesh->indexCount, bufferFlags,
				(CVertexBuffer * *)out);
	}
	WrapDescription description;
	description.vertexMemory = this->vertexMemory;
	description.format = format;
	description.vertexCount = mesh->vertexCount;
	description.indexMemory = this->indexMemory;
	description.indexCount = mesh->indexCount;
	description.reserved = 0;
	return g_drawGraphics->WrapBuffers(&description, (CWrappedBuffer * *)out);
}

// Address: 0x0015D9E0
// Status: matching
// Makes an entry of the outline of a mesh: the mesh made wider by width, in one colour. flags are
// eMESHENTRY_COPY, SKIN and SKINBYBONE.
BufferEntry * __stdcall CBufferEntryList::MakeOutlineEntry(DWORD color, float width, const MeshDescription * mesh,
		DWORD flags) {
	if (mesh != NULL) {
		DWORD layout = mesh->flags;
		if (IsLayoutSupported(layout) >= 0) {
			BufferEntry * entry = freeEntry(this);
			if (entry != NULL) {
				DWORD format;
				DWORD wide = 0;
				if (flags & eBUFFERFLAG_UNUSED_0x100) {
					wide = eBUFFERFLAG_UNUSED_0x100;
				}
				if (flags & (eMESHENTRY_SKIN | eMESHENTRY_SKINBYBONE)) {
					format = D3DFVF_XYZ | D3DFVF_DIFFUSE;
				} else {
					switch (layout & D3DFVF_POSITION_MASK) {
					case D3DFVF_XYZB1:
						format = D3DFVF_XYZB1 | D3DFVF_DIFFUSE;
						break;
					case D3DFVF_XYZB2:
						format = D3DFVF_XYZB2 | D3DFVF_DIFFUSE | eVERTEXFORMAT_LASTBETAPBYTE4;
						break;
					default:
						format = D3DFVF_XYZ | D3DFVF_DIFFUSE;
						break;
					}
				}
				CVertexBuffer * buffer = NULL;
				if (this->MakeMeshBuffer(mesh, format, wide, flags, &buffer) >= 0) {
					BYTE * data = NULL;
					HRESULT res = buffer->LockVertices(&data, 0);
					if (res >= 0) {
						if (mesh->vertices != NULL) {
							res = WriteOutlineVertices(this, (float *)data, format, mesh, color, width);
						}
						buffer->UnlockVertices();
						if (res >= 0 && mesh->indexCount != 0) {
							res = buffer->GetIndexData((WORD * *)&data, 0);
							if (res >= 0) {
								if (mesh->indices != NULL) {
									memcpy(data, mesh->indices, mesh->indexCount * 2);
								}
								buffer->UnlockIndices();
							}
						}
					}
					UINT vertexSize = 0;
					BYTE * memory = NULL;
					if (res >= 0) {
						if (flags & (eMESHENTRY_COPY | eMESHENTRY_SKIN | eMESHENTRY_SKINBYBONE)) {
							vertexSize = buffer->GetBufferProperty(eBUFFERPROPERTY_STRIDE);
							if (flags & eMESHENTRY_SKIN) {
								vertexSize += 8;
								format = D3DFVF_XYZB2 | D3DFVF_DIFFUSE | eVERTEXFORMAT_LASTBETAPBYTE4;
							} else if (flags & eMESHENTRY_SKINBYBONE) {
								vertexSize += 4;
								format = D3DFVF_XYZB1 | D3DFVF_DIFFUSE | eVERTEXFORMAT_LASTBETAPBYTE4;
							}
							memory = (BYTE *)AllocZeroedMemory(mesh->vertexCount * vertexSize);
							if (memory == NULL) {
								goto release;
							}
							if (mesh->vertices != NULL) {
								WriteOutlineVertices(this, (float *)memory, format, mesh, 0, width);
							}
							ChangeProtection(memory, mesh->vertexCount * vertexSize, PAGE_READONLY);
						}
						entry->vertexSize = vertexSize;
						entry->data = memory;
						entry->buffer = buffer;
						entry->format = format;
						entry->flags = mesh->primitiveKind;
						entry->bufferFlags = wide;
						return entry;
					}
release:
					while (buffer->Release() != 0) {}
				}
			}
		}
	}
	return NULL;
}

// Address: 0x0015DC20
// Status: matching
// Whether ConvertMeshVertices can read or write a layout.
static inline HRESULT CheckMeshLayout(DWORD flags) {
	switch (flags & D3DFVF_POSITION_MASK) {
	case D3DFVF_XYZB2:
		if (!(flags & eVERTEXFORMAT_LASTBETAPBYTE4)) {
			break;
		}
	case D3DFVF_XYZ:
	case D3DFVF_XYZB1:
		switch (flags & D3DFVF_TEXCOUNT_MASK) {
		case D3DFVF_TEX0:
		case D3DFVF_TEX1:
		case D3DFVF_TEX2:
		case D3DFVF_TEX3:
		case D3DFVF_TEX4:
			return 0;
		}
	}
	return E_NOTIMPL;
}

// Address: 0x0015DC70
// Status: matching
// The floats of a set of texture coordinates (D3DFVF_TEXCOORDSIZE)
static inline int TexCoordFloatCount(DWORD flags, int set) {
	switch ((flags >> (set * 2 + 16)) & 3) {
	case D3DFVF_TEXTUREFORMAT3:
		return 3;
	case D3DFVF_TEXTUREFORMAT4:
		return 4;
	case D3DFVF_TEXTUREFORMAT1:
		return 1;
	}
	return 2;
}

// Address: 0x0015DCA0
// Status: matching
// Repeats the floats of source when dest takes more of them.
static void CopyRepeatedFloats(UINT count, UINT period, const DWORD * source, DWORD * dest) {
	if (count >= period) {
		for (UINT i = 0; i < count; i++) {
			dest[i] = source[i % period];
		}
	} else {
		for (UINT i = 0; i < count; i++) {
			dest[i] = source[i];
		}
	}
}

// Address: 0x0015DCE0
// Status: matching
// Writes the vertices of a mesh in the layout of destFlags. What the mesh doesn't have gets a default (the texture
// coordinates those of the set before). flags are eMESHENTRY_LIGHT and TANGENTS, which needs a mesh and a layout for
// it.
// Original defects: when lit, the specular colour of a mesh with both colours is read from the word behind it; and four
// sets for a mesh without any move dest on by six words of the eight.
HRESULT __stdcall ConvertMeshVertices(CBufferEntryList * self, DWORD * destBuffer, DWORD destFlags,
		const MeshDescription * mesh, DWORD flags) {
	if (CheckMeshLayout(destFlags) >= 0) {
		DWORD destKind = destFlags & D3DFVF_POSITION_MASK;
		DWORD destSets = destFlags & D3DFVF_TEXCOUNT_MASK;
		if (CheckMeshLayout(mesh->flags) >= 0
			&& (!(flags & eMESHENTRY_LIGHT) || ((destFlags & (D3DFVF_DIFFUSE | D3DFVF_SPECULAR)) &&
					(mesh->flags & D3DFVF_NORMAL)))
			&& (!(flags & eMESHENTRY_TANGENTS) || ((destFlags & D3DFVF_NORMAL) && (destFlags & D3DFVF_DIFFUSE) &&
					(destFlags & D3DFVF_SPECULAR) && destSets != 0 && (mesh->flags & D3DFVF_NORMAL) &&
					(mesh->flags & D3DFVF_TEXCOUNT_MASK)))) {
			DWORD * dest = destBuffer;
			const DWORD * source = (const DWORD *)mesh->vertices;
			for (UINT i = 0; i < mesh->vertexCount; i++) {
				const DWORD * vertex = source;
				DWORD srcKind = mesh->flags & D3DFVF_POSITION_MASK;
				if (destKind == D3DFVF_XYZ) {
					if (srcKind == D3DFVF_XYZ) {
						dest[0] = source[0];
						dest[1] = source[1];
						dest[2] = source[2];
						source += 3;
					} else if (srcKind == D3DFVF_XYZB1) {
						dest[0] = source[0];
						dest[1] = source[1];
						dest[2] = source[2];
						source += 4;
					} else {
						dest[0] = source[0];
						dest[1] = source[1];
						dest[2] = source[2];
						source += 5;
					}
					dest += 3;
				} else if (destKind == D3DFVF_XYZB1) {
					if (srcKind == D3DFVF_XYZ) {
						dest[0] = source[0];
						dest[1] = source[1];
						dest[2] = source[2];
						dest[3] = 0;
						source += 3;
					} else if (srcKind == D3DFVF_XYZB1) {
						dest[0] = source[0];
						dest[1] = source[1];
						dest[2] = source[2];
						if (mesh->flags & eVERTEXFORMAT_LASTBETAPBYTE4) {
							if (destFlags & eVERTEXFORMAT_LASTBETAPBYTE4) {
								dest[3] = source[3];
							} else {
								dest[3] = 0;
							}
						} else {
							if (destFlags & eVERTEXFORMAT_LASTBETAPBYTE4) {
								dest[3] = 0;
							} else {
								dest[3] = source[3];
							}
						}
						source += 4;
					} else {
						dest[0] = source[0];
						dest[1] = source[1];
						dest[2] = source[2];
						if (mesh->flags & eVERTEXFORMAT_LASTBETAPBYTE4) {
							if (destFlags & eVERTEXFORMAT_LASTBETAPBYTE4) {
								dest[3] = source[4];
							} else {
								dest[3] = source[3];
							}
						} else {
							if (destFlags & eVERTEXFORMAT_LASTBETAPBYTE4) {
								dest[3] = 0;
							} else {
								dest[3] = source[3];
							}
						}
						source += 5;
					}
					dest += 4;
				} else {
					if (srcKind == D3DFVF_XYZ) {
						dest[0] = source[0];
						dest[1] = source[1];
						dest[2] = source[2];
						dest[3] = 0;
						dest[4] = 0;
						source += 3;
					} else if (srcKind == D3DFVF_XYZB1) {
						dest[0] = source[0];
						dest[1] = source[1];
						dest[2] = source[2];
						if (mesh->flags & eVERTEXFORMAT_LASTBETAPBYTE4) {
							if (destFlags & eVERTEXFORMAT_LASTBETAPBYTE4) {
								dest[3] = 0;
								dest[4] = source[3];
							} else {
								dest[3] = source[3];
								dest[4] = source[3];
							}
						} else {
							if (destFlags & eVERTEXFORMAT_LASTBETAPBYTE4) {
								dest[3] = source[3];
								dest[4] = 0;
							} else {
								dest[3] = source[3];
								dest[4] = source[3];
							}
						}
						source += 4;
					} else {
						dest[0] = source[0];
						dest[1] = source[1];
						dest[2] = source[2];
						dest[3] = source[3];
						dest[4] = source[4];
						source += 5;
					}
					dest += 5;
				}
				const DWORD * afterPosition = source;
				DWORD srcNormal = mesh->flags & D3DFVF_NORMAL;
				if (destFlags & D3DFVF_NORMAL) {
					if (srcNormal) {
						dest[0] = source[0];
						dest[1] = source[1];
						dest[2] = source[2];
						source += 3;
						dest += 3;
					} else {
						dest[0] = 0;
						dest[1] = 0;
						((float *)dest)[2] = 1.0f;
						dest += 3;
					}
				} else if (srcNormal) {
					source += 3;
				}
				if (flags & eMESHENTRY_LIGHT) {
					DWORD colors[2];
					if (mesh->flags & (D3DFVF_DIFFUSE | D3DFVF_SPECULAR)) {
						if (mesh->flags & D3DFVF_DIFFUSE) {
							colors[0] = source[0];
							source++;
							if (mesh->flags & D3DFVF_SPECULAR) {
								colors[1] = source[1];
								source++;
							} else {
								colors[1] = 0;
							}
						} else {
							if (mesh->flags & D3DFVF_SPECULAR) {
								colors[0] = 0xFFFFFFFF;
								colors[1] = source[0];
								source++;
							}
						}
						g_drawGraphics->ComputeVertexLighting(colors, (D3DVECTOR *)vertex, (D3DVECTOR *)afterPosition, colors);
					} else {
						g_drawGraphics->ComputeVertexLighting(colors, (D3DVECTOR *)vertex, (D3DVECTOR *)afterPosition, NULL);
					}
					if (destFlags & D3DFVF_DIFFUSE) {
						*dest = colors[0];
						dest++;
					}
					if (destFlags & D3DFVF_SPECULAR) {
						*dest = colors[1];
						dest++;
					}
				} else {
					DWORD srcDiffuse = mesh->flags & D3DFVF_DIFFUSE;
					if (destFlags & D3DFVF_DIFFUSE) {
						if (srcDiffuse) {
							*dest = *source;
							source++;
							dest++;
						} else {
							*dest = 0xFFFFFFFF;
							dest++;
						}
					} else if (srcDiffuse) {
						source++;
					}
					DWORD srcSpecular = mesh->flags & D3DFVF_SPECULAR;
					if (destFlags & D3DFVF_SPECULAR) {
						if (srcSpecular) {
							*dest = *source;
							source++;
							dest++;
						} else {
							*dest = 0;
							dest++;
						}
					} else if (srcSpecular) {
						source++;
					}
				}
				DWORD srcSets = mesh->flags & D3DFVF_TEXCOUNT_MASK;
				if (destSets == 0) {
					if (srcSets == D3DFVF_TEX1) {
						source += TexCoordFloatCount(mesh->flags, 0);
					} else if (srcSets == D3DFVF_TEX2) {
						source += TexCoordFloatCount(mesh->flags, 1) + TexCoordFloatCount(mesh->flags, 0);
					} else if (srcSets == D3DFVF_TEX3) {
						source += TexCoordFloatCount(mesh->flags, 2) + TexCoordFloatCount(mesh->flags, 1) +
								TexCoordFloatCount(mesh->flags, 0);
					} else if (srcSets == D3DFVF_TEX4) {
						source += TexCoordFloatCount(mesh->flags, 3) + TexCoordFloatCount(mesh->flags, 2) +
								TexCoordFloatCount(mesh->flags, 1) + TexCoordFloatCount(mesh->flags, 0);
					}
				} else if (destSets == D3DFVF_TEX1) {
					if (srcSets == 0) {
						dest[0] = dest[1] = 0;
						dest += 2;
					} else {
						UINT srcSize = TexCoordFloatCount(mesh->flags, 0);
						UINT destSize = TexCoordFloatCount(destFlags, 0);
						CopyRepeatedFloats(destSize, srcSize, source, dest);
						source += srcSize;
						dest += destSize;
						if (srcSets == D3DFVF_TEX2) {
							source += TexCoordFloatCount(mesh->flags, 1);
						} else if (srcSets == D3DFVF_TEX3) {
							source += TexCoordFloatCount(mesh->flags, 2) + TexCoordFloatCount(mesh->flags, 1);
						} else if (srcSets == D3DFVF_TEX4) {
							source += TexCoordFloatCount(mesh->flags, 3) + TexCoordFloatCount(mesh->flags, 2) +
									TexCoordFloatCount(mesh->flags, 1);
						}
					}
				} else if (destSets == D3DFVF_TEX2) {
					if (srcSets == 0) {
						dest[0] = dest[1] = 0;
						dest[2] = dest[3] = 0;
						dest += 4;
					} else if (srcSets == D3DFVF_TEX1) {
						UINT srcSize = TexCoordFloatCount(mesh->flags, 0);
						UINT destSize = TexCoordFloatCount(destFlags, 0);
						CopyRepeatedFloats(destSize, srcSize, source, dest);
						dest += destSize;
						destSize = TexCoordFloatCount(destFlags, 1);
						CopyRepeatedFloats(destSize, srcSize, source, dest);
						source += srcSize;
						dest += destSize;
					} else {
						UINT srcSize = TexCoordFloatCount(mesh->flags, 0);
						UINT destSize = TexCoordFloatCount(destFlags, 0);
						CopyRepeatedFloats(destSize, srcSize, source, dest);
						const DWORD * second = source + srcSize;
						dest += destSize;
						srcSize = TexCoordFloatCount(mesh->flags, 1);
						destSize = TexCoordFloatCount(destFlags, 1);
						CopyRepeatedFloats(destSize, srcSize, second, dest);
						dest += destSize;
						source = second + srcSize;
						if (srcSets == D3DFVF_TEX3) {
							source += TexCoordFloatCount(mesh->flags, 2);
						} else if (srcSets == D3DFVF_TEX4) {
							source += TexCoordFloatCount(mesh->flags, 3) + TexCoordFloatCount(mesh->flags, 2);
						}
					}
				} else if (destSets == D3DFVF_TEX3) {
					if (srcSets == 0) {
						dest[0] = dest[1] = 0;
						dest[2] = dest[3] = 0;
						dest[4] = dest[5] = 0;
						dest += 6;
					} else if (srcSets == D3DFVF_TEX1) {
						UINT srcSize = TexCoordFloatCount(mesh->flags, 0);
						UINT destSize = TexCoordFloatCount(destFlags, 0);
						CopyRepeatedFloats(destSize, srcSize, source, dest);
						dest += destSize;
						destSize = TexCoordFloatCount(destFlags, 1);
						CopyRepeatedFloats(destSize, srcSize, source, dest);
						dest += destSize;
						destSize = TexCoordFloatCount(destFlags, 2);
						CopyRepeatedFloats(destSize, srcSize, source, dest);
						source += srcSize;
						dest += destSize;
					} else if (srcSets == D3DFVF_TEX2) {
						UINT size0 = TexCoordFloatCount(mesh->flags, 0);
						UINT destSize = TexCoordFloatCount(destFlags, 0);
						CopyRepeatedFloats(destSize, size0, source, dest);
						const DWORD * second = source + size0;
						dest += destSize;
						UINT size1 = TexCoordFloatCount(mesh->flags, 1);
						destSize = TexCoordFloatCount(destFlags, 1);
						CopyRepeatedFloats(destSize, size1, second, dest);
						dest += destSize;
						destSize = TexCoordFloatCount(destFlags, 2);
						CopyRepeatedFloats(destSize, size1, second, dest);
						source = second + size1;
						dest += destSize;
					} else {
						UINT size0 = TexCoordFloatCount(mesh->flags, 0);
						UINT destSize = TexCoordFloatCount(destFlags, 0);
						CopyRepeatedFloats(destSize, size0, source, dest);
						const DWORD * second = source + size0;
						dest += destSize;
						UINT size1 = TexCoordFloatCount(mesh->flags, 1);
						destSize = TexCoordFloatCount(destFlags, 1);
						CopyRepeatedFloats(destSize, size1, second, dest);
						const DWORD * third = second + size1;
						dest += destSize;
						UINT size2 = TexCoordFloatCount(mesh->flags, 2);
						destSize = TexCoordFloatCount(destFlags, 2);
						CopyRepeatedFloats(destSize, size2, third, dest);
						source = third + size2;
						dest += destSize;
						if (srcSets == D3DFVF_TEX4) {
							source += TexCoordFloatCount(mesh->flags, 3);
						}
					}
				} else {
					if (destSets != D3DFVF_TEX4) {
						return E_UNEXPECTED;
					}
					if (srcSets == 0) {
						dest[0] = dest[1] = 0;
						dest[2] = dest[3] = 0;
						dest[4] = dest[5] = 0;
						dest[6] = dest[7] = 0;
						dest += 6;
					} else if (srcSets == D3DFVF_TEX1) {
						UINT srcSize = TexCoordFloatCount(mesh->flags, 0);
						UINT destSize = TexCoordFloatCount(destFlags, 0);
						CopyRepeatedFloats(destSize, srcSize, source, dest);
						dest += destSize;
						destSize = TexCoordFloatCount(destFlags, 1);
						CopyRepeatedFloats(destSize, srcSize, source, dest);
						dest += destSize;
						destSize = TexCoordFloatCount(destFlags, 2);
						CopyRepeatedFloats(destSize, srcSize, source, dest);
						dest += destSize;
						destSize = TexCoordFloatCount(destFlags, 3);
						CopyRepeatedFloats(destSize, srcSize, source, dest);
						source += srcSize;
						dest += destSize;
					} else if (srcSets == D3DFVF_TEX2) {
						UINT size0 = TexCoordFloatCount(mesh->flags, 0);
						UINT destSize = TexCoordFloatCount(destFlags, 0);
						CopyRepeatedFloats(destSize, size0, source, dest);
						const DWORD * second = source + size0;
						dest += destSize;
						UINT size1 = TexCoordFloatCount(mesh->flags, 1);
						destSize = TexCoordFloatCount(destFlags, 1);
						CopyRepeatedFloats(destSize, size1, second, dest);
						dest += destSize;
						destSize = TexCoordFloatCount(destFlags, 2);
						CopyRepeatedFloats(destSize, size1, second, dest);
						dest += destSize;
						destSize = TexCoordFloatCount(destFlags, 3);
						CopyRepeatedFloats(destSize, size1, second, dest);
						source = second + size1;
						dest += destSize;
					} else if (srcSets == D3DFVF_TEX3) {
						UINT size0 = TexCoordFloatCount(mesh->flags, 0);
						UINT destSize = TexCoordFloatCount(destFlags, 0);
						CopyRepeatedFloats(destSize, size0, source, dest);
						const DWORD * second = source + size0;
						dest += destSize;
						UINT size1 = TexCoordFloatCount(mesh->flags, 1);
						destSize = TexCoordFloatCount(destFlags, 1);
						CopyRepeatedFloats(destSize, size1, second, dest);
						const DWORD * third = second + size1;
						dest += destSize;
						UINT size2 = TexCoordFloatCount(mesh->flags, 2);
						destSize = TexCoordFloatCount(destFlags, 2);
						CopyRepeatedFloats(destSize, size2, third, dest);
						dest += destSize;
						destSize = TexCoordFloatCount(destFlags, 3);
						CopyRepeatedFloats(destSize, size2, third, dest);
						source = third + size2;
						dest += destSize;
					} else {
						UINT size0 = TexCoordFloatCount(mesh->flags, 0);
						UINT destSize = TexCoordFloatCount(destFlags, 0);
						CopyRepeatedFloats(destSize, size0, source, dest);
						const DWORD * second = source + size0;
						dest += destSize;
						UINT size1 = TexCoordFloatCount(mesh->flags, 1);
						destSize = TexCoordFloatCount(destFlags, 1);
						CopyRepeatedFloats(destSize, size1, second, dest);
						const DWORD * third = second + size1;
						dest += destSize;
						UINT size2 = TexCoordFloatCount(mesh->flags, 2);
						destSize = TexCoordFloatCount(destFlags, 2);
						CopyRepeatedFloats(destSize, size2, third, dest);
						const DWORD * fourth = third + size2;
						dest += destSize;
						UINT size3 = TexCoordFloatCount(mesh->flags, 3);
						destSize = TexCoordFloatCount(destFlags, 3);
						CopyRepeatedFloats(destSize, size3, fourth, dest);
						dest += destSize;
						source = fourth + size3;
					}
				}
			}
			return 0;
		}
	}
	return E_NOTIMPL;
}

// Address: 0x0015E8D0
// Status: matching
// Makes an entry of a mesh, in the given layout; flags are eMESHENTRY_*. With SKIN or SKINBYBONE the bones are in the copy
// alone, and the buffer has only the positions.
BufferEntry * __stdcall CBufferEntryList::MakeEntryFromMesh(DWORD layout, const MeshDescription * mesh, DWORD flags) {
	HRESULT res;
	if (mesh != NULL) {
		BufferEntry * entry = freeEntry(this);
		if (entry != NULL) {
			DWORD wide = 0;
			if (flags & eBUFFERFLAG_UNUSED_0x100) {
				wide = eBUFFERFLAG_UNUSED_0x100;
			}
			DWORD origLayout = layout;
			if (flags & (eMESHENTRY_SKIN | eMESHENTRY_SKINBYBONE)) {
				layout = (layout & ~(eVERTEXFORMAT_LASTBETAPBYTE4 | D3DFVF_XYZB4)) | D3DFVF_XYZ;
			}
			CVertexBuffer * buffer = NULL;
			if (this->MakeMeshBuffer(mesh, layout, wide, flags, &buffer) >= 0) {
				BYTE * data = NULL;
				res = buffer->LockVertices(&data, 0);
				if (res >= 0) {
					if (mesh->vertices != NULL) {
						if (layout == mesh->flags) {
							memcpy(data, mesh->vertices, mesh->stride * mesh->vertexCount);
						} else {
							res = ConvertMeshVertices(this, (DWORD *)data, layout, mesh, flags);
						}
					}
					buffer->UnlockVertices();
					if (flags & eMESHENTRY_TANGENTS) {
						res = WriteTangents(this, buffer, layout, mesh);
					}
					if (res >= 0 && mesh->indexCount != 0) {
						res = buffer->GetIndexData((WORD * *)&data, 0);
						if (res >= 0) {
							if (mesh->indices != NULL) {
								memcpy(data, mesh->indices, mesh->indexCount * 2);
							}
							buffer->UnlockIndices();
						}
					}
				}
				UINT vertexSize = 0;
				BYTE * memory = NULL;
				if (res >= 0) {
					if (flags & (eMESHENTRY_COPY | eMESHENTRY_SKIN | eMESHENTRY_SKINBYBONE)) {
						vertexSize = buffer->GetBufferProperty(eBUFFERPROPERTY_STRIDE);
						if (flags & eMESHENTRY_SKIN) {
							vertexSize += 8;
						} else if (flags & eMESHENTRY_SKINBYBONE) {
							vertexSize += 4;
						}
						memory = (BYTE *)AllocZeroedMemory(mesh->vertexCount * vertexSize);
						if (memory == NULL) {
							goto release;
						}
						if (mesh->vertices != NULL) {
							if (origLayout == mesh->flags) {
								memcpy(memory, mesh->vertices, mesh->stride * mesh->vertexCount);
							} else {
								ConvertMeshVertices(this, (DWORD *)memory, origLayout, mesh, flags);
							}
						}
						ChangeProtection(memory, mesh->vertexCount * vertexSize, PAGE_READONLY);
					}
					entry->buffer = buffer;
					entry->data = memory;
					entry->vertexSize = vertexSize;
					entry->format = origLayout;
					entry->flags = mesh->primitiveKind;
					entry->bufferFlags = wide;
					return entry;
				}
release:
				while (buffer->Release() != 0) {}
			}
		}
	}
	return NULL;
}
