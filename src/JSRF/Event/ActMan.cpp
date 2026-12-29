/* JSRF Decompilation: JSRF/Event/ActMan.cpp
CActMan, the manager that runs the main loop and owns the action tree, and
CActRoot, the root of that tree. Split from JSRF/Event/Action.cpp: the object
boundary at 0x00012210 is evidenced by register allocation in CActBase
callers of CActMan functions (docs/smilebit.md).

Definitions are not in address order. The compiler emits a function once its same-unit callees
are compiled, so this order gives the original's addresses (docs/layout.md):
Init, drawAllPasses and the functions after CActRoot::CActRoot wait for callees defined after them.
The exact source order is not unique, only its result is checked.
*/

#include <stddef.h>
#include "Action.hpp"
#include "ActSequence.hpp"
#include "../Sound/CTrtSoundXbox.hpp"
#include "../Sound/CTrtADXStreamManagerXbox.hpp"
#include "CFadeManager.hpp"
#include "../Core/CTextureSlots.hpp"
#include "../Files/Files.hpp"
#include "../Input/PadHost.hpp"
#include "../Sound/TrtSoundXbox.hpp"
#include "../../MUSASHI/Curves.hpp"
#include "../../MUSASHI/MMath.hpp"
#include "../../MUSASHI/MMatrix.hpp"
#include "../Stage/CSysTagManager.hpp"
#include "../Mission/RacePathManager.hpp"
#include "../Hud/Timer.hpp"
#include "../Player/PlayerHelpers.hpp"
#include "../Mission/CGizaModel.hpp"

// Locals of RunFrame: the graphics settings are read through GS(), a float
// setting truncated to the 0-255 colour channel, or GSF() as a float.
#define GS(x)  ((UINT)g_graphicsSettings.getGraphicsSetting(eGRAPHICSSETTINGTYPE_##x))
#define GSF(x) (g_graphicsSettings.getGraphicsSetting(eGRAPHICSSETTINGTYPE_##x))

void __cdecl DisarmButtons();
ULONGLONG __cdecl rdtsc();
UINT __cdecl getVblankCount();
extern UINT  g_objectCount;
extern DWORD g_textureOps[4];

// There's a big array of possible arguments for draw methods with these
struct SDrawFuncArgs {
	eACTFLAG flagFilterAny;
	int      arg1;
	int      arg2;
};
extern SDrawFuncArgs drawFuncArgs[14]; // the draw passes CActMan::drawAllPasses runs per camera

// The gamma ramp object
#include "../../MUSASHI/CGammaRamp.hpp"

// The debug font (CMGameGLFont, MUSASHI/MGameGL.hpp)
#include "../../MUSASHI/CMGameGLFont.hpp"

// Empty in this build (the empty body at 0x00011C90)
void DrawDebugExtras();

// Address: 0x00012210
// Status: matching
CActMan::CActMan(unsigned * instance, unsigned window) {
	// params to CMusashi::Init()
	this->m_musashiWindow = window;
	this->m_musashiInstance = instance;

	// initialize musashi and inputs
	g_lpMusashi = new CMusashi();
	this->m_InitState = g_lpMusashi->Init(m_musashiInstance, m_musashiWindow);
	InitInputs();

	// setup members
	this->m_lpCamRoot = 0x0;
	this->m_lplpCamPtr = &this->m_lpCamRoot;
	this->m_lpDrawRoot = 0x0;
	this->m_lplpDrawPtr = &this->m_lpDrawRoot;
	this->m_bUseFallbackBgColor = 0;
	this->m_BgColorFallback = 0;
	this->m_bCoveredPause = 0;
	this->m_bEvent = 0;
	this->m_bFreezeCam = 0;
	this->m_bUncoveredPause = 0;
	this->m_bCoveredPauseNextFrame = 0;
	this->m_bNoCoveredPauseNextFrame = 0;
	this->m_bEventNextFrame = 0;
	this->m_bNoEventNextFrame = 0;
	this->m_bFreezeCamNextFrame = 0;
	this->m_bNoFreezeCamNextFrame = 0;
	this->m_bUncoveredPauseNextFrame = 0;
	this->m_bNoUncoveredPauseNextFrame = 0;
	for (int i = 0; i < ACTID_CNT; i++) m_lpActTbl[i] = NULL; // clear acts
	for (int i = 0; i < GLOBAL_CNT; i++) m_Globals[i] = 0; // clear globals
	this->m_bLogosStarted = 0;
	this->m_bFatal = 0;
	this->m_bDrawProfilingInfo = 0;
	this->m_bDrawShadows = 1;
	this->m_dwFrameCount = 0;
	this->m_dwAnimFrame = 0;
	this->m_DrawMode = eDRAWMODE_YES;
	this->unused_0x87C8 = 0;
	this->unused_0x87CC = 0;
	setVBlankCallback(NULL); // no custom vblank handler
	this->m_dwVblankCount = 0;
	this->m_dwActCount = 0;
	this->unused_0x87D8 = 0;

	// seed the RNGs
	SeedRandom(0x416c);
	g_fRng.seed(0x416c);

	this->unused_0x14 = 0;
	this->m_renderTargetKey0 = g_textureSlots.CreateRenderTargetKey(0x200);
	this->m_renderTargetKey1 = g_textureSlots.CreateRenderTargetKey(0x80);
}

// Address: 0x00012390
// Status: matching
CActMan::~CActMan() {
	g_textureSlots.ReleaseTexture(m_renderTargetKey0);
	g_textureSlots.ReleaseTexture(m_renderTargetKey1);

	if (m_lpActExecRoot) delete m_lpActExecRoot;
	if (g_lpMusashi) delete g_lpMusashi;
}

// Address: 0x000123E0
// Status: matching
void CActMan::ActionExec() {
	LARGE_INTEGER startTime;
	LARGE_INTEGER endTime;
	QueryPerformanceCounter(&startTime);

	g_collisionManager.reset();
	g_lpTagManager.ClearQueries();
	g_talkRegistry.ClearTriggers();
	g_pointRegistry.ClearQueries();
	this->m_bDrawDemoShadows = FALSE;

	// Phase 0, by game state (same precedence as drawOne)
	if (this->m_bCoveredPause) this->m_lpActExecRoot->recursiveExec0CoveredPause();
	else if (this->m_bEvent) this->m_lpActExecRoot->recursiveExec0Event();
	else if (this->m_bFreezeCam) this->m_lpActExecRoot->recursiveExec0FreezeCam();
	else if (this->m_bUncoveredPause) this->m_lpActExecRoot->recursiveExec0UncoveredPause();
	else {
		g_PortalManager.TestMembers();
		g_TeleporterManager.TestMembers();
		g_PlaneRegionManager.TestMembers();
		g_BoxRegionManager.TestMembers();
		g_DeathWarpManager.TestMembers();
		g_routeSectionManager.TestMembers();
		g_ChallengeRegionManager.TestMembers();
		this->m_lpActExecRoot->recursiveExec0Default();
	}

	g_collisionManager.RunAllQueries();
	g_lpTagManager.RunQueries();
	g_talkRegistry.TestTriggers();
	g_pointRegistry.RunQueries();
	g_ExitNameRegionManager.TestMembers();
	g_RacePathManager.UpdateMembers();
	g_CameraRegionManager.calledDuringExec();

	// Phase 1
	if (this->m_bCoveredPause) this->m_lpActExecRoot->recursiveExec1CoveredPause();
	else if (this->m_bEvent) this->m_lpActExecRoot->recursiveExec1Event();
	else if (this->m_bFreezeCam) this->m_lpActExecRoot->recursiveExec1FreezeCam();
	else if (this->m_bUncoveredPause) this->m_lpActExecRoot->recursiveExec1UncoveredPause();
	else this->m_lpActExecRoot->recursiveExec1Default();

	QueryPerformanceCounter(&endTime);
	g_timer.calculateElapsedTime(&this->m_ExecPerfCount, startTime, endTime);
}

// Inline helpers behind drawOne, drawLateTree, sortDrawList and drawOnePass,
// called directly by drawAllPasses and drawCameras too (no address of their own). Each
// calls the CActBase draw method for the current game state.

// Turn alpha blending on through the render state cache
static inline void setAlphaBlendOn() {
	if (g_alphaBlendEnabled != TRUE) {
		g_alphaBlendEnabled = TRUE;
		g_pMGameGLInterface->setAlphaBlendEnabled(TRUE);
	}
}

static inline void drawListByMode(CActMan * lpMan, CActBase * lpAct, unsigned phase) {
	     if (lpMan->m_bCoveredPause  ) lpAct->DrawListCoveredPause(phase);
	else if (lpMan->m_bEvent         ) lpAct->DrawListEvent(phase);
	else if (lpMan->m_bFreezeCam     ) lpAct->DrawListFreezeCam(phase);
	else if (lpMan->m_bUncoveredPause) lpAct->DrawListUncoveredPause(phase);
	else                               lpAct->DrawListDefault(phase);
}

static inline void sortDrawListInline(CActMan * lpMan) {
	lpMan->SortListByByte(0x00);
	lpMan->SortListByByte(0x08);
	lpMan->SortListByByte(0x10);
	lpMan->SortListByByte(0x18);
}

static inline void drawOneInline(CActMan * lpMan, CActBase * lpAct, unsigned phase) {
	drawListByMode(lpMan, lpAct, phase);
	if (lpMan->m_bDrawChildren) StoreMatrix(lpMan->m_mParentMatrix);
}

static inline void drawLateTreeByMode(CActMan * lpMan, CActBase * lpAct) {
	if (!lpAct) return;

	     if (lpMan->m_bCoveredPause  ) lpAct->drawLateTreeCoveredPause();
	else if (lpMan->m_bEvent         ) lpAct->drawLateTreeEvent();
	else if (lpMan->m_bFreezeCam     ) lpAct->drawLateTreeFreezeCam();
	else if (lpMan->m_bUncoveredPause) lpAct->drawLateTreeUncoveredPause();
	else                               lpAct->drawLateTreeDefault();
}

static inline void drawEarlyTreeByMode(CActMan * lpMan, CActBase * lpAct) {
	if (!lpAct) return;

	     if (lpMan->m_bCoveredPause  ) lpAct->drawEarlyTreeCoveredPause();
	else if (lpMan->m_bEvent         ) lpAct->drawEarlyTreeEvent();
	else if (lpMan->m_bFreezeCam     ) lpAct->drawEarlyTreeFreezeCam();
	else if (lpMan->m_bUncoveredPause) lpAct->drawEarlyTreeUncoveredPause();
	else                               lpAct->drawEarlyTreeDefault();
}

// The draw-list walk of drawOnePass, after its filter selection
static inline void drawManyByMode(
	CActMan * lpMan,
	eACTFLAG  flagFilterAny1,
	int       drawArg1,
	int       drawArg2,
	eACTFLAG  flagFilterAll,
	unsigned  otherBitfieldFilterAny,
	eACTFLAG  flagFilterNone,
	eACTFLAG  flagFilterAny2
) {
	CActBase * head = lpMan->m_lpDrawRoot;
	if (!head) return;

	     if (lpMan->m_bCoveredPause  ) head->drawManyCoveredPause  (flagFilterAny1, drawArg1, drawArg2, flagFilterAll, otherBitfieldFilterAny, flagFilterNone, flagFilterAny2);
	else if (lpMan->m_bEvent         ) head->drawManyEvent         (flagFilterAny1, drawArg1, drawArg2, flagFilterAll, otherBitfieldFilterAny, flagFilterNone, flagFilterAny2);
	else if (lpMan->m_bFreezeCam     ) head->drawManyFreezeCam     (flagFilterAny1, drawArg1, drawArg2, flagFilterAll, otherBitfieldFilterAny, flagFilterNone, flagFilterAny2);
	else if (lpMan->m_bUncoveredPause) head->drawManyUncoveredPause(flagFilterAny1, drawArg1, drawArg2, flagFilterAll, otherBitfieldFilterAny, flagFilterNone, flagFilterAny2);
	else                               head->drawManyDefault       (flagFilterAny1, drawArg1, drawArg2, flagFilterAll, otherBitfieldFilterAny, flagFilterNone, flagFilterAny2);
}

// Address: 0x00012580
// Status: matching
void CActMan::drawOne(CActBase * lpAct, unsigned phase) {
	drawOneInline(this, lpAct, phase);
}

// Address: 0x00012C10
// Status: matching
void CActMan::Init() {
	m_lpActExecRoot = NULL;
	if (m_InitState >= 0) {
		m_lpActExecRoot = new CActRoot(NULL, eACTID_NOTINDEXED, eACTFLAG_NONE);
	}
}

// CMGameGL slots drawAllPasses uses that CMGameGL.hpp leaves untyped

// Address: 0x00012C80
// Status: matching
// Runs the 14 draw passes of drawFuncArgs over the draw list for the current
// camera. Passes with flag bits 0xC000 are stencil passes (probably shadows):
// lighting off, drawn with arg1 and then, after +0x190, with arg2, and
// only when enabled (m_bDrawDemoShadows once the demo initializer
// exists, m_bDrawShadows before). When bTranslated is set, each pass is drawn
// once as is and once more under the camera's m_vPortalOffset.
// The enable test is written as an || of two && terms: a ternary or an
// if/else on a BOOL compiles to one shared test instead of two compares.
void CActMan::drawAllPasses(eACTFLAG flagFilterAll, BOOL bTranslated) {
	this->m_lpDrawSortRoot  = NULL;
	this->m_lplpDrawSortPtr = &g_lpActMan->m_lpDrawSortRoot;

	for (UINT i = 0; i < 14; i++) {
		if (g_specularEnable != FALSE) {
			g_specularEnable = FALSE;
			g_pMGameGLInterface->setSpecularEnable(FALSE);
		}
		if (drawFuncArgs[i].flagFilterAny &
		    (eACTFLAG_BLENDED1 | eACTFLAG_SORTED1 | eACTFLAG_AFTERSORTED1 |
		     eACTFLAG_BLENDED2 | eACTFLAG_SORTED2 | eACTFLAG_AFTERSORTED2 |
		     eACTFLAG_BLENDED3 | eACTFLAG_SORTED3 | eACTFLAG_AFTERSORTED3)) {
			setAlphaBlendOn();
		} else if (g_alphaBlendEnabled != FALSE) {
			g_alphaBlendEnabled = FALSE;
			g_pMGameGLInterface->setAlphaBlendEnabled(FALSE);
		}

		if (drawFuncArgs[i].flagFilterAny & (eACTFLAG_SHADOW1 | eACTFLAG_SHADOW2)) {
			// stencil pass
			CActBase * lpPlayDemo = g_lpActMan->m_lpActTbl[eACTID_PLAYDEMO];
			if (!((lpPlayDemo == NULL && this->m_bDrawShadows) ||
			      (lpPlayDemo != NULL && this->m_bDrawDemoShadows))) continue;
			if (g_lighting != FALSE) {
				g_lighting = FALSE;
				g_pMGameGLInterface->setLighting(FALSE);
			}
			if (g_lightBasePtr == NULL) continue;

			if (drawFuncArgs[i].flagFilterAny & eACTFLAG_SHADOW1)
				g_pMGameGLInterface->SetShadowColour(g_lightBasePtr->shadowColour1);
			else
				g_pMGameGLInterface->SetShadowColour(g_lightBasePtr->shadowColour2);
			if (g_pMGameGLInterface->setReverseCull(TRUE) < 0) continue;
			g_pMGameGLInterface->SetStencilIncrementState();

			if (bTranslated) {
				this->drawOnePass(drawFuncArgs[i].flagFilterAny, drawFuncArgs[i].arg1, -1,
					flagFilterAll, this->m_pCurrentDraw->m_dwDrawChildMask, eACTFLAG_CAMERA, eACTFLAG_NONE);
				PushMatrix();
				TranslateCoord(this->m_pCurrentDraw->m_vPortalOffset);
				this->drawOnePass(drawFuncArgs[i].flagFilterAny, drawFuncArgs[i].arg1, -1,
					flagFilterAll, this->m_pCurrentDraw->m_dwDrawChildMask, eACTFLAG_CAMERA, eACTFLAG_CAMERA);
				PopMatrix();
			} else {
				this->drawOnePass(drawFuncArgs[i].flagFilterAny, drawFuncArgs[i].arg1, -1,
					flagFilterAll, this->m_pCurrentDraw->m_dwDrawChildMask, eACTFLAG_NONE, eACTFLAG_NONE);
			}

			if (g_pMGameGLInterface->SetStencilDecrementState() < 0) continue;

			if (bTranslated) {
				this->drawOnePass(drawFuncArgs[i].flagFilterAny, drawFuncArgs[i].arg2, -1,
					flagFilterAll, this->m_pCurrentDraw->m_dwDrawChildMask, eACTFLAG_CAMERA, eACTFLAG_NONE);
				PushMatrix();
				TranslateCoord(this->m_pCurrentDraw->m_vPortalOffset);
				this->drawOnePass(drawFuncArgs[i].flagFilterAny, drawFuncArgs[i].arg2, -1,
					flagFilterAll, this->m_pCurrentDraw->m_dwDrawChildMask, eACTFLAG_CAMERA, eACTFLAG_CAMERA);
				PopMatrix();
			} else {
				this->drawOnePass(drawFuncArgs[i].flagFilterAny, drawFuncArgs[i].arg2, -1,
					flagFilterAll, this->m_pCurrentDraw->m_dwDrawChildMask, eACTFLAG_NONE, eACTFLAG_NONE);
			}

			if (g_texIndexPerStage[0] != -1) {
				g_texIndexPerStage[0] = -1;
				g_pMGameGLInterface->setTextureByIndex(0, -1);
			}
			if (g_texIndexPerStage[1] != -1) {
				g_texIndexPerStage[1] = -1;
				g_pMGameGLInterface->setTextureByIndex(1, -1);
			}

			if (drawFuncArgs[i].flagFilterAny & eACTFLAG_SHADOW1) {
				if (g_lightBasePtr->shadowColour1 == g_lightBasePtr->shadowColour2 &&
				           g_lightBasePtr->shadowSpecular1 == g_lightBasePtr->shadowSpecular2) {
					RECT all;
					all.left   = -1;
					all.right  = -1;
					all.top    = -1;
					all.bottom = -1;
					g_pMGameGLInterface->DrawScreenQuad(&all);
					g_pMGameGLInterface->setStencilEnable(TRUE);
					g_pMGameGLInterface->setStencilSettings(D3DSTENCILOP_ZERO, D3DCMP_ALWAYS, 1);
				} else {
					g_pMGameGLInterface->DrawScreenQuad(NULL);
					g_pMGameGLInterface->clear(D3DCLEAR_STENCIL);
				}
			} else {
				g_pMGameGLInterface->DrawScreenQuad(NULL);
				g_pMGameGLInterface->setStencilEnable(FALSE);
				g_pMGameGLInterface->setStencilSettings(D3DSTENCILOP_KEEP, D3DCMP_NEVER, 1);
			}
		} else {
			if (g_lighting != TRUE) {
				g_lighting = TRUE;
				g_pMGameGLInterface->setLighting(TRUE);
			}
			setAlphaBlendOn();
			if (bTranslated) {
				drawManyByMode(this, drawFuncArgs[i].flagFilterAny, drawFuncArgs[i].arg1, drawFuncArgs[i].arg2,
					flagFilterAll, this->m_pCurrentDraw->m_dwDrawChildMask, eACTFLAG_NONE, eACTFLAG_NONE);
				PushMatrix();
				TranslateCoord(this->m_pCurrentDraw->m_vPortalOffset);
				drawManyByMode(this, drawFuncArgs[i].flagFilterAny, drawFuncArgs[i].arg1, drawFuncArgs[i].arg2,
					flagFilterAll, this->m_pCurrentDraw->m_dwDrawChildMask, eACTFLAG_NOPORTALCOPY, eACTFLAG_NONE);
				PopMatrix();
			} else {
				this->drawOnePass(drawFuncArgs[i].flagFilterAny, drawFuncArgs[i].arg1, drawFuncArgs[i].arg2,
					flagFilterAll, this->m_pCurrentDraw->m_dwDrawChildMask, eACTFLAG_NONE, eACTFLAG_NONE);
			}
		}
	}
}

// Address: 0x000125E0
// Status: matching
void CActMan::drawOnePass(
	eACTFLAG flagFilterAny1,
	int      drawArg1,
	int      drawArg2,
	eACTFLAG flagFilterAll,
	unsigned otherBitfieldFilterAny,
	eACTFLAG flagFilterNone,
	eACTFLAG flagFilterAny2
) {
	eACTFLAG filterNone;
	eACTFLAG filterAny2;

	// Pick the exclusion/inclusion filters for the draw pass from the two flags
	if (flagFilterNone) {
		if (flagFilterAny2) {
			filterNone = eACTFLAG_NOPORTALCOPY;
			filterAny2 = eACTFLAG_NONE;
		} else {
			filterNone = eACTFLAG_NONE;
			filterAny2 = eACTFLAG_NONE;
		}
	} else {
		filterNone = eACTFLAG_NONE;
		filterAny2 = eACTFLAG_PORTALCOPY;
	}

	drawManyByMode(this, flagFilterAny1, drawArg1, drawArg2, flagFilterAll, otherBitfieldFilterAny, filterNone, filterAny2);
}

// Address: 0x00012680
// Status: matching
void CActMan::drawLateTree(CActBase * lpAct) {
	drawLateTreeByMode(this, lpAct);
}

// Address: 0x000126D0
// Status: matching
void CActMan::setCoveredPauseNextFrame(BOOL bVal) {
	if (bVal) m_bCoveredPauseNextFrame = TRUE;
	else      m_bNoCoveredPauseNextFrame = TRUE;
}

// Address: 0x000126F0
// Status: matching
void CActMan::setEventNextFrame(BOOL bVal) {
	if (bVal) m_bEventNextFrame = TRUE;
	else      m_bNoEventNextFrame = TRUE;
}

// Address: 0x00012710
// Status: matching
void CActMan::setFreezeCamNextFrame(BOOL bVal) {
	if (bVal) m_bFreezeCamNextFrame = TRUE;
	else      m_bNoFreezeCamNextFrame = TRUE;
}

// Address: 0x00012730
// Status: matching
void CActMan::setUncoveredPauseNextFrame(BOOL bVal) {
	if (bVal) m_bUncoveredPauseNextFrame = TRUE;
	else      m_bNoUncoveredPauseNextFrame = TRUE;
}

// Address: 0x00012750
// Status: matching
void CActMan::DrawChildren() {
	this->m_bDrawChildren = TRUE;
}

// Address: 0x00012760
// Status: matching
void CActMan::DrawSkip() {
	this->m_bSkipDraw = TRUE;
}

// Address: 0x00012770
// Status: matching
void CActMan::Fatal() {
	m_bFatal = TRUE;
	FadeOutMusic(0);
	StopAllSounds();
	
	HANDLE hFile = CreateFile(
		"Z:\\Media\\Cache\\JSRF_FATAL.ERR",
		GENERIC_WRITE,
		0,
		NULL,
		CREATE_ALWAYS,
		FILE_FLAG_NO_BUFFERING,
		NULL
	);

	if (hFile != INVALID_HANDLE_VALUE) {
		CloseHandle(hFile);
	}
}

// Address: 0x000127B0
// Status: matching
void CActMan::SetDrawMode(eDRAWMODE Mode) {
	this->m_DrawMode = Mode;
}

// Address: 0x000127C0
// Status: matching
void CActMan::SetGlobal(eGLOBAL Index, DWORD dwVal) {
	this->m_Globals[Index] = dwVal;
}

// Address: 0x000127E0
// Status: matching
DWORD CActMan::GetGlobal(eGLOBAL Index) {
	return this->m_Globals[Index];
}

// Address: 0x000127F0
// Status: matching
void CActMan::InsertDrawList(CActBase * lpAct) {
	if (lpAct->m_ActFlag & eACTFLAG_CAMERACHILD) {
		lpAct->m_lpDrawNext = NULL;
		lpAct->m_lplpDrawBeforePtr = NULL;
		lpAct->m_lplplpDrawLastPtr = NULL;
		return;
	}

	CDrawBase*** lplplpDrawPtr = (lpAct->m_ActFlag & eACTFLAG_CAMERA) ?
		&m_lplpCamPtr : (CDrawBase***)&m_lplpDrawPtr;

	lpAct->m_lplpDrawBeforePtr = (CActBase**)*lplplpDrawPtr;
	**lplplpDrawPtr = (CDrawBase*)lpAct;
	*lplplpDrawPtr = (CDrawBase**)&lpAct->m_lpDrawNext;
	lpAct->m_lpDrawNext = NULL;
	lpAct->m_lplplpDrawLastPtr = (CActBase***)lplplpDrawPtr;
}

// Address: 0x00012840
// Status: matching
void CActMan::DeleteDrawList(CActBase * lpAct) {
	if (!lpAct->m_lplplpDrawLastPtr) return;
	*lpAct->m_lplpDrawBeforePtr = lpAct->m_lpDrawNext;

	if (lpAct->m_lpDrawNext) {
		lpAct->m_lpDrawNext->m_lplpDrawBeforePtr = lpAct->m_lplpDrawBeforePtr;
		return;
	}

	*lpAct->m_lplplpDrawLastPtr = lpAct->m_lplpDrawBeforePtr;
}

// Address: 0x00012870
// Status: matching
void CActMan::RegisterAction(eACTID ActID, CActBase * lpAct) {
	if (0 <= ActID && ActID < eACTID_CNT)
		this->m_lpActTbl[ActID] = lpAct;
}

// Address: 0x00012890
// Status: matching
void CActMan::FreeActID(eACTID ActID) {
	if (0 <= ActID && this->m_lpActTbl[ActID] != NULL)
		this->m_lpActTbl[ActID] = NULL;
}

// Address: 0x000128C0
// Status: matching
CActBase * CActMan::GetAction(eACTID ActID) {
	return 0 <= ActID ? this->m_lpActTbl[ActID] : NULL;
}

// Address: 0x000128E0
// Status: matching
int CActMan::GetFreeActionID(eACTID Min, eACTID Max) {
	if (Min <= Max) do
		if (this->m_lpActTbl[Min] == NULL) return Min;
		else                               Min = eACTID(Min + 1);
	while (Min <= Max);

	return -1;
}

// Address: 0x00012910
// Status: matching
BOOL CActMan::ActionIDAvail(eACTID ActID) {
	return this->m_lpActTbl[ActID] == NULL;
}

// Address: 0x00012930
// Status: matching
void CActMan::SwapActID(eACTID ActID1, eACTID ActID2) {
	CActBase * tmp           = this->m_lpActTbl[ActID1];
	this->m_lpActTbl[ActID1] = this->m_lpActTbl[ActID2];
	this->m_lpActTbl[ActID2] = tmp;

	if (this->m_lpActTbl[ActID1] != NULL) this->m_lpActTbl[ActID1]->m_ActID = ActID1;
	if (this->m_lpActTbl[ActID2] != NULL) this->m_lpActTbl[ActID2]->m_ActID = ActID2;
}

// Address: 0x00012980
// Status: matching
void CActMan::ClearScreen() {
	g_pMGameGLInterface->setClearColour(this->m_BgColor);
	g_pMGameGLInterface->setViewport(NULL);
	g_pMGameGLInterface->clear(0xFFFFFFFF);
}

// Address: 0x000129B0
// Status: matching
void CActMan::EnableDemoShadows() {
	this->m_bDrawDemoShadows = TRUE;
}

// Address: 0x000129C0
// Status: matching
void CActMan::SetLogosStarted(BOOL bVal) {
	this->m_bLogosStarted = bVal;
}

// Address: 0x000129D0
// Status: matching
void CActMan::initSortDrawList() {
	this->m_lpDrawSortRoot  = NULL;
	this->m_lplpDrawSortPtr = &g_lpActMan->m_lpDrawSortRoot;
}

// Address: 0x000129F0
// Status: matching
CActBase * CActMan::getSortList() {
	return this->m_lpDrawSortRoot;
}

// Address: 0x00012A00
// Status: matching
void CActMan::InsertDrawSortList(CActBase * lpAct) {
	lpAct->m_lpZSort         = NULL;
	*this->m_lplpDrawSortPtr = lpAct;
	this->m_lplpDrawSortPtr  = &lpAct->m_lpZSort;
}

// Address: 0x000131A0
// Status: matching
void CActMan::sortDrawList() {
	sortDrawListInline(this);
}

// Address: 0x00012A20
// Status: matching
// One pass of the radix sort behind sortDrawList: distribute the sort list
// into 256 bins by one byte of m_dwZSort, then chain the bins back together
// from bin 255 down to bin 0.
// The shift count is a full 32-bit parameter: the original loads it with a
// plain mov and shifts by cl. An unsigned char parameter
// adds a movzx, which also moves the loop alignment padding.
void CActMan::SortListByByte(DWORD dwSortKeyBitOffset) {
	// empty every bin; each bin's tail pointer starts at its root
	for (int i = 0; i < 256; i++) {
		this->m_lpDrawSortBinRoots[i]  = NULL;
		this->m_lplpDrawSortBinPtrs[i] = &this->m_lpDrawSortBinRoots[i];
	}

	// distribute the list into the bins, keeping each bin in list order
	CActBase * lpAct = this->m_lpDrawSortRoot;
	while (lpAct != NULL) {
		unsigned uBin = (lpAct->m_dwZSort >> dwSortKeyBitOffset) & 0xff;
		*this->m_lplpDrawSortBinPtrs[uBin] = lpAct;
		CActBase ** lplpNext = &lpAct->m_lpZSort;
		lpAct = *lplpNext;
		*lplpNext = NULL;
		this->m_lplpDrawSortBinPtrs[uBin] = lplpNext;
	}

	// chain the non-empty bins back into the sort list
	this->m_lpDrawSortRoot  = NULL;
	this->m_lplpDrawSortPtr = &this->m_lpDrawSortRoot;
	for (int i = 255; i >= 0; i--) {
		if (this->m_lpDrawSortBinRoots[i] != NULL) {
			*this->m_lplpDrawSortPtr = this->m_lpDrawSortBinRoots[i];
			this->m_lplpDrawSortPtr  = this->m_lplpDrawSortBinPtrs[i];
		}
	}
}

// Address: 0x00012AC0
// Status: matching
void CActMan::SetFallbackBgColor(D3DCOLOR Color, BOOL bUseFallback) {
	this->m_bUseFallbackBgColor = bUseFallback;
	this->m_BgColorFallback     = Color;
}

// Address: 0x00012AE0
// Status: matching
CActRoot::CActRoot(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag) :
	CActBase(lpParent, ActID, ActFlag) {
	initFileManager(this);
	new CActSequence(this, eACTID_ACTSEQUENCE, eACTFLAG_NONE);
	new CTrtSoundXbox(this, eACTID_SOUNDMANAGER, eACTFLAG_NONE);
	new CTrtADXStreamManagerXbox(this, eACTID_ADXSTREAMMANAGER, eACTFLAG_NONE);
	new CFadeManager(NULL, eACTID_FADEMANAGER, eACTFLAG_CAMERA);
}

// Address: 0x00012BE0
// Status: matching
CActRoot::~CActRoot() {
}

// Address: 0x00012BF0
// Status: matching
// CActMan::`scalar_deleting_destructor', generated with the vtable.

// Address: 0x000131D0
// Status: matching
// CActRoot::`scalar_deleting_destructor', generated with the vtable.

// Address: 0x000131F0
// Status: matching
// Draws the cameras in four phases, then the plain draw list:
//  1. those flagged eACTFLAG_DRAWFIRST; if one of them drew children, the back buffer is set and cleared again;
//  2. the others, eDRAWPHASE_CAMERA;
//  3. the same again, eDRAWPHASE_AFTERCAMERA;
//  4. those flagged eACTFLAG_DRAWLAST, sorted by m_dwZSort, without fog.
void CActMan::drawCameras() {
	BOOL bDrewFirst = FALSE;
	CDrawBase * lpCam;

	// Phase 1: cameras that draw before everything else
	this->m_pCurrentDraw = this->m_lpCamRoot;
	if (this->m_lpCamRoot != NULL) {
		while (this->m_pCurrentDraw != NULL) {
			if (this->m_pCurrentDraw->m_ActFlag & eACTFLAG_DRAWFIRST) {
				this->m_CurrentDrawActID     = this->m_pCurrentDraw->m_ActID;
				this->m_CurrentDrawViewIndex = this->m_pCurrentDraw->m_ViewIndex;
				IdentityMatrix();
				setAlphaBlendOn();
				this->m_bDrawChildren = FALSE;
				drawOneInline(this, this->m_pCurrentDraw, eDRAWPHASE_CAMERA);
				if (this->m_bDrawChildren) {
					bDrewFirst = TRUE;
					if (g_pMGameGLInterface->BeginScene() >= 0) {
						this->drawAllPasses(eACTFLAG_REFLECTED, FALSE);
						setAlphaBlendOn();
						drawEarlyTreeByMode(this, this->m_pCurrentDraw->m_lpChild);
						setAlphaBlendOn();
						this->m_bDrawChildren = FALSE;
						this->drawOne(this->m_pCurrentDraw, eDRAWPHASE_AFTERCAMERA);
						if (this->m_bDrawChildren) this->drawLateTree(this->m_pCurrentDraw->m_lpChild);
						g_pMGameGLInterface->EndScene();
					}
				}
			}
			this->m_pCurrentDraw = (CDrawBase *)this->m_pCurrentDraw->m_lpDrawNext;
		}

		// a camera drew to its own target: back to the back buffer, cleared
		if (bDrewFirst) {
			if (g_texIndex != -1) {
				g_texIndex = -1;
				g_pMGameGLInterface->setRenderTargetFromArray(-1);
			}
			g_pMGameGLInterface->setClearColour(this->m_BgColor);
			g_pMGameGLInterface->setViewport(NULL);
			g_pMGameGLInterface->clear(0xffffffff);
		}
	}

	// Phase 2: the remaining cameras
	this->m_pCurrentDraw = this->m_lpCamRoot;
	while (this->m_pCurrentDraw != NULL) {
		this->m_CurrentDrawActID     = this->m_pCurrentDraw->m_ActID;
		this->m_CurrentDrawViewIndex = this->m_pCurrentDraw->m_ViewIndex;
		IdentityMatrix();
		if (!(this->m_pCurrentDraw->m_ActFlag & (eACTFLAG_DRAWFIRST | eACTFLAG_DRAWLAST))) {
			setAlphaBlendOn();
			this->m_bDrawChildren = FALSE;
			drawOneInline(this, this->m_pCurrentDraw, eDRAWPHASE_CAMERA);
			if (this->m_bDrawChildren &&
			    g_pMGameGLInterface->BeginScene() >= 0) {
				eACTFLAG flags = this->m_pCurrentDraw->m_ActFlag;
				if (!(flags & eACTFLAG_NODRAWLIST)) {
					if (flags & eACTFLAG_CAMERAPORTALCOPY) this->drawAllPasses(eACTFLAG_NONE, TRUE);
					else                  this->drawAllPasses(eACTFLAG_NONE, FALSE);
				}
				setAlphaBlendOn();
				drawEarlyTreeByMode(this, this->m_pCurrentDraw->m_lpChild);
				g_pMGameGLInterface->EndScene();
			}
		}
		this->m_pCurrentDraw = (CDrawBase *)this->m_pCurrentDraw->m_lpDrawNext;
	}
	if (g_texIndex != -1) {
		g_texIndex = -1;
		g_pMGameGLInterface->setRenderTargetFromArray(-1);
	}

	if (g_pMGameGLInterface->BeginScene() < 0) return;

	// Phase 3: the same cameras, second pass
	this->m_pCurrentDraw = this->m_lpCamRoot;
	while (this->m_pCurrentDraw != NULL) {
		this->m_CurrentDrawActID     = this->m_pCurrentDraw->m_ActID;
		this->m_CurrentDrawViewIndex = this->m_pCurrentDraw->m_ViewIndex;
		if (!(this->m_pCurrentDraw->m_ActFlag & (eACTFLAG_DRAWFIRST | eACTFLAG_DRAWLAST))) {
			this->m_bDrawChildren = FALSE;
			drawOneInline(this, this->m_pCurrentDraw, eDRAWPHASE_AFTERCAMERA);
			if (this->m_bDrawChildren) drawLateTreeByMode(this, this->m_pCurrentDraw->m_lpChild);
		}
		this->m_pCurrentDraw = (CDrawBase *)this->m_pCurrentDraw->m_lpDrawNext;
	}

	// Collect the cameras kept out of phases 2 and 3 and sort them by
	// m_dwZSort (initSortDrawList and InsertDrawSortList written out,
	// sortDrawList inline)
	this->m_pCurrentDraw    = this->m_lpCamRoot;
	this->m_lpDrawSortRoot  = NULL;
	this->m_lplpDrawSortPtr = &g_lpActMan->m_lpDrawSortRoot;
	UINT nSorted = 0;
	while (this->m_pCurrentDraw != NULL) {
		lpCam = this->m_pCurrentDraw;
		if (lpCam->m_ActFlag & eACTFLAG_DRAWLAST) {
			CActMan * lpMan = g_lpActMan;
			lpCam->m_lpZSort         = NULL;
			*lpMan->m_lplpDrawSortPtr = lpCam;
			nSorted++;
			lpMan->m_lplpDrawSortPtr  = &lpCam->m_lpZSort;
		}
		this->m_pCurrentDraw = (CDrawBase *)this->m_pCurrentDraw->m_lpDrawNext;
	}
	sortDrawListInline(g_lpActMan);

	// Phase 4: the sorted cameras, with fog off
	if (nSorted > 0) {
		g_pMGameGLInterface->clear(D3DCLEAR_ZBUFFER | D3DCLEAR_STENCIL);
		BOOL bFog = g_fogEnable;
		if (g_fogEnable != FALSE) {
			g_fogEnable = FALSE;
			g_pMGameGLInterface->setFogEnable(FALSE);
		}
		this->m_pCurrentDraw = (CDrawBase *)g_lpActMan->m_lpDrawSortRoot;
		while (this->m_pCurrentDraw != NULL) {
			this->m_CurrentDrawActID     = this->m_pCurrentDraw->m_ActID;
			this->m_CurrentDrawViewIndex = this->m_pCurrentDraw->m_ViewIndex;
			IdentityMatrix();
			setAlphaBlendOn();
			this->m_bDrawChildren = FALSE;
			drawOneInline(this, this->m_pCurrentDraw, eDRAWPHASE_CAMERA);
			if (this->m_bDrawChildren) {
				if (!(this->m_pCurrentDraw->m_ActFlag & eACTFLAG_NODRAWLIST))
					this->drawAllPasses(eACTFLAG_NONE, FALSE);
				setAlphaBlendOn();
				this->m_bDrawChildren = FALSE;
				this->drawOne(this->m_pCurrentDraw, eDRAWPHASE_AFTERCAMERA);
				if (this->m_bDrawChildren) this->drawLateTree(this->m_pCurrentDraw->m_lpChild);
			}
			this->m_pCurrentDraw = (CDrawBase *)this->m_pCurrentDraw->m_lpZSort;
		}
		if (g_fogEnable != bFog) {
			g_fogEnable = bFog;
			g_pMGameGLInterface->setFogEnable(bFog);
		}
	}

	// The plain draw list
	if (this->m_lpDrawRoot != NULL) {
		setAlphaBlendOn();
		this->drawOnePass(eACTFLAG_DRAWAFTERCAMERAS, 0, 0, eACTFLAG_NONE, 1, eACTFLAG_NONE, eACTFLAG_NONE);
	}
	g_pMGameGLInterface->EndScene();
}

// Address: 0x00013930
// Status: matching
// Draws one frame: reset the render target and the cached render states,
// clear, draw the trees unless this frame is skipped, then record the
// performance counters and the time the frame took.
void CActMan::draw() {
	LARGE_INTEGER start;
	LARGE_INTEGER end;
	QueryPerformanceCounter(&start);

	g_pMGameGLInterface->setRenderTargetFromArray(-1);
	g_texIndex = -1;
	g_pMGameGLInterface->setClearColour(this->m_BgColor);
	g_pMGameGLInterface->setViewport(NULL);
	g_pMGameGLInterface->clear(0xffffffff);

	for (UINT stage = 0; stage < 4; stage++) {
		g_texIndexPerStage[stage] = -1;
		g_pMGameGLInterface->setTextureByIndex(stage, -1);
	}
	g_pMGameGLInterface->setAlphaBlendEnabled(FALSE);
	g_alphaBlendEnabled = FALSE;
	g_pMGameGLInterface->setSpecularEnable(FALSE);
	g_specularEnable = FALSE;
	g_pMGameGLInterface->setTexCoordIndex(0, 0);
	g_pMGameGLInterface->setTexCoordIndex(1, 1);
	g_pMGameGLInterface->setTexCoordIndex(2, 2);
	g_pMGameGLInterface->setTexCoordIndex(3, 3);

	if (!this->m_bSkipDraw) this->drawCameras();

	g_pMGameGLInterface->getPerfCounters(&this->m_PerfCounters);
	QueryPerformanceCounter(&end);
	g_timer.calculateElapsedTime(&this->m_DrawPerfCount, start, end);
}

// Address: 0x00013A80
// Status: matching
void CActMan::RunFrame() {
	// Apply the state changes requested last frame. Each change zeroes the
	// start button states so the press that caused it is not seen again.
	if (m_bCoveredPauseNextFrame)     { DisarmButtons(); m_bCoveredPause   = TRUE;  }
	if (m_bNoCoveredPauseNextFrame)   { DisarmButtons(); m_bCoveredPause   = FALSE; }
	if (m_bEventNextFrame)            { DisarmButtons(); m_bEvent          = TRUE;  }
	if (m_bNoEventNextFrame)          { DisarmButtons(); m_bEvent          = FALSE; }
	if (m_bFreezeCamNextFrame)        { DisarmButtons(); m_bFreezeCam      = TRUE;  }
	if (m_bNoFreezeCamNextFrame)      { DisarmButtons(); m_bFreezeCam      = FALSE; }
	if (m_bUncoveredPauseNextFrame)   { DisarmButtons(); m_bUncoveredPause = TRUE;  }
	if (m_bNoUncoveredPauseNextFrame) { DisarmButtons(); m_bUncoveredPause = FALSE; }
	m_bCoveredPauseNextFrame     = FALSE;
	m_bNoCoveredPauseNextFrame   = FALSE;
	m_bEventNextFrame            = FALSE;
	m_bNoEventNextFrame          = FALSE;
	m_bFreezeCamNextFrame        = FALSE;
	m_bNoFreezeCamNextFrame      = FALSE;
	m_bUncoveredPauseNextFrame   = FALSE;
	m_bNoUncoveredPauseNextFrame = FALSE;

	readInput();
	this->m_bSkipDraw = FALSE;
	this->ActionExec();

	if (this->m_DrawMode == eDRAWMODE_YES) {
		rdtsc();

		// The colours are set up in the graphics settings (0-255 per channel)
		this->m_Color        = ((GS(COLOR_R) << 8 | GS(COLOR_G)) << 8) | GS(COLOR_B);
		this->m_AmbientColor = ((GS(AMBIENT_R) << 8 | GS(AMBIENT_G)) << 8) | GS(AMBIENT_B);
		this->m_ShadowColor  = (((GS(SHADOWCOLOR_A) << 8 | GS(SHADOWCOLOR_R)) << 8 | GS(SHADOWCOLOR_G)) << 8) | GS(SHADOWCOLOR_B);
		if (!this->m_bUseFallbackBgColor) {
			this->m_BgColor = ((GS(BGCOLOR_R) << 8 | GS(BGCOLOR_G)) << 8) | GS(BGCOLOR_B);
		} else {
			this->m_BgColor = this->m_BgColorFallback;
		}

		CLightingAction * lighting = (CLightingAction *)this->m_lpActTbl[eACTID_LIGHTINGACTION];
		if (lighting) {
			lighting->setAmbientColour(this->m_AmbientColor);
			lighting->setColour(this->m_Color);
		}

		g_gammaRamp->setGammaRampChannel(GSF(G_CONTRAST_R), GSF(G_LUMINANCE_R), CHANNEL_R);
		g_gammaRamp->setGammaRampChannel(GSF(G_CONTRAST_G), GSF(G_LUMINANCE_G), CHANNEL_G);
		g_gammaRamp->setGammaRampChannel(GSF(G_CONTRAST_B), GSF(G_LUMINANCE_B), CHANNEL_B);
		g_gammaRamp->commitGammaRamp();

		g_pMGameGLInterface->setMipMapLODBias(0, GSF(MIPMAPLOD_BIAS));
		g_pMGameGLInterface->setMipMapLODBias(1, GSF(MIPMAPLOD_BIAS));

		this->draw();

		if (this->m_bDrawProfilingInfo) {
			if (g_texIndex != -1) {
				g_texIndex = -1;
				g_pMGameGLInterface->setRenderTargetFromArray(-1);
			}
			if (g_pMGameGLInterface->BeginScene() >= 0) {
				if (g_textureOps[0] != eTEXTUREOP_MODULATECOLOUR) {
					g_textureOps[0] = eTEXTUREOP_MODULATECOLOUR;
					g_pMGameGLInterface->setTextureOps(0, eTEXTUREOP_MODULATECOLOUR);
				}
				if (g_texIndexPerStage[0] != -1) {
					g_texIndexPerStage[0] = -1;
					g_pMGameGLInterface->setTextureByIndex(0, -1);
				}
				if (g_texIndexPerStage[1] != -1) {
					g_texIndexPerStage[1] = -1;
					g_pMGameGLInterface->setTextureByIndex(1, -1);
				}
				g_lpTimesNewRoman->drawFormat(0x32, 300,   "Object=%d", g_objectCount);
				g_objectCount = 0;
				g_lpTimesNewRoman->drawFormat(0x32, 0x140, "Fps=%d", this->m_PerfCounters.fps);
				g_lpTimesNewRoman->drawFormat(0x32, 0x154, "Tps=%d", this->m_PerfCounters.trianglesPerSecond);
				g_lpTimesNewRoman->drawFormat(0x32, 0x168, "Tpf=%d", this->m_PerfCounters.frameTriangleCnt);
				g_lpTimesNewRoman->drawFormat(0x32, 0x17C, "Exec =%dus", this->m_ExecPerfCount.QuadPart);
				g_lpTimesNewRoman->drawFormat(0x32, 400,   "Draw =%dus", this->m_DrawPerfCount.QuadPart);
				if (g_textureOps[0] != eTEXTUREOP_MODULATE) {
					g_textureOps[0] = eTEXTUREOP_MODULATE;
					g_pMGameGLInterface->setTextureOps(0, eTEXTUREOP_MODULATE);
				}
				DrawDebugExtras();
				g_pMGameGLInterface->EndScene();
			}
		}
		if (!this->m_bSkipDraw) g_pMGameGLInterface->swapDefault();
	} else if (this->m_DrawMode == eDRAWMODE_WAITVBLANK) {
		while (getVblankCount() == this->m_dwVblankCount) {}
		this->m_DrawMode = eDRAWMODE_YES;
		if (!this->m_bSkipDraw) g_pMGameGLInterface->swapDefault();
	}

	this->m_dwFrameCount++;
	this->m_dwAnimFrame++;
}

// Address: 0x00013F80
// Status: matching
int CActMan::RunMainLoop() {
	if (this->m_InitState >= 0) while (true) {
		if (!this->m_bFatal) this->RunFrame();
		else {
			readInput();
			Sleep(0x10);
		}
	} else return -1;
}

// Address: 0x001EB880
SDrawFuncArgs drawFuncArgs[14] = {
	{ eACTFLAG_OPAQUE1, eDRAWPHASE_OPAQUE1, -1 },
	{ eACTFLAG_BLENDED1, eDRAWPHASE_BLENDED1, -1 },
	{ eACTFLAG_SORTED1, eDRAWPHASE_DEPTH1, eDRAWPHASE_SORTED1 },
	{ eACTFLAG_AFTERSORTED1, eDRAWPHASE_AFTERSORTED1, -1 },
	{ eACTFLAG_SHADOW1, eDRAWPHASE_SHADOWINCR1, eDRAWPHASE_SHADOWDECR1 },
	{ eACTFLAG_OPAQUE2, eDRAWPHASE_OPAQUE2, -1 },
	{ eACTFLAG_BLENDED2, eDRAWPHASE_BLENDED2, -1 },
	{ eACTFLAG_SORTED2, eDRAWPHASE_DEPTH2, eDRAWPHASE_SORTED2 },
	{ eACTFLAG_AFTERSORTED2, eDRAWPHASE_AFTERSORTED2, -1 },
	{ eACTFLAG_SHADOW2, eDRAWPHASE_SHADOWINCR2, eDRAWPHASE_SHADOWDECR2 },
	{ eACTFLAG_OPAQUE3, eDRAWPHASE_OPAQUE3, -1 },
	{ eACTFLAG_BLENDED3, eDRAWPHASE_BLENDED3, -1 },
	{ eACTFLAG_SORTED3, eDRAWPHASE_DEPTH3, eDRAWPHASE_SORTED3 },
	{ eACTFLAG_AFTERSORTED3, eDRAWPHASE_AFTERSORTED3, -1 }
};
