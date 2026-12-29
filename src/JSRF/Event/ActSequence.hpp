/* JSRF Decompilation: JSRF/Event/ActSequence.hpp
CActSequence, the course of the game from the logos over the title and the missions to the ending.
*/

#ifndef ACTSEQUENCE_HPP
#define ACTSEQUENCE_HPP

#include "Action.hpp"
#include <xtl.h>

// Numeric IDs for methods in CActSequence::fSequenceMethods
enum eSEQUENCE {
	eSEQUENCE_Init,
	eSEQUENCE_LoadSprNorm,
	eSEQUENCE_WaitSaveLoadErr,
	eSEQUENCE_StartBuildCache,
	eSEQUENCE_WaitStartupGone,
	eSEQUENCE_SwitchAfterStartup,
	eSEQUENCE_LoadLogos,
	eSEQUENCE_StartLogos,
	eSEQUENCE_WaitDestructLogos,
	eSEQUENCE_FreeLogos,
	eSEQUENCE_PrepareTitle,
	eSEQUENCE_SetMethodAfterTitle,
	eSEQUENCE_WaitEndTitle,
	eSEQUENCE_SwitchAfterTitle,
	eSEQUENCE_PrepareHandleTitleMenuSelection,
	eSEQUENCE_PrepareLoadGameMenu,
	eSEQUENCE_WaitEndLoadGameMenu,
	eSEQUENCE_LoadMarks,
	eSEQUENCE_WaitLoadMarks,
	eSEQUENCE_StartHandleTitleMenuSelection,
	eSEQUENCE_LoadFullRoboyMenu,
	eSEQUENCE_StartFullRoboyMenu,
	eSEQUENCE_WaitEndFullRoboyMenu,
	eSEQUENCE_ReturnFromFullRoboyMenu,
	eSEQUENCE_nop0x18, // Guess these were dummied out
	eSEQUENCE_nop0x19,
	eSEQUENCE_nop0x1a,
	eSEQUENCE_nop0x1b,
	eSEQUENCE_PrepareStoryOrVsMission,
	eSEQUENCE_NopStoryOrVsMission,
	eSEQUENCE_WaitEndStoryOrVsMission,
	eSEQUENCE_ReturnFromStoryOrVsMission,
	eSEQUENCE_PrepareTutorial,
	eSEQUENCE_NopTutorial,
	eSEQUENCE_WaitEndTutorial,
	eSEQUENCE_ReturnFromTutorial,
	eSEQUENCE_PrepareTestRun,
	eSEQUENCE_NopTestRun,
	eSEQUENCE_WaitEndTestRun,
	eSEQUENCE_ReturnFromTestRun,
	eSEQUENCE_PrepareVsMission,
	eSEQUENCE_NopVsMission,
	eSEQUENCE_WaitEndVsMission,
	eSEQUENCE_ReturnFromVsMission,
	eSEQUENCE_PrepareGraffitiMenu,
	eSEQUENCE_WaitLoadGraffitiMenu,
	eSEQUENCE_WaitEndGraffitiMenu,
	eSEQUENCE_ReturnFromGraffitiMenu,
	eSEQUENCE_NopStinger,
	eSEQUENCE_PrepareStinger,
	eSEQUENCE_WaitEndStinger,
	eSEQUENCE_ReturnFromStinger,
	eSEQUENCE_PrepareEnding,
	eSEQUENCE_WaitLoadEnding,
	eSEQUENCE_WaitEndEnding,
	eSEQUENCE_ReturnFromEnding,
	eSEQUENCE_PrepareVsMenu,
	eSEQUENCE_WaitLoadVsMenu,
	eSEQUENCE_WaitEndVsMenu,
	eSEQUENCE_ReturnFromVsMenu,
	eSEQUENCE_PrepareEndingSaveMenu,
	eSEQUENCE_StartEndingSaveMenu,
	eSEQUENCE_WaitEndEndingSaveMenu,
	eSEQUENCE_ReturnFromEndingSaveMenu
};

struct CActSequence : CActBase {
	DWORD m_dwChapterBackup; // Holds chapter to return to
	eSEQUENCE m_NextMethod;  // Next method to call in state machine

	CActSequence(CActBase *lpParent, eACTID ActID, eACTFLAG Flags);
	virtual ~CActSequence();

	void Exec0Default();
	void Exec0Event();
	void Exec0CoveredPause();
	void Exec0FreezeCam();
	void Exec0UncoveredPause();

	void nop();

	// Methods forming state machine
	void Init();
	void LoadSprNorm();
	void WaitSaveLoadErr();
	void StartBuildCache();
	void WaitStartupGone();
	void LoadLogos();
	void StartLogos();
	void WaitDestructLogos();
	void FreeLogos();
	void PrepareTitle();
	void SetMethodAfterTitle();
	void WaitEndTitle();
	void SwitchOnGlobal();
	void PrepareHandleTitleMenuSelection();
	void PrepareLoadGameMenu();
	void WaitEndLoadGameMenu();
	void LoadMarks();
	void WaitLoadMarks();
	void StartHandleTitleMenuSelection();
	void LoadFullRoboyMenu();
	void StartFullRoboyMenu();
	void WaitEndFullRoboyMenu();
	void ReturnFromFullRoboyMenu();
	void PrepareStoryOrVsMission();
	void NopStoryOrVsMission();
	void WaitEndStoryOrVsMission();
	void ReturnFromStoryOrVsMission();
	void PrepareTutorial();
	void NopTutorial();
	void WaitEndTutorial();
	void ReturnFromTutorial();
	void PrepareTestRun();
	void NopTestRun();
	void WaitEndTestRun();
	void ReturnFromTestRun();
	void PrepareVsMission();
	void NopVsMission();
	void WaitEndVsMission();
	void ReturnFromVsMission();
	void PrepareGraffitiMenu();
	void WaitLoadGraffitiMenu();
	void WaitEndGraffitiMenu();
	void ReturnFromGraffitiMenu();
	void PrepareVsMenu();
	void WaitLoadVsMenu();
	void WaitEndVsMenu();
	void ReturnFromVsMenu();
	void PrepareEndingSaveMenu();
	void StartEndingSaveMenu();
	void WaitEndEndingSaveMenu();
	void ReturnFromEndingSaveMenu();
	void PrepareEnding();
	void WaitLoadEnding();
	void WaitEndEnding();
	void ReturnFromEnding();
	void NopStinger();
	void PrepareStinger();
	void WaitEndStinger();
	void ReturnFromStinger();
};

// Signature of methods in fSequenceMethods array, minus namespace
typedef void ActSequenceMethod();


// Numeric IDs for possible selections in the title menu
enum eTITLEMENUSELECTION {
	eTITLEMENUSELECTION_NEWGAME,
	eTITLEMENUSELECTION_LOADGAME,
	eTITLEMENUSELECTION_VSMENU,
};

#endif
