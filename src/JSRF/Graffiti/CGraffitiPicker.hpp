/* JSRF Decompilation: JSRF/Graffiti/CGraffitiPicker.hpp
CGraffitiPicker, the page of the graffiti menu that picks the tag of each size to use, a collected one or the
player's own.
*/

#ifndef CGRAFFITIPICKER_HPP
#define CGRAFFITIPICKER_HPP

#include "../Event/Action.hpp"
#include "Graffiti.hpp"

struct CGraffitiPicker : CActBase {
	enum {
		STATE_START,
		STATE_WAIT_FOR_SCAN,
		STATE_PICK_TYPE,
		STATE_PICK_CELL,
		STATE_ASK,
		STATE_LEAVE,
		STATE_SAVE_CHOICE,
		STATE_FADE_IN = 8,
		STATE_SCAN = 10,
		STATE_WAIT_FOR_RESCAN,
		STATE_LOAD_TAG,
		STATE_WAIT_FOR_TAG,
		STATE_SHOW_TAG = 16,
		STATE_HIDE_TAG,
		STATE_NOT_READ,
		STATE_CAMERA = 20,
		STATE_FADE_IN_TEXTS,
		STATE_LOAD_TAGS,
		STATE_FREE_TEXTURES,
		STATE_QUEUE_PRESSORS,
		STATE_WAIT_FOR_PRESSORS,
		STATE_END
	};

	int              state;      // 0x44, 0-0x1A, Exec0Default
	DWORD            unused_0x48;
	int              step;       // 0x4C, the tag file being loaded (state 0x16)
	BOOL             loading;    // 0x50
	UINT             counter;    // 0x54
	GraffitiTags tags[4];    // 0x58, a copy of CGraffitiMenu::tags made by the constructor
	int              backupIndex;         // 0xF8, 0 or 1 for a custom tag, 2 or 3 for the others (1 more from tag size 4): given to the two copies of the picture

	CGraffitiPicker(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag);
	virtual ~CGraffitiPicker();
	virtual void Exec0Default();
	virtual void DrawListDefault(unsigned phase);

	BOOL WriteTagFile(int size);
	void ShowCollectedTags();
	void ShowSavedTags();
	void DrawTagName(float alpha);
	void DrawPageCaption();
	void ShowListEntries();
	void DrawListModels(BOOL openingCamera);
};

#endif
