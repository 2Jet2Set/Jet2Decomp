/* JSRF Decompilation: JSRF/CMusashi.hpp
CMusashi (g_lpMusashi), the game's holder of what MUSASHI makes for it: the pads, the shaders of the models,
the two axes of the light on them, and a vertex buffer.
*/

#ifndef CMUSASHI_HPP
#define CMUSASHI_HPP

#include <xtl.h>
#include "Input/PadState.hpp"
#include "../MUSASHI/MMatrix.hpp"

struct CVertexShader;
struct CPixelShader;
struct CVertexBuffer;

// The shaders of a model, one row of the tables in CMusashi. The first eight are the modes of a material (its low
// three bits): what the coordinates of the second texture are made of. With the fourth bit the first texture takes the
// place of the second, and a texture that moves goes along v.
enum eMODELSHADER {
	eMODELSHADER_PLAIN,      // no second texture; the blend picks the blend factors
	eMODELSHADER_NORMAL,     // the normal, as the camera sees it
	eMODELSHADER_POSITIONXY, // x and y of the position, as the camera sees it
	eMODELSHADER_POSITIONXZ, // x and z of the position
	eMODELSHADER_TOON,       // the angle between the normal and the light
	eMODELSHADER_HIGHLIGHT,  // the angle between the normal and the half vector
	eMODELSHADER_LIGHTAXES,  // the normal along the two axes of the light
	eMODELSHADER_MOVING,     // no second texture; the first one moves
	eMODELSHADER_LIT         // lit, no mode of a material
};

// The rows of g_materialBlendFactors that add; what they draw has no fog
enum eMATERIALBLEND {
	eMATERIALBLEND_ADDCOLOUR = 2,
	eMATERIALBLEND_ADDALPHA  = 5
};

struct CMusashi {
	UINT           window;
	UINT *         instance;              // for CreateInputManager
	UINT           deviceCount;           // from PollDevices
	UINT           controllerCount;       // from PollDevices
	PadState   controllers[4];        // 0x14
	DWORD          connectedMask;         // 0x2D4, a bit for each port with a pad
	// The vertex shaders by the model's shaderIndex, then by pass
	CVertexShader * modelShaders[4][9];          // CModel
	CVertexShader * modelOutlineShaders[4];            // for CModel's DrawOutlineScaled
	CVertexShader * gizaShaders[2][9];      // CGizaModel, two rows
	CVertexShader * layeredShaders[4][9];             // CLayeredModel
	CVertexShader * layeredOutlineShaders[4];               // for DrawOutlineScaled of a CLayeredModel
	CVertexShader * paintShaders[4][9];          // CPaintModel
	CVertexShader * paintOutlineShaders[4];            // for DrawOutlineScaled of a CPaintModel
	CVertexShader * shadowShaders[4];        // RacePathManager
	// Layout: stand-in (16 bytes of the object held as a byte array named by offset; what they are is not known)
	BYTE           pad_0x510[0x520 - 0x510];
	CVertexShader * plainShaders[9];
	CVertexShader * batchShader;
	CVertexShader * shockRingShader;
	CPixelShader * pixelShaders[11];                // 0-3 of CLayeredModel, 4-7 of CPaintModel, 9 the boost, 10 the stage glow
	D3DVECTOR4     lightAxisX;                      // the axes of the light, as the models take them
	D3DVECTOR4     lightAxisDown;
	CVertexBuffer * buffer;                         // 0x598

	CMusashi();
	virtual ~CMusashi();

	int CreateControllerManager();
	void ReadControllers();
	int Init(UINT * instance, UINT window);
	// In Effect/ModelShaders.cpp
	void CreateShaders();
};
extern CMusashi * g_lpMusashi;

#endif
