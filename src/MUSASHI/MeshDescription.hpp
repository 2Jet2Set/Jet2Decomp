/* JSRF Decompilation: MUSASHI/MeshDescription.hpp
A mesh as the drawing objects take it, and as the nodes of the game's models (CModel) have it. */

#ifndef MESHDESCRIPTION_HPP
#define MESHDESCRIPTION_HPP

#include <xtl.h>

enum eMESHKIND {
	eMESHKIND_TRIANGLES = 0,
	eMESHKIND_STRIP     = 1,
	eMESHKIND_QUADS     = 2   // only in the files of the game; no function of MUSASHI knows it
};

struct MeshDescription {
	BYTE * vertices;                                 // 0x00
	UINT vertexCount;                                // 0x04
	DWORD flags;                                     // 0x08 the format of the vertices, D3DFVF_*
	UINT stride;                                     // 0x0C
	WORD * indices;                                  // 0x10
	UINT indexCount;                                 // 0x14
	DWORD primitiveKind;                             // 0x18 eMESHKIND_*
	DWORD unused_0x1C;
};

// The colours and the power of a material, as CMGameGL::StoreMaterial and SetMaterialPart take them
struct PackedMaterial {
	DWORD diffuse;
	DWORD specular;
	DWORD ambient;
	DWORD emissive;
	float power;
};

#endif
