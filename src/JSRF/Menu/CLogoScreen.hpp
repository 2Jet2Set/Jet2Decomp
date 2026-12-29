/* JSRF Decompilation: JSRF/Menu/CLogoScreen.hpp
CLogoScreen, the logos at the start of the game.
*/

#ifndef CLOGOSCREEN_HPP
#define CLOGOSCREEN_HPP

#include "../Event/Action.hpp"
#include "../Files/Language.hpp"
#include "../../MUSASHI/CDrawFactory.hpp"
#include "../Files/CFileLoader.hpp"

#include "../../MUSASHI/CQuadBatch.hpp"
#include "../Musashi.hpp"

struct CDrawFactory;

struct CLogoScreen : CDrawBase {
	enum {
		LOGO_SEGA,
		LOGO_SMILEBIT,
		LOGO_ADX,
		LOGO_DOLBY,
		LOGO_LEGAL
	};

	// Three states for each logo, and the last
	enum {
		STATE_SEGA_FADES_IN,
		STATE_SEGA_STAYS,
		STATE_SEGA_FADES_OUT,
		STATE_SMILEBIT_FADES_IN,
		STATE_SMILEBIT_STAYS,
		STATE_SMILEBIT_FADES_OUT,
		STATE_ADX_FADES_IN,
		STATE_ADX_STAYS,
		STATE_ADX_FADES_OUT,
		STATE_DOLBY_FADES_IN,
		STATE_DOLBY_STAYS,
		STATE_DOLBY_FADES_OUT,
		STATE_LEGAL_FADES_IN,
		STATE_LEGAL_STAYS,
		STATE_LEGAL_FADES_OUT,
		STATE_END
	};

	UINT                 logoDisplayState;         // 0x98, STATE_
	UINT                 logoSustainedFramecount;  // 0x9C
	BOOL                 skipAttempted;            // 0xA0
	BOOL                 cacheBuilderStarted;      // 0xA4
	int                  logosTexKey;              // 0xA8
	int                  legalTexKey;              // 0xAC
	eLANGUAGE           language;                 // 0xB0
	UINT                 adxLogoBufIndex;          // 0xB4
	CQuadBatch * quads;

	CLogoScreen(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag);
	virtual ~CLogoScreen();
	virtual void Exec0Default();
	virtual void DrawListDefault(unsigned);
	virtual void DrawListFreezeCam(unsigned);
};

void StartLogos(struct CActSequence* lpSeq);

#endif
