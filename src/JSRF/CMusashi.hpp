/* JSRF Decompilation: JSRF/CMusashi.hpp
The game's holder of MUSASHI's objects (g_lpMusashi, 0x59C bytes): the pads, the shaders the model drawing code
creates (CreateShaders, ProgressShaders), the two vectors of the light the model code projects, and a vertex buffer. */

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
	UINT           objectCount;           // the number of its objects
	PadState   controllers[4];        // 0x14, 0xB0 bytes each
	DWORD          connectedMask;         // 0x2D4, XGetDevices(gamepad)
	// The vertex shaders; rows are indexed by Progress::+0x18, columns by pass
	CVertexShader * progressShaders[4][9];       // Progress
	CVertexShader * progressOutlineShaders[4];         // for Progress::DrawOutlineScaled
	CVertexShader * gizaShaders[2][9];      // CGizaProgress, two rows
	CVertexShader * layeredShaders[4][9];             // CLayeredProgress
	CVertexShader * layeredOutlineShaders[4];               // for Progress::DrawOutlineScaled of CLayeredProgress's mode 5 passes
	CVertexShader * paintShaders[4][9];          // CPaintProgress
	CVertexShader * paintOutlineShaders[4];            // for Progress::DrawOutlineScaled of the other passes
	CVertexShader * shadowShaders[4];        // RacePathManager
	// Layout: stand-in (16 bytes of the object held as a byte array named by offset; what they are is not known)
	BYTE           pad_0x510[0x520 - 0x510];
	CVertexShader * plainShaders[9];
	CVertexShader * batchShader;
	CVertexShader * sprayRingShader;
	CPixelShader * pixelShaders[11];                // 0-3 of CLayeredProgress, 4-7 of CPaintProgress, 9 the boost, 10 the stage glow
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
