/* JSRF Decompilation: JSRF/CMusashi.hpp
The game's holder of MUSASHI's objects (g_lpMusashi, 0x59C bytes): the pads, the shaders the model drawing code
creates (CreateShaders, ModelShaders), the two vectors of the light the model code projects, and a vertex buffer. */

#ifndef CMUSASHI_HPP
#define CMUSASHI_HPP

#include <xtl.h>
#include "Input/PadState.hpp"
#include "../MUSASHI/MMatrix.hpp"

struct CVertexShader;
struct CPixelShader;
struct CVertexBuffer;

struct CMusashi {
	UINT           window;                // Init's second argument, the window
	UINT *         instance;              // Init's first argument, passed to CreateInputManager
	UINT           deviceCount;           // the number of devices, from the manager's slot 5
	UINT           controllerCount;       // the number of its objects
	PadState   controllers[4];        // 0x14, 0xB0 bytes each
	DWORD          connectedMask;         // 0x2D4, XGetDevices(gamepad)
	// The vertex shaders; rows are indexed by CModel::+0x18, columns by pass
	CVertexShader * modelShaders[4][9];          // CModel
	CVertexShader * modelOutlineShaders[4];            // for CModel::DrawOutlineScaled
	CVertexShader * gizaShaders[2][9];      // CGizaModel, two rows
	CVertexShader * layeredShaders[4][9];             // CLayeredModel
	CVertexShader * layeredOutlineShaders[4];               // for CModel::DrawOutlineScaled of CLayeredModel's mode 5 passes
	CVertexShader * paintShaders[4][9];          // CPaintModel
	CVertexShader * paintOutlineShaders[4];            // for CModel::DrawOutlineScaled of the other passes
	CVertexShader * shadowShaders[4];        // RacePathManager
	// Layout: stand-in (16 bytes of the object held as a byte array named by offset; what they are is not known)
	BYTE           pad_0x510[0x520 - 0x510];
	CVertexShader * plainShaders[9];
	CVertexShader * batchShader;
	CVertexShader * shockRingShader;
	CPixelShader * pixelShaders[11];                // 0-3 of CLayeredModel, 4-7 of CPaintModel, 9 the boost, 10 the stage glow
	D3DVECTOR4     lightAxisX;                      // the axes of draw table 5, pass 6
	D3DVECTOR4     lightAxisDown;
	CVertexBuffer * buffer;                         // 0x598

	CMusashi();
	virtual ~CMusashi();

	int CreateControllerManager();
	void ReadControllers();
	int Init(UINT * instance, UINT window);
	// Creates the shaders of the model drawing code (JSRF/RacePathManager)
	void CreateShaders();
};
extern CMusashi * g_lpMusashi;

#endif
