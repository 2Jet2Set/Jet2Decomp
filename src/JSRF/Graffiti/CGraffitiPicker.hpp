/* JSRF Decompilation: JSRF/Graffiti/CGraffitiPicker.hpp
The page that picks the graffiti to use (vtable 0x001DA2C0, 0xFC bytes; the action 0x1DE3 that
CGraffitiMenu::Exec0Default makes; GraffitiTagEdit): it allocates the work buffers
g_tagBufferSS-g_tagBufferXL, prepares the textures of the menu, keeps a copy of the selected
tags of the four players and runs the loading, the choice and the saving of the tags. Its helpers
work on the menu, mostly without reading the page. */

#ifndef CGRAFFITIPICKER_HPP
#define CGRAFFITIPICKER_HPP

#include "../Event/Action.hpp"
#include "Graffiti.hpp"

struct CGraffitiPicker : CActBase {
	int              state;      // 0x44, 0-0x1A, Exec0Default
	DWORD            unused_0x48;
	int              step;       // 0x4C, the tag file being loaded (state 0x16)
	BOOL             loading;    // 0x50
	UINT             counter;    // 0x54
	GraffitiTags tags[4];    // 0x58, a copy of CGraffitiMenu::tags made by the constructor
	int              backupIndex;         // 0xF8, 0 or 1 for a custom tag, 2 or 3 for the others (1 more from tag size 4): given to the two copies of the picture

	CGraffitiPicker(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag);   // 0x001244E0
	virtual ~CGraffitiPicker();                                              // 0x00124700, scalar deleting destructor 0x00124B00
	virtual void Exec0Default();                                          // 0x00125100
	virtual void DrawListDefault(unsigned phase);                       // 0x00124BD0

	BOOL WriteTagFile(int size);
	void ShowCollectedTags();
	void ShowSavedTags();
	void DrawTagName(float alpha);
	void DrawPageCaption();
	void ShowListEntries();
	void DrawListModels(BOOL openingCamera);
};

#endif
