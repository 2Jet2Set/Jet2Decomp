/* JSRF Decompilation: JSRF/Core/ClothGrid.hpp
The nodes of CClothGrid. A row is a chain that hangs from the model's first mesh. A step moves the nodes on
from their last two positions, pulls them to the anchors the meshes give, keeps the lengths of the links and
pushes the nodes out of the spheres.
*/

#ifndef CLOTHGRID_HPP
#define CLOTHGRID_HPP

#include "../Effect/CLensFlare.hpp" // CModel
#include "../../MUSASHI/MMatrix.hpp"
#include <xtl.h>
#include "../Stage/PlaneRegionManager.hpp"

// One node of the grid
struct ClothGridNode {
	D3DVECTOR position;      // 0x00
	D3DVECTOR previous;      // 0x0C, position of the last step
	D3DVECTOR velocity;      // 0x18, position minus previous
	D3DVECTOR anchor;         // 0x24, where the mesh of the node is
	D3DVECTOR up;            // 0x30, the direction the node's mesh points along
	D3DVECTOR alongDir;      // 0x3C, towards the next node of the row
	float     alongLength;   // 0x48, length of the link to the next node of the row
	float     downLength;    // 0x4C, length of the link to the node of the next row
	D3DVECTOR normal;        // 0x50
};


#include "CClothGrid.hpp"

void  __fastcall vDiff(D3DVECTOR * out, D3DVECTOR * u, D3DVECTOR * v);
void  __fastcall vSum(D3DVECTOR * out, D3DVECTOR * u, D3DVECTOR * v);
void  __fastcall vAddProd(D3DVECTOR * u, D3DVECTOR * v, float a);
void  __fastcall vMultNorm(D3DVECTOR * out, D3DVECTOR * v, float a);
void  __fastcall vNormalized(D3DVECTOR * out, D3DVECTOR * v);
float __fastcall vNormalizedEx(D3DVECTOR * out, D3DVECTOR * v);
float __fastcall vNorm(D3DVECTOR * v);
float       __fastcall vDist(D3DVECTOR * u, D3DVECTOR * v);
float __fastcall Sin(int x);
float FRandom();
int   rint(float x);

float __fastcall vDot(D3DVECTOR * u, D3DVECTOR * v);
void  __fastcall vVecProd(D3DVECTOR * out, D3DVECTOR * u, D3DVECTOR * v);

// Vertex shader constant 0; DrawModel sets constant 1 too, from what lies behind it
extern float g_gridShaderConstants[4];

#endif
