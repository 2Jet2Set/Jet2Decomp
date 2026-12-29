/* JSRF Decompilation: JSRF/Graffiti/CGraffitiCreator.hpp
CGraffitiCreator, the page of the graffiti menu where a tag is made or edited.
*/
#ifndef CGRAFFITICREATOR_HPP
#define CGRAFFITICREATOR_HPP

#include "../Event/Action.hpp"

// The page (vtable 0x001DA350)
struct CGraffitiCreator : CActBase {
	enum {
		STATE_START,
		STATE_TAG_SIZE,
		STATE_LIST,
		STATE_TOOL,
		STATE_ASK_TO_LEAVE,
		STATE_FADE_TO_LIST
	};

	int              state;      // 0x44, STATE_*
	int              tagSize;   // 0x48, picked on the first list, 0 to 4
	int              previousState;         // 0x4C, where a refused leave box returns to; never written
	int              cursor;     // 0x50
	int              pageOffset;         // 0x54, read by nothing
	int              mainCursor;   // 0x58, kept while the tools of the letters are listed
	int              unused_0x5C;        // 0x5C
	int              showOkHint;   // 0x60, the hint of A is drawn
	int              showBackHint;   // 0x64, that of B
	BYTE             pad_0x68[0x7C - 0x68];
	int              editorRestored;   // 0x7C, set once the editor was made again after the board of saved tags
	DWORD            previousTag;   // 0x80, the tag of the first player that the board of saved tags replaced
	int              pickedSize;   // 0x84, the size of the tag picked on the board, -1 for an empty cell
	float            keyboardFade;   // 0x88, 0 to 1
	GraffitiTags tags[4];    // 0x8C, by player, given back to the menu
	int              partCount;  // 0x12C, the parts of the tag that are set

	CGraffitiCreator(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag);
	virtual ~CGraffitiCreator();
	void ReadEntryInput();
	void ShowEntries();
	void DrawScrollingText(int index);
	void DrawKeyboardModels(float alpha);
	void DrawSavePage();
	void RenderPaintPage();
	void RenderLetteringPage();
	void DrawScene();
	void DrawPage();
	void DrawSceneWithHint();
	void ShowList();
	int  InputTagSize();
	void DrawNumber(int number, float x, float y);
	void DrawTagSizePage();
	virtual void Exec0Default();
	virtual void DrawListDefault(unsigned phase);
};

#endif
