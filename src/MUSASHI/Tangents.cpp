/* JSRF Decompilation: MUSASHI/Tangents.cpp
The tangents of a mesh, the keys of the curves, and the constructors of the linear curve and of the cubic one's base.
*/

#include "fold_Tangents.h"
#include "DrawObjects.hpp"

#include "Curves.hpp"
#include "PaddedVector.hpp"

// Address: 0x0015EB70
// Status: matching
// Writes the tangent and the binormal of every vertex into the place of its two colours, as bytes around 0x80: the sums
// over the triangles that have the vertex, each by the change of u or of v along an edge. S_FALSE without a buffer,
// vertices or indices. The scaling is written in both arms of a test, and the corners are read from tri: a local for one of
// them gives other registers.
HRESULT __stdcall WriteTangents(void * unused, CVertexBuffer * buffer, DWORD format, const MeshDescription * mesh) {
	if (buffer == NULL || mesh->vertices == NULL || mesh->indices == NULL) {
		return 1;
	}
	BYTE * data = NULL;
	HRESULT res = buffer->LockVertices(&data, 0);
	if (res >= 0) {
		UINT stride = buffer->GetBufferProperty(eBUFFERPROPERTY_STRIDE);
		DWORD meshFlags = mesh->flags;
		UINT meshOffset;
		switch (meshFlags & D3DFVF_POSITION_MASK) {
		case D3DFVF_XYZ:
			meshOffset = 3;
			break;
		case D3DFVF_XYZB1:
			meshOffset = 4;
			break;
		default:
			meshOffset = 5;
			break;
		}
		if (meshFlags & D3DFVF_NORMAL) {
			meshOffset += 3;
		}
		if (meshFlags & D3DFVF_DIFFUSE) {
			meshOffset += 1;
		}
		if (meshFlags & D3DFVF_SPECULAR) {
			meshOffset += 1;
		}
		UINT destOffset;
		switch (format & D3DFVF_POSITION_MASK) {
		case D3DFVF_XYZ:
			destOffset = 3;
			break;
		case D3DFVF_XYZB1:
			destOffset = 4;
			break;
		default:
			destOffset = 5;
			break;
		}
		if (format & D3DFVF_NORMAL) {
			destOffset += 3;
		}
		UINT v = 0;
		if (mesh->vertexCount > 0) {
			do {
				PaddedVector sum0;
				vZero(&sum0);
				PaddedVector sum1;
				vZero(&sum1);
				if (mesh->primitiveKind == eMESHKIND_STRIP) {
					for (UINT i = 0; i < mesh->indexCount - 2; i++) {
						PaddedVector t;
						const WORD * tri = mesh->indices + i;
						const D3DVECTOR * p0;
						const D3DVECTOR * p1;
						const D3DVECTOR * p2;
						if (tri[0] == v) {
							p0 = (const D3DVECTOR *)(mesh->vertices + tri[0] * mesh->stride);
							p1 = (const D3DVECTOR *)(mesh->vertices + tri[1] * mesh->stride);
							p2 = (const D3DVECTOR *)(mesh->vertices + tri[2] * mesh->stride);
						} else if (tri[1] == v) {
							p0 = (const D3DVECTOR *)(mesh->vertices + tri[1] * mesh->stride);
							p1 = (const D3DVECTOR *)(mesh->vertices + tri[2] * mesh->stride);
							p2 = (const D3DVECTOR *)(mesh->vertices + tri[0] * mesh->stride);
						} else if (tri[2] == v) {
							p0 = (const D3DVECTOR *)(mesh->vertices + tri[2] * mesh->stride);
							p1 = (const D3DVECTOR *)(mesh->vertices + tri[0] * mesh->stride);
							p2 = (const D3DVECTOR *)(mesh->vertices + tri[1] * mesh->stride);
						} else {
							continue;
						}
						if (p0 == p1 || p1 == p2 || p2 == p0) {
							continue;
						}
						if ((&p1->x)[meshOffset] - (&p0->x)[meshOffset] != 0.0f) {
							vDiff(&t, (D3DVECTOR *)p1, (D3DVECTOR *)p0);
							vProd(&t, &t, ReciprocalEstimate((&p1->x)[meshOffset] - (&p0->x)[meshOffset]));
						} else {
							vDiff(&t, (D3DVECTOR *)p2, (D3DVECTOR *)p0);
							vProd(&t, &t, ReciprocalEstimate((&p2->x)[meshOffset] - (&p0->x)[meshOffset]));
						}
						vNormalized(&t, &t);
						vSum(&sum0, &sum0, &t);
						if ((&p1->x)[meshOffset + 1] - (&p0->x)[meshOffset + 1] != 0.0f) {
							vDiff(&t, (D3DVECTOR *)p1, (D3DVECTOR *)p0);
							vProd(&t, &t, ReciprocalEstimate((&p1->x)[meshOffset + 1] - (&p0->x)[meshOffset + 1]));
						} else {
							vDiff(&t, (D3DVECTOR *)p2, (D3DVECTOR *)p0);
							vProd(&t, &t, ReciprocalEstimate((&p2->x)[meshOffset + 1] - (&p0->x)[meshOffset + 1]));
						}
						vNormalized(&t, &t);
						vSum(&sum1, &sum1, &t);
					}
				} else {
					for (UINT i = 0; i < mesh->indexCount; i += 3) {
						PaddedVector t;
						const WORD * tri = mesh->indices + i;
						const D3DVECTOR * p0;
						const D3DVECTOR * p1;
						const D3DVECTOR * p2;
						if (tri[0] == v) {
							p0 = (const D3DVECTOR *)(mesh->vertices + tri[0] * mesh->stride);
							p1 = (const D3DVECTOR *)(mesh->vertices + tri[1] * mesh->stride);
							p2 = (const D3DVECTOR *)(mesh->vertices + tri[2] * mesh->stride);
						} else if (tri[1] == v) {
							p0 = (const D3DVECTOR *)(mesh->vertices + tri[1] * mesh->stride);
							p1 = (const D3DVECTOR *)(mesh->vertices + tri[2] * mesh->stride);
							p2 = (const D3DVECTOR *)(mesh->vertices + tri[0] * mesh->stride);
						} else if (tri[2] == v) {
							p0 = (const D3DVECTOR *)(mesh->vertices + tri[2] * mesh->stride);
							p1 = (const D3DVECTOR *)(mesh->vertices + tri[0] * mesh->stride);
							p2 = (const D3DVECTOR *)(mesh->vertices + tri[1] * mesh->stride);
						} else {
							continue;
						}
						if ((&p1->x)[meshOffset] - (&p0->x)[meshOffset] != 0.0f) {
							vDiff(&t, (D3DVECTOR *)p1, (D3DVECTOR *)p0);
							vProd(&t, &t, ReciprocalEstimate((&p1->x)[meshOffset] - (&p0->x)[meshOffset]));
						} else {
							vDiff(&t, (D3DVECTOR *)p2, (D3DVECTOR *)p0);
							vProd(&t, &t, ReciprocalEstimate((&p2->x)[meshOffset] - (&p0->x)[meshOffset]));
						}
						vNormalized(&t, &t);
						vSum(&sum0, &sum0, &t);
						if ((&p1->x)[meshOffset + 1] - (&p0->x)[meshOffset + 1] != 0.0f) {
							vDiff(&t, (D3DVECTOR *)p1, (D3DVECTOR *)p0);
							vProd(&t, &t, ReciprocalEstimate((&p1->x)[meshOffset + 1] - (&p0->x)[meshOffset + 1]));
						} else {
							vDiff(&t, (D3DVECTOR *)p2, (D3DVECTOR *)p0);
							vProd(&t, &t, ReciprocalEstimate((&p2->x)[meshOffset + 1] - (&p0->x)[meshOffset + 1]));
						}
						vNormalized(&t, &t);
						vSum(&sum1, &sum1, &t);
					}
				}
				DWORD * out = (DWORD *)data + destOffset;
				vNormalized(&sum0, &sum0);
				int x = rint(sum0.x * 127.0f) + 0x80;
				int y = rint(sum0.y * 127.0f) + 0x80;
				int z = rint(sum0.z * 127.0f) + 0x80;
				out[0] = ((x << 8 | y) << 8) | z;
				vNormalized(&sum1, &sum1);
				x = rint(sum1.x * 127.0f) + 0x80;
				y = rint(sum1.y * 127.0f) + 0x80;
				z = rint(sum1.z * 127.0f) + 0x80;
				out[1] = ((x << 8 | y) << 8) | z;
				data += stride;
				v++;
			} while (v < mesh->vertexCount);
		}
		buffer->UnlockVertices();
	}
	return res;
}

// Address: 0x0015F0F0
// Status: matching
// The keys must be four at least and aligned to 16 bytes, and the processor must round to the nearest.
HRESULT __stdcall CurveBase::InitKeys(void * points, UINT stride, UINT count) {
	__asm { stmxcsr dword ptr [g_mxcsr] }
	if (g_mxcsr & 0x6000) { // the rounding
		return E_UNEXPECTED;
	}
	if (points != NULL && (stride & 3) == 0 && ((DWORD)points & 0xF) == 0) {
		if (count >= 4) {
			this->keys = (CurveKeys *)(((DWORD)this->keyBuffer + 31) & ~31);
			memset(this->keys, 0, sizeof(CurveKeys));
			this->keys->weights = NULL;
			this->keys->last = count - 1;
			this->keys->first = (BYTE *)points;
			this->keys->stride = stride;
			this->scale = (float)(UINT)this->keys->last;
			return 0;
		}
		return E_INVALIDARG;
	}
	return E_INVALIDARG;
}

// Address: 0x0015F190
// Status: matching
CLinearCurve::CLinearCurve() {
}

// Address: 0x0015F1B0
// Status: matching
// Symbol: ?AddRef@CLinearCurve@@UAGKXZ

// Address: 0x0015F1C0
// Status: matching
CCubicCurveBase::CCubicCurveBase() {
}

// Address: 0x0015F1E0
// Status: matching

// Address: 0x00265150
UINT g_mxcsr = 0;
