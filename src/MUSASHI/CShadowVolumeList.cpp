/* JSRF Decompilation: MUSASHI/CShadowVolumeList.cpp
The shadow volumes, by their base CShadowVolumeList and its two classes, CShadowList and CShaderShadowList. What draws them
is in the files of the two.
*/
#include "DrawObjects.hpp"

// Address: 0x00157DE0
// Status: matching
HRESULT __stdcall CShadowList::QueryInterface(REFIID riid, void * * ppvObject) {
	if (IsEqualIID(riid, IID_CShadowList)) {
		*ppvObject = this;
		this->AddRef();
		return S_OK;
	}
	*ppvObject = 0;
	return E_NOINTERFACE;
}

// Address: 0x00157E20
// Status: matching
// Copies the position and the colour of a vertex; without a colour it is black. MakeEntry has the same code once more.
static void CopyVertex(const DWORD * source, DWORD * dest, DWORD flags) {
	switch (flags & D3DFVF_POSITION_MASK) {
	case D3DFVF_XYZB1:
		dest[0] = source[0];
		dest[1] = source[1];
		dest[2] = source[2];
		source += 4;
		break;
	case D3DFVF_XYZB2:
		dest[0] = source[0];
		dest[1] = source[1];
		dest[2] = source[2];
		source += 5;
		break;
	default:
		dest[0] = source[0];
		dest[1] = source[1];
		const DWORD z = source[2];
		source += 3;
		dest[2] = z;
		break;
	}
	if (flags & D3DFVF_NORMAL) {
		source += 3;
	}
	if (flags & D3DFVF_DIFFUSE) {
		dest[4] = *source;
	} else {
		dest[4] = 0xFF000000;
	}
}

// Address: 0x00157E80
// Status: matching
// The other triangle with the edge a-b, in either direction, or count when there is none. The two directions are two tests:
// one condition would come out in another order.
static UINT FindAdjacentTriangle(const EdgeTriangle * triangles, UINT count, WORD a, WORD b, UINT self) {
	UINT i;
	for (i = 0; i < count; triangles++, i++) {
		if (i == self) {
			continue;
		}
		if ((triangles->index[0] == b && triangles->index[1] == a) ||
			(triangles->index[1] == b && triangles->index[2] == a) ||
			(triangles->index[2] == b && triangles->wrapIndex == a)) {
			break;
		}
		if ((triangles->index[0] == a && triangles->index[1] == b) ||
			(triangles->index[1] == a && triangles->index[2] == b) ||
			(triangles->index[2] == a && triangles->wrapIndex == b)) {
			break;
		}
	}
	return i;
}

// Address: 0x00157F00
// Status: matching
HRESULT __stdcall CShadowVolumeList::QueryInterface(REFIID riid, void * * ppvObject) {
	return E_UNEXPECTED;
}

ULONG __stdcall CShadowVolumeList::AddRef() {
	return ++refCnt;
}

ULONG __stdcall CShadowVolumeList::Release() {
	return 0;
}

// Address: 0x00157F10
// Symbol: ?MakeEntry@CShadowVolumeList@@UAGPAUMeshEntry@@PBUMeshDescription@@@Z
// Status: matching
inline MeshEntry * __stdcall CShadowVolumeList::MakeEntry(const MeshDescription * mesh) {
	return 0;
}

// Address: 0x00157F20
// Symbol: ?FreeEntry@CShadowVolumeList@@UAGXPAUMeshEntry@@@Z
// Status: matching
inline void __stdcall CShadowVolumeList::FreeEntry(MeshEntry * entry) {
}

// Address: 0x00157F30
// Symbol: ?DrawShadowVolume@CShadowVolumeList@@UAGXPAUMeshEntry@@M@Z
// Status: matching
inline void __stdcall CShadowVolumeList::DrawShadowVolume(MeshEntry * entry, float length) {
}

void __stdcall CShadowVolumeList::SetCaps(DWORD caps) {
}

void __stdcall CShadowVolumeList::RedrawShadowVolume(MeshEntry * entry) {
}

// Address: 0x00157F40
// Status: matching
// Symbol: ??1CShadowVolumeList@@QAE@XZ
inline CShadowVolumeList::~CShadowVolumeList() {
}

inline CShadowList::CShadowList() { entries = NULL; count = 0; caps = 0; }
inline CShadowList::~CShadowList() {}

inline CShaderShadowList::CShaderShadowList() { entries = NULL; count = 0; }
inline CShaderShadowList::~CShaderShadowList() {}

// Address: 0x00157F50
// Status: matching
HRESULT __stdcall CShadowVolumeList::AllocEntries(UINT count, DWORD unused) {
	if (count != 0) {
		UINT size = count * sizeof(MeshEntry);
		MeshEntry * buffer = (MeshEntry *)AllocZeroedMemory(size);
		if (buffer != NULL) {
			this->entries = buffer;
			this->count = count;
			AddToRegistry(&this->refCnt, this);
			return 0;
		}
		return E_OUTOFMEMORY;
	}
	return E_INVALIDARG;
}

// Address: 0x00157FC0
// Status: matching
void __stdcall CShadowVolumeList::FreeEntries() {
	if (this->entries != NULL) {
		for (UINT i = 0; i < this->count; i++) {
			this->FreeEntry(&this->entries[i]);
		}
		FreeMemory(this->entries);
		this->entries = NULL;
		this->count = 0;
	}
	RemoveFromRegistry(&this->refCnt, this);
}

// Address: 0x00158030
// Status: matching
// Makes the shadow volume of a mesh: its vertices twice in a buffer (the second of each two is the one that the light
// moves), and in one block the triangles, with their neighbours and normals, and the vertices again. An original defect:
// the vertices in the block are 16 bytes apart, and the colour of each lies in the next one, which overwrites it.
MeshEntry * __stdcall CShadowList::MakeEntry(const MeshDescription * mesh) {
	if (mesh == NULL || mesh->primitiveKind != eMESHKIND_TRIANGLES) {
		return NULL;
	}
	MeshEntry * entry = NULL;
	for (UINT i = 0; i < this->count; i++) {
		if (this->entries[i].buffer == NULL) {
			entry = &this->entries[i];
			break;
		}
	}
	if (entry != NULL) {
		switch (mesh->flags & D3DFVF_POSITION_MASK) {
		case D3DFVF_XYZ:
		case D3DFVF_XYZB1:
		case D3DFVF_XYZB2:
			break;
		default:
			return NULL;
		}
		UINT vertexSize = mesh->vertexCount * 2;
		UINT indexSize = mesh->indexCount * 12;
		UINT triangleCount = mesh->indexCount / 3;
		CVertexBuffer * buffer = NULL;
		if (g_drawGraphics->CreateBuffers(D3DFVF_XYZ | D3DFVF_DIFFUSE, vertexSize, indexSize, 0, &buffer) >= 0) {
			BYTE * data = NULL;
			HRESULT hr = buffer->LockVertices(&data, 0);
			if (hr >= 0) {
				DWORD * dest = (DWORD *)data;
				const BYTE * source = mesh->vertices;
				for (UINT i = 0; i < mesh->vertexCount; i++) {
					CopyVertex((const DWORD *)source, dest, mesh->flags);
					dest += 8;
					source += mesh->stride;
				}
				buffer->UnlockVertices();
				hr = buffer->GetIndexData((WORD * *)&data, 0);
				if (hr >= 0) {
					memset(data, 0, indexSize * 2);
					buffer->UnlockIndices();
					ShadowTriangle * block = (ShadowTriangle *)AllocZeroedMemory((vertexSize + triangleCount * 2) * 16);
					hr = E_OUTOFMEMORY;
					if (block != NULL) {
						DWORD * vertices = (DWORD *)(block + triangleCount);
						const BYTE * source = mesh->vertices;
						DWORD * dest = vertices;
						for (UINT i = 0; i < mesh->vertexCount; i++, dest += 4) {
							DWORD flags = mesh->flags;
							const DWORD * vertex = (const DWORD *)source;
							switch (flags & D3DFVF_POSITION_MASK) {
							case D3DFVF_XYZB1:
								dest[0] = vertex[0];
								dest[1] = vertex[1];
								dest[2] = vertex[2];
								vertex += 4;
								break;
							case D3DFVF_XYZB2:
								dest[0] = vertex[0];
								dest[1] = vertex[1];
								dest[2] = vertex[2];
								vertex += 5;
								break;
							default:
								dest[0] = vertex[0];
								dest[1] = vertex[1];
								dest[2] = vertex[2];
								vertex += 3;
								break;
							}
							if (flags & D3DFVF_NORMAL) {
								vertex += 3;
							}
							if (flags & D3DFVF_DIFFUSE) {
								dest[4] = *vertex;
							} else {
								dest[4] = 0xFF000000;
							}
							source += mesh->stride;
						}
						EdgeTriangle * triangles = (EdgeTriangle *)GlobalAlloc(GPTR, triangleCount * sizeof(EdgeTriangle));
						if (triangles != NULL) {
							const WORD * index = mesh->indices;
							for (UINT i = 0; i < triangleCount; i++) {
								triangles[i].index[0] = index[0];
								triangles[i].index[1] = index[1];
								triangles[i].index[2] = index[2];
								triangles[i].wrapIndex = index[0];
								TriangleNormal(&triangles[i].normal, (D3DVECTOR *)(vertices + index[0] * 4),
										(D3DVECTOR *)(vertices + index[1] * 4), (D3DVECTOR *)(vertices + index[2] * 4));
								index += 3;
							}
							for (UINT i = 0; i < triangleCount; i++) {
								block[i].index[0] = triangles[i].index[0] << 1;
								block[i].index[1] = triangles[i].index[1] << 1;
								block[i].index[2] = triangles[i].index[2] << 1;
								block[i].index[3] = triangles[i].index[0] << 1;
								block[i].neighbour[0] = FindAdjacentTriangle(triangles, triangleCount,
										triangles[i].index[0], triangles[i].index[1], i);
								block[i].neighbour[1] = FindAdjacentTriangle(triangles, triangleCount,
										triangles[i].index[1], triangles[i].index[2], i);
								block[i].neighbour[2] = FindAdjacentTriangle(triangles, triangleCount,
										triangles[i].index[2], triangles[i].wrapIndex, i);
								block[i].padding = 0;
								block[i].normal.x = triangles[i].normal.x;
								block[i].normal.y = triangles[i].normal.y;
								block[i].normal.z = triangles[i].normal.z;
							}
							GlobalFree(triangles);
							entry->buffer = buffer;
							entry->block = block;
							entry->triangleCount = triangleCount;
							entry->vertices = vertices;
							return entry;
						}
					}
				}
			}
			if (hr < 0) {
				while (buffer->Release() != 0) {}
			}
		}
	}
	return NULL;
}

// Address: 0x001583F0
// Status: matching
void __stdcall CShadowList::FreeEntry(MeshEntry * entry) {
	if (entry->buffer != NULL) {
		while (entry->buffer->Release() != 0) {}
		entry->buffer = NULL;
	}
	if (entry->block != NULL) {
		FreeMemory(entry->block);
		entry->block = NULL;
	}
}

// Address: 0x00158490
// Status: matching
HRESULT __stdcall CDrawFactory::CreateShadowVolumeList(UINT count, UINT type, CShadowVolumeList * * out) {
	if (type == eSHADOWLIST_PLAIN) {
		CShadowList * list = new CShadowList;
		if (list != NULL) {
			HRESULT res = list->QueryInterface(IID_CShadowList, (void * *)&list);
			if (res >= 0) {
				res = list->AllocEntries(count, 0);
				if (res >= 0) {
					*out = list;
					return 0;
				}
			}
			delete list;
			*out = NULL;
			return res;
		}
		*out = NULL;
		return E_OUTOFMEMORY;
	} else if (type == eSHADOWLIST_SHADER) {
		CShaderShadowList * list = new CShaderShadowList;
		if (list != NULL) {
			HRESULT res = list->QueryInterface(IID_CShaderShadowList, (void * *)&list);
			if (res >= 0) {
				res = AllocateEntries(list, count, 1);
				if (res >= 0) {
					*out = list;
					return 0;
				}
			}
			delete list;
			*out = NULL;
			return res;
		}
		*out = NULL;
		return E_OUTOFMEMORY;
	} else {
		return E_INVALIDARG;
	}
}

// Address: 0x00158430
// Status: matching
ULONG __stdcall CShadowList::Release() {
	ULONG count = this->refCnt - 1;
	this->refCnt = count;
	if (count == 0) {
		this->FreeEntries();
		delete this;
		count = 0;
	}
	return count;
}

// Address: 0x00158460
// Status: matching
ULONG __stdcall CShaderShadowList::Release() {
	ULONG count = this->refCnt - 1;
	this->refCnt = count;
	if (count == 0) {
		this->ReleaseEntries();
		delete this;
		count = 0;
	}
	return count;
}
