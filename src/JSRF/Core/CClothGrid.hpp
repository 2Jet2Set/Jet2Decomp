/* JSRF Decompilation: JSRF/Core/CClothGrid.hpp
CClothGrid (vtable 0x001C454C), a model drawn as a grid of nodes that swing like hair or cloth. The player,
CAkumu, CClothStageObject and the actors of events have some.
*/

#ifndef CCLOTHGRID_HPP
#define CCLOTHGRID_HPP

#include <xtl.h>
#include "FRNG.hpp"   // FRNG
#include "../../MUSASHI/MMatrix.hpp"

struct CModel;
struct ClothGridNode;

struct CClothGrid {
	enum {
		FLAG_PLACED = 1 <<  0 // the next step puts the nodes on their anchors
	};

	float           gravity;      // 0x04, taken from the vertical velocity every step
	float           velocityScale; // 0x08, the share of the velocity that a node keeps
	float           anchorPull;   // 0x0C
	float           wobbleStrength; // 0x10
	float           windStrength; // 0x14, 0 for no winds
	float           winds[2][4];    // 0x18, for the first and the last row
	CModel *      model;          // 0x38
	int             wobblePhase;  // 0x3C
	FRNG            random;       // 0x40
	float           matrix[16];   // 0x44, the matrix when the step started
	ClothGridNode *  nodes;              // 0x84, the root node and rows of columns nodes
	UINT            sphereCount;  // 0x88
	D3DVECTOR4      spheres[8];   // 0x8C, spheres (x, y, z, radius) the nodes keep out of
	UINT            columns;      // 0x10C
	UINT            rows;         // 0x110
	UINT            flags;        // 0x114

	CClothGrid(CModel * model);
	virtual ~CClothGrid();
	void PlaceNodesOnMeshes();
	void StepNodes();
	void PoseMeshes();
	void AddSphere(void * sphere);
	void MakeGrid();
	void DrawModel();
};

#endif
