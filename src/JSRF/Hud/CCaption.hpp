/* JSRF Decompilation: JSRF/Hud/CCaption.hpp
CCaption, words shown over the screen, made of models and animations. The kinds are 0 to 14 messages (FINISH,
GAME OVER; 8 a disc, 9 a bar), 15 to 37 the names of the stages, 39 FLAG, 40 to 43 1st to 4th, 44 FINAL LAP.
*/

#ifndef CCAPTION_HPP
#define CCAPTION_HPP

#include "../Effect/CLensFlare.hpp" // CModel, LightStack
#include "../Menu/CharacterGridMenu.hpp" // Motion, FileGet
#include "../../MUSASHI/MMatrix.hpp"

// What a caption says (CCaption::kind)
enum eCAPTION {
	eCAPTION_FINISH,
	eCAPTION_GAMEOVER,
	eCAPTION_GAMESET,
	eCAPTION_YOULOSE,
	eCAPTION_CLEARED,
	eCAPTION_PERFECT,
	eCAPTION_TIMEOVER,
	eCAPTION_YOUWIN,
	eCAPTION_DISC,
	eCAPTION_BAR,
	eCAPTION_TIMEUP           = 11,
	eCAPTION_COMPLETE,
	eCAPTION_GRAFFITICLEARED,
	eCAPTION_GRAFFITICOMPLETE,
	eCAPTION_STAGENAME,             // of the first stage, the others follow
	eCAPTION_FLAG             = 39,
	eCAPTION_1ST,
	eCAPTION_2ND,
	eCAPTION_3RD,
	eCAPTION_4TH,
	eCAPTION_FINALLAP
};

// The bits of the constructor's flags
enum eCAPTIONFLAG {
	eCAPTIONFLAG_ISWINDOWPART  = 1 << 24, // which its end tells the window
	eCAPTIONFLAG_OFENDMENU     = 1 << 25, // whose window it belongs to
	eCAPTIONFLAG_OFCLEARSCREEN = 1 << 26, // whose window it belongs to
	eCAPTIONFLAG_OFWINDOW      = 1 << 27,
	eCAPTIONFLAG_INVIEWPORT    = 1 << 28, // of the window
	eCAPTIONFLAG_HIDDEN        = 1 << 29,
	eCAPTIONFLAG_PULSES        = 1 << 30,
	eCAPTIONFLAG_HIGHER        = 1 << 31
};

struct CCaption : CActBase {
	enum {
		TYPE_SINGLE,
		TYPE_STAGE_NAME,
		TYPE_LAYERED
	};

	enum {
		STATE_SET_UP,
		STATE_BACK_FADES_IN,
		STATE_BACK_ALONE,
		STATE_WORDS_FADE_IN,
		STATE_TELL_DONE,
		STATE_STAY,
		STATE_FADE_OUT,
		STATE_DELETE
	};

	// Bits of drawFlags
	enum {
		DRAW_FADES_IN    = 0x10000000,
		DRAW_FADES_OUT   = 0x20000000,
		DRAW_IN_VIEWPORT = 0x40000000 // moved by g_captionDrawOffsets
	};

	UINT              drawFlags;
	D3DVECTOR         position;       // 0x48, g_spriteOrigins[1][0]
	int               kind;           // 0x54, constructor argument 4
	int               type;           // 0x58, 0, 1 or 2 by kind: the tables of the states
	UINT              flags;          // 0x5C, constructor argument 6
	CModel *        models[3];        // 0x60
	Motion *  animation3;     // 0x6C, FileGet(eFILETYPE_SPRNORM, 0, 2, 0x10)
	float             frame3;         // 0x70
	float             alpha;          // 0x74
	float             pulseStep;       // -1.0 at first, the step of the pulse (its sign turns at the ends)
	CModel *        backModel;        // 0x7C
	Motion *  animation;      // 0x80, the one that runs
	Motion *  animations[2];  // 0x84, FileGet(eFILETYPE_SPRNORM, 0, 2, 7 and 8)
	float             frame;          // 0x8C
	float             backAlpha;      // 0x90
	int               state;          // 0x94
	UINT              counter;        // 0x98
	int *             done;           // 0x9C, constructor argument 5: set to 1 when the words are there
	int               delay;          // 0xA0, constructor argument 7
	int               viewportIndex;  // the viewport of the owner, an index into g_captionDrawOffsets (four per camera mode)
	float             scale;          // 0xA8

	CCaption(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, UINT kind, void * done, UINT flags, UINT delay);
	virtual ~CCaption();
	virtual void Exec0Default();
	virtual void DrawListDefault(unsigned phase);

	// Inline slots
	void Exec0Event()          { Exec0Default(); }
	void Exec0CoveredPause()   { Exec0Default(); }
	void Exec0FreezeCam()      { Exec0Default(); }
	void Exec0UncoveredPause() { Exec0Default(); }
	void DrawListEvent         (unsigned phase) { DrawListDefault(phase); }
	void DrawListCoveredPause  (unsigned phase) { DrawListDefault(phase); }
	void DrawListFreezeCam     (unsigned phase) { DrawListDefault(phase); }
	void DrawListUncoveredPause(unsigned phase) { DrawListDefault(phase); }

	int  SetState(int state);
	void SetFlagBits(UINT mask, BOOL on);
	void LoadSingleFiles();
	void LoadStageNameFiles();
	void LoadLayeredFiles();
	void UpdateSingle();
	void UpdateStageName();
	void UpdateLayered();
	void DrawSingle();
	void DrawLayered();
};

typedef void (CCaption::*CaptionState)();

#endif
