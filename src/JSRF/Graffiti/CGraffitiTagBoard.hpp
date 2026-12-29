/* JSRF Decompilation: JSRF/Graffiti/CGraffitiTagBoard.hpp
CGraffitiTagBoard, the page of the graffiti menu that picks a saved tag to edit.
*/

#ifndef CGRAFFITITAGBOARD_HPP
#define CGRAFFITITAGBOARD_HPP

#include "../Event/Action.hpp"
#include "Graffiti.hpp"

struct CGraffitiTagBoard : CActBase {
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
