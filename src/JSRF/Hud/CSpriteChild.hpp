/* JSRF Decompilation: JSRF/Hud/CSpriteChild.hpp
CSpriteChild, a sprite drawn as a child of another action. CGridSprite of the versus menu is the same but for
its Exec0Default.
*/

#ifndef CSPRITECHILD_HPP
#define CSPRITECHILD_HPP

#include "../Menu/CCharacterGridTypes.hpp" // CModel, Motion, SpriteTexMatrix
#include "../Menu/ScreenBars.hpp" // CScreenBars
#include "../../MUSASHI/MMatrix.hpp"

struct CSpriteChild : CActBase {
	enum {
		FLAG_LIT = 1 << 31 // from the front
	};

	int              flags;
	DWORD            unused_0x48;
	D3DVECTOR        position;     // g_spriteOrigins[1][0]
	DWORD            pad_0x58[2];
	D3DVECTOR        offset;
	int              rotation[3];
	D3DVECTOR        scale;
	float            depth;
	DWORD            kind;
	DWORD            fileIndex;
	DWORD            spriteIndex;
	DWORD            animIndex;
	CModel * sprite;
	Motion * animation;
	float            frame;     // animation frame
	DWORD            unused_0xA4;
	DWORD            state;     // 0: start, 1: playing
	DWORD            unused_0xAC;
	SpriteTexMatrix textureTransform;
	BOOL             hasTextureTransform;

	CSpriteChild(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, int kind, UINT fileIndex, UINT spriteIndex,
		int animIndex, D3DVECTOR * offset, int * rotation, D3DVECTOR * scale, SpriteTexMatrix * spriteSource,
		float depth, int flags);
	virtual ~CSpriteChild();
	virtual void Exec0Default();
	virtual void DrawListDefault(unsigned phase);

	// Execute as in the Default state
	void Exec0Event()          { Exec0Default(); }
	void Exec0CoveredPause()   { Exec0Default(); }
	void Exec0FreezeCam()      { Exec0Default(); }
	void Exec0UncoveredPause() { Exec0Default(); }
	void DrawListEvent         (unsigned phase) { DrawListDefault(phase); }
	void DrawListCoveredPause  (unsigned phase) { DrawListDefault(phase); }
	void DrawListFreezeCam     (unsigned phase) { DrawListDefault(phase); }
	void DrawListUncoveredPause(unsigned phase) { DrawListDefault(phase); }
};

// Makes the bars of the screen (CScreenBars) if there are none and opens them
void __cdecl OpenBars(float frames);
// Plays a sound of the sound manager 8
void __cdecl PlaySystemSound(UINT soundId);
// The number of a stage from its id (the file in the high word, the stage in
// the low one)
DWORD __cdecl StageIndex(DWORD dwStageId);

#endif
