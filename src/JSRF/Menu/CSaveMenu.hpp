/* JSRF Decompilation: JSRF/Menu/CSaveMenu.hpp
CSaveMenu, the save menu: three pages (the place, the slot, the confirmation) and the save file in memory.
*/
#ifndef CSAVEMENU_HPP
#define CSAVEMENU_HPP

#include "../Event/Action.hpp"
#include "../Files/SaveData.hpp" // SaveSlot
#include "../Hud/RepeatTimer.hpp"
#include "../Files/CXboxSaveManager.hpp"

struct SaveMenuList;
struct SaveMenuItem;
struct SaveFile;

// The menus of CSaveMenu
enum eSAVEMENU {
	eSAVEMENU_MEDIA,  // the hard disk and the memory units
	eSAVEMENU_SLOTS,
	eSAVEMENU_CONFIRM
};

enum eSAVEMODE {
	eSAVEMODE_SAVE,
	eSAVEMODE_LOAD
};

// saveScreenMessages[language]
enum eSAVETEXT {
	eSAVETEXT_NEWDATA,
	eSAVETEXT_DATA1,         // this and the next two: the slots
	eSAVETEXT_PICK      = 4,
	eSAVETEXT_LOADTHIS,
	eSAVETEXT_CREATENEW,
	eSAVETEXT_OVERWRITE,
	eSAVETEXT_CHAPTER,
	eSAVETEXT_PLAYTIME
};

struct CSaveMenu : CDrawBase {
	enum {
		STATE_NEW,
		STATE_OPENS,
		STATE_CHOOSES,
		STATE_MESSAGE,    // until the message is closed
		STATE_SAVES,
		STATE_LOADS,
		STATE_LOADED = 7,
		STATE_CLOSES
	};

	// Where the slots come from
	enum {
		SOURCE_FILE,
		SOURCE_NEW
	};

	DWORD               state;          // 0x98
	DWORD               unused_0x9C;
	int                 counter;        // 0xA0
	int                 mode;           // 0xA4, eSAVEMODE
	int                 current;        // 0xA8, eSAVEMENU
	BYTE                pad_0xAC[0x334 - 0xAC];
	BOOL                inputEnabled;       // 0x334, set by the constructor; InputMenu runs only while it is set
	int                 unused_0x338;
	SaveMenuList *  menus;          // 0x33C, three
	SaveMenuItem *  lists[3];       // 0x340
	SXboxSaveInfoHeader headers[9];     // 0x34C
	RepeatTimer     repeat[10];     // by eREPEAT
	eACTID              children[3];    // 0x66C
	SaveFile *      m_lpvSaveData;  // 0x678
	BYTE *              slotData[3];    // 0x67C
	SaveSlot        slots[3];       // 0x688
	int                 noSaveFile;      // nonzero: no save file yet

	CSaveMenu(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, int mode, SXboxSaveInfoHeader * headers);
	virtual ~CSaveMenu();
	void Exec0Default();
	void DrawListDefault(unsigned);

	// Execute and draw as in the Default state
	void Exec0CoveredPause()   { Exec0Default(); }
	void Exec0UncoveredPause() { Exec0Default(); }
	void DrawListCoveredPause  (unsigned phase) { DrawListDefault(phase); }
	void DrawListUncoveredPause(unsigned phase) { DrawListDefault(phase); }
	// Nothing drawn in the FreezeCam state (CDrawBase draws)
	void DrawListFreezeCam(unsigned) {}

	int  GetMenuCursor(int menu);
	BOOL IsItemEnabled(int menu, int item);
	void ShowMenu(int which, BOOL create);
	void InitMenus();
	void FillSlotMenu(int source);
	// Defined in the class: elsewhere it compiles before ConfirmItem, which then differs
	int GetHeaderIndex(int item);
	void SetSlotsUsed(int source);
	BOOL Save();
	BOOL RecordSlot(int slot);
	BOOL LoadSlot(UINT slot);
	SaveSlot * GetSlots();
	SXboxSaveInfoHeader * GetHeader(int item);
	BOOL AllocSaveFile(int source);
	void ConfirmItem();
	void CancelMenu();
	void MoveCursorUp();
	void MoveCursorDown();
	void MoveCursorLeft();
	void MoveCursorRight();
	void InputLoad();
	void InputSave();
	void InputMenu();
};

void CreateSaveMenu(int mode, void* headers);

#endif
