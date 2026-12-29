/* JSRF Decompilation: JSRF/Globals.cpp
The globals that the whole game uses: MUSASHI's objects, the state of the drawing and the scratch pad. They have an
object of their own, without code, or are one end of a neighbour's: they lie in .bss between Pickups' and CLensFlare's,
and in .text nothing lies between those two. Written with explicit zeros, which keep definition order (docs/layout.md,
"`.bss` and commons"). The scratch pad is aligned to 32, and the linker starts the whole of .bss on the largest
alignment of any object's .bss in it: that puts the first of .bss, g_lpActMan, at 0x22FCE0.
*/
#include "Files/SaveData.hpp"
#include "CMusashi.hpp"
#include "../MUSASHI/CDrawFactory.hpp"
#include "../MUSASHI/CMGameGL.hpp"

struct IInputManager;
struct CMGameGLFont;
struct CMGameGL;
struct CGammaRamp;
struct CDrawFactory;
struct CQuadBatch;
struct CMusashi;
struct CQuadBuffer;

// Address: 0x00231D40
__declspec(align(32)) BYTE g_scratchPad[0x20000] = { 0 };

// Address: 0x00251D40
UINT g_objectCount = 0;

// Address: 0x00251D44
DWORD g_textureOps[4] = { 0 };

// Address: 0x00251D54
int g_texIndexPerStage[4] = { 0 };

// Address: 0x00251D64
IInputManager * g_inputManager = 0;

// Address: 0x00251D68
CMGameGLFont * g_lpTimesNewRoman = 0;

// Address: 0x00251D6C
CMGameGL * g_pMGameGLInterface = 0;

// Address: 0x00251D70
CGammaRamp * g_gammaRamp = 0;

// Address: 0x00251D74
CDrawFactory * g_drawFactory = 0;

// Address: 0x00251D78
CQuadBatch * g_quadBatch = 0;

// Address: 0x00251D7C
CMusashi * g_lpMusashi = 0;

// Address: 0x00251D80
DWORD g_specularEnable = 0;

// Address: 0x00251D84
BOOL g_fogEnable = 0;

// Address: 0x00251D88
int g_texIndex = 0;

// Address: 0x00251D8C
// Nothing reads these 0x20 bytes; they may be several variables.
BYTE g_unusedBuffer[0x20] = { 0 };

// Address: 0x00251DAC
CQuadBuffer * g_effectQuads = 0;
