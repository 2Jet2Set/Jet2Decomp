/* JSRF Decompilation: JSRF/Core/ClothGrid.cpp
CClothGrid: makes the grid of nodes, moves them and poses the meshes on them.
*/

#include <string.h>
#include "ClothGrid.hpp"
#include "../Files/SaveData.hpp" // g_scratchPad
#include "../CMusashi.hpp"
#include "../../MUSASHI/MMath.hpp"

// Address: 0x00015420
// Status: matching
CClothGrid::CClothGrid(CModel * model) {
	this->model = model;
	this->sphereCount = 0;
	this->gravity = 0.0f;
	this->windStrength = 0.0f;
	this->winds[0][0] = this->winds[0][1] = this->winds[0][2] = 0.0f;
	this->winds[1][0] = this->winds[1][1] = this->winds[1][2] = 0.0f;
	this->velocityScale = 0.6f;
	this->anchorPull = 0.01f;
	this->wobbleStrength = 0.1f;
}

// Address: 0x00015D50
// Status: matching
// CClothGrid::`scalar_deleting_destructor', generated with the vtable.

// Address: 0x00015D90
// Status: matching
// Makes a node for every mesh. The first mesh is the root; the first children below it are a row, and the
// other meshes are further rows of that length. Then measures the links and sets the normals.
void CClothGrid::MakeGrid() {
	this->nodes = new ClothGridNode[this->model->matrixCount];
	memset(this->nodes, 0, this->model->matrixCount * sizeof(ClothGridNode));
	this->PlaceNodesOnMeshes();
	ModelMesh * * chain = &this->model->meshes->child->child;
	this->columns = 1;
	while (*chain != NULL) {
		this->columns++;
		chain = &(*chain)->child;
	}
	this->rows = (this->model->matrixCount - 1) / this->columns;
	ClothGridNode * node = this->nodes + 1;
	D3DVECTOR * down = (D3DVECTOR *)g_scratchPad; // the direction down the column, for every node
	for (UINT row = 0; row < this->rows; row++) {
		vDiff(&this->nodes->alongDir, &node->anchor, &this->nodes->anchor);
		node->alongLength = vNormalizedEx(&this->nodes->alongDir, &this->nodes->alongDir);
		for (UINT column = 0; column < this->columns; column++) {
			if (column < this->columns - 1) {
				vDiff(&node->alongDir, &node[1].anchor, &node->anchor);
				node[1].alongLength = vNormalizedEx(&node->alongDir, &node->alongDir);
			} else if (column > 0) {
				node->alongDir.x = node[-1].alongDir.x;
				node->alongDir.y = node[-1].alongDir.y;
				node->alongDir.z = node[-1].alongDir.z;
			}
			if (row < this->rows - 1) {
				vDiff(down, &node[this->columns].anchor, &node->anchor);
				node->downLength = vNormalizedEx(down, down);
			} else if (row > 0) {
				down->x = down[-(int)this->columns].x;
				down->y = down[-(int)this->columns].y;
				down->z = down[-(int)this->columns].z;
			}
			if (this->rows > 1) {
				vVecProd(&node->normal, &node->alongDir, down);
				vNormalized(&node->normal, &node->normal);
			}
			node++;
			down++;
		}
	}
}

// Address: 0x00015F90
// Status: matching
// Poses the meshes and draws the model.
void CClothGrid::DrawModel() {
	CVertexShader * context = g_lpMusashi->modelShaders[this->model->shaderIndex][4];
	context->SetShaderConstant(0, g_gridShaderConstants, 2); // a defect: the array holds only one constant
	context->SetShaderConstant(6, NULL, eSHADERCONSTANT_LIGHTDIRECTION);
	context->SetShaderConstant(7, NULL, eSHADERCONSTANT_PROJECTION);
	this->PoseMeshes();
	for (UINT i = 0; i < this->model->matrixCount; i++) {
		PushMatrix();
		LoadMatrix(&this->model->matrices[i]);
		context->SetShaderConstant(i * 4 + 11, NULL, eSHADERCONSTANT_TRANSFORM);
		PopMatrix();
	}
	this->model->DrawAt(this->model);
}

// Address: 0x00015480
// Status: matching
// Puts every node on its mesh, at rest.
void CClothGrid::PlaceNodesOnMeshes() {
	ClothGridNode * node;
	ModelMesh * mesh = this->model->meshes;
	PushIdentityMatrix();
	for (UINT i = 0; i < this->model->matrixCount; i++) {
		PushMatrix();
		TranslateCoord(&mesh->placement.position);
		node = &this->nodes[mesh->matrix];
		TransformVertex(&node->position, NULL);
		// z first: in the order x, y, z, or as struct copies, it compiles differently
		node->previous.z = node->position.z;
		node->previous.x = node->position.x;
		node->previous.y = node->position.y;
		node->anchor.z = node->position.z;
		node->anchor.x = node->position.x;
		node->anchor.y = node->position.y;
		memset(&node->velocity, 0, sizeof(node->velocity));
		PopMatrix();
		mesh++;
	}
	PopMatrix();
	this->wobblePhase = 0;
	this->sphereCount = 0;
	this->flags |= FLAG_PLACED;
}

// Address: 0x00015520
// Status: matching
// One step of the nodes: moves them, then puts the links, the rows and the spheres right again and takes the
// velocities from the moves. Just after the object was placed the nodes only go to their anchors. Empties the list of
// spheres.
void CClothGrid::StepNodes() {
	float winds[2][4];
	MGLROTATE rotation;
	__declspec(align(32)) D3DVECTOR4 delta;   // the frame of the original has it aligned
	D3DVECTOR4 side;
	ClothGridNode * node;
	UINT row;
	UINT i;
	int phase;
	UINT k;
	StoreMatrix(&this->matrix);
	// the anchors, where the object is now
	for (i = 0; i < this->model->matrixCount; i++) {
		PushMatrix();
		TranslateCoord(&this->model->meshes[i].placement.position);
		TransformVertex(&this->nodes[i].anchor, NULL);
		TransformNormal(&this->nodes[i].up, &this->nodes[i].alongDir);
		TransformNormal((D3DVECTOR *)winds[0], (D3DVECTOR *)this->winds[0]);
		TransformNormal((D3DVECTOR *)winds[1], (D3DVECTOR *)this->winds[1]);
		PopMatrix();
		if (this->flags & FLAG_PLACED) {
			this->nodes[i].position.x = this->nodes[i].anchor.x;
			this->nodes[i].position.y = this->nodes[i].anchor.y;
			this->nodes[i].position.z = this->nodes[i].anchor.z;
			this->nodes[i].previous.x = this->nodes[i].anchor.x;
			this->nodes[i].previous.y = this->nodes[i].anchor.y;
			this->nodes[i].previous.z = this->nodes[i].anchor.z;
		}
	}
	if ((this->flags & FLAG_PLACED) == 0) {
		// the first node of each row stays at its anchor; the others move by their velocity, with gravity, a wobble that
		// grows with the speed and the column, a pull to the anchor and the winds on the first and last row
		node = this->nodes;
		node->position.x = node->anchor.x;
		node->position.y = node->anchor.y;
		node->position.z = node->anchor.z;
		node++;
		this->wobblePhase += 0x800;
		phase = this->wobblePhase;
		for (row = 0; row < this->rows; row++) {
			node->position.x = node->anchor.x;
			node->position.y = node->anchor.y;
			node->position.z = node->anchor.z;
			node++;
			for (UINT column = 1; column < this->columns; column++) {
				node->velocity.y -= this->gravity;
				vAddProd(&node->position, &node->velocity, this->velocityScale);
				float speed = vNorm(&node->velocity);
				phase += rint(FRandom() * 16384.0f);
				float wobble = Sin(phase);
				float swing = (float)column * wobble;
				float amount = (float)(swing * this->wobbleStrength) * speed * speed;
				if (this->rows > 1) {
					TransformNormal((D3DVECTOR *)&side, &node->normal);
				} else {
					D3DVECTOR4 up;
					vCopy(&up, &node->up);
					if (up.z != 0.0f) {
						side.x = 1.0f;
						side.y = 1.0f;
						side.z = -((up.x + up.y) / up.z);
					} else if (up.y != 0.0f) {
						side.x = 1.0f;
						side.z = 1.0f;
						side.y = -((up.z + up.x) / up.y);
					} else {
						side.y = 1.0f;
						side.z = 1.0f;
						side.x = -((up.z + up.y) / up.x);
					}
					vNormalized((D3DVECTOR *)&side, (D3DVECTOR *)&side);
					rotation.axis.x = up.x;
					rotation.axis.y = up.y;
					rotation.axis.z = up.z;
					rotation.angle = rint(FRandom() * 32768.0f);
					PushIdentityMatrix();
					Rotate(&rotation);
					TransformNormal((D3DVECTOR *)&side, (D3DVECTOR *)&side);
					PopMatrix();
				}
				vAddProd(&node->position, (D3DVECTOR *)&side, amount);
				vDiff((D3DVECTOR *)&delta, &node->anchor, &node->position);
				vAddProd(&node->position, (D3DVECTOR *)&delta, this->anchorPull);
				if (row == 0) {
					vAddProd(&node->position, (D3DVECTOR *)winds[0], speed * this->windStrength);
				} else if (row == this->rows - 1) {
					vAddProd(&node->position, (D3DVECTOR *)winds[1], speed * this->windStrength);
				}
				node++;
			}
		}
		// each link of a row gets its length back
		node = this->nodes + 1;
		for (row = 0; row < this->rows; row++) {
			for (UINT column = 0; column < this->columns - 1; column++) {
				vDiff((D3DVECTOR *)&delta, &node[1].position, &node->position);
				float length = node[1].alongLength;
				vMultNorm((D3DVECTOR *)&delta, (D3DVECTOR *)&delta, length);
				vSum(&node[1].position, &node->position, (D3DVECTOR *)&delta);
				node++;
			}
			node++;
		}
		// two neighbours of adjacent rows share the way back to their distance
		node = this->nodes + 1;
		for (row = 0; row < this->rows - 1; row++) {
			node++;
			for (UINT column = 1; column < this->columns; column++) {
				vDiff((D3DVECTOR *)&delta, &node[this->columns].position, &node->position);
				float length = vNormalizedEx((D3DVECTOR *)&delta, (D3DVECTOR *)&delta);
				if (length != 0.0f) {
					length = (length - node->downLength) * 0.5f;
					vAddProd(&node->position, (D3DVECTOR *)&delta, length);
					vAddProd(&node[this->columns].position, (D3DVECTOR *)&delta, -length);
				}
				node++;
			}
		}
		// out of the spheres
		for (k = 0; k < this->sphereCount; k++) {
			ModelMesh * mesh = this->model->meshes + 1;
			node = this->nodes + 1;
			for (row = 0; row < this->rows; row++) {
				node++;
				mesh++;
				for (UINT column = 1; column < this->columns; column++) {
					float radius = mesh->sphere.radius + this->spheres[k].radius;
					if (vDist(&node->position, &this->spheres[k].centre) < radius) {
						vDiff((D3DVECTOR *)&delta, &node->position, &this->spheres[k].centre);
						vMultNorm((D3DVECTOR *)&delta, (D3DVECTOR *)&delta, radius);
						vSum(&node->position, &this->spheres[k].centre, (D3DVECTOR *)&delta);
					}
					node++;
					mesh++;
				}
			}
		}
		node = this->nodes;
		for (i = 0; i < this->model->matrixCount; i++) {
			vDiff(&node->velocity, &node->position, &node->previous);
			node->previous.x = node->position.x;
			node->previous.y = node->position.y;
			node->previous.z = node->position.z;
			node++;
		}
	} else {
		this->flags &= ~FLAG_PLACED;
	}
	this->sphereCount = 0;
}

// Address: 0x00015BA0
// Status: matching
// Stores the matrix of every mesh: the first mesh gets the object's, the others move to their node and turn
// from its up direction to the next node of the row.
void CClothGrid::PoseMeshes() {
	ModelMesh * mesh = this->model->meshes;
	ClothGridNode * node = this->nodes;
	PushMatrix();
	MultiMatrix(&this->matrix);
	StoreMatrix(&this->model->matrices[mesh->matrix]);
	PopMatrix();
	mesh++;
	node++;
	for (UINT row = 0; row < this->rows; row++) {
		for (UINT column = 0; column < this->columns; column++) {
			PushMatrix();
			TranslateCoord(&node->position);
			if (column != this->columns - 1) {
				D3DVECTOR4 direction;
				vDiff((D3DVECTOR *)&direction, &node[1].position, &node->position);
				vNormalized((D3DVECTOR *)&direction, (D3DVECTOR *)&direction);
				D3DVECTOR4 up;
				up.x = node->up.x;
				up.y = node->up.y;
				up.z = node->up.z;
				float cosine = vDot((D3DVECTOR *)&up, (D3DVECTOR *)&direction);
				if (FAbs(cosine) < 0.999f) {
					MGLROTATE rotation;
					vVecProd(&rotation.axis, (D3DVECTOR *)&up, (D3DVECTOR *)&direction);
					vNormalized(&rotation.axis, &rotation.axis);
					rotation.angle = ACos(cosine);
					Rotate(&rotation);
				}
			}
			TranslateNegativeCoord(&node->anchor);
			MultiMatrix(&this->matrix);
			StoreMatrix(&this->model->matrices[mesh->matrix]);
			PopMatrix();
			node++;
			mesh++;
		}
	}
}

// Address: 0x00015D10
// Status: matching
// Adds a sphere that the nodes keep out of; a ninth is ignored.
void CClothGrid::AddSphere(Sphere * sphere) {
	if (this->sphereCount < 8) {
		this->spheres[this->sphereCount] = *sphere;
		this->sphereCount++;
	}
}

inline CClothGrid::~CClothGrid() {
	if (this->nodes != NULL) {
		delete[] this->nodes;
	}
}

// Address: 0x001EB9A8
float g_gridShaderConstants[4] = { 1024.0f, 1.0f, 0.0f, 0.5f };
