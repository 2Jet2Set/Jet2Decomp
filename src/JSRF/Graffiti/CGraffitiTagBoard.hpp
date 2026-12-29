/* JSRF Decompilation: JSRF/Graffiti/CGraffitiTagBoard.hpp
CGraffitiTagBoard, the page of the graffiti menu that picks a saved tag to edit.
*/

#ifndef CGRAFFITITAGBOARD_HPP
#define CGRAFFITITAGBOARD_HPP

#include "../Event/Action.hpp"
#include "Graffiti.hpp"

struct CGraffitiTagBoard : CActBase {
	enum {
		STATE_START,
		STATE_WAIT_FOR_SCAN,
		STATE_CAMERA,
		STATE_FADE_IN_TEXTS,
		STATE_PICK_CELL,
		STATE_LOAD_TAG,
		STATE_SHOW_TAG,
		STATE_HIDE_TAG,
		STATE_ASK,
		STATE_LEAVE,
		STATE_SCAN,
		STATE_WAIT_FOR_RESCAN,
		STATE_NOT_READ
	};

	UINT             state;    // 0x44, 0 to 12 (Exec0Default)
	DWORD            unused_0x48;
	GraffitiTags tags[4];  // 0x4C, the menu's: the constructor keeps the selected ones, the destructor puts them back

	CGraffitiTagBoard(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag);
	virtual ~CGraffitiTagBoard();
	virtual void Exec0Default();
	virtual void DrawListDefault(unsigned phase);

	void DrawStateHint();
};

#endif
