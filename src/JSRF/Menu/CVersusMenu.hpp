/* JSRF Decompilation: JSRF/Menu/CVersusMenu.hpp
CVersusMenu, the versus menu: the page it shows and the page asked for.
*/
#ifndef CVERSUSMENU_HPP
#define CVERSUSMENU_HPP

#include "../Event/Action.hpp"

enum eVERSUSKIND {
	eVERSUSKIND_BATTLE,
	eVERSUSKIND_PRACTICE
};

enum eVERSUSGAME {
	eVERSUSGAME_CITYRUSH,
	eVERSUSGAME_BALLHOG,
	eVERSUSGAME_FLAG,
	eVERSUSGAME_GRAFFITIWARS,
	eVERSUSGAME_TAGGERSTAG,
	eVERSUSGAME_STORYFLAGS,   // a mission of the story with flags
	eVERSUSGAME_STORYBALL     // and one with a ball
};

// The stages of the versus menu
enum eVERSUSSTAGE {
	eVERSUSSTAGE_SHOWAPARK,
	eVERSUSSTAGE_RADENPARK,
	eVERSUSSTAGE_TSUZURAPARK,
	eVERSUSSTAGE_EXPOSTADIUM,
	eVERSUSSTAGE_SECONDSTADIUM,
	eVERSUSSTAGE_REGULATORYDISTRICT,
	eVERSUSSTAGE_CHUOSTREET,         // this and the next two: for two players at most
	eVERSUSSTAGE_SEWAGEBOTTOM,
	eVERSUSSTAGE_HIGHWAYZERO
};

// By the numbers of the pads
enum eVERSUSTEAMS {
	eVERSUSTEAMS_NONE,
	eVERSUSTEAMS_12AGAINST34,
	eVERSUSTEAMS_13AGAINST24,
	eVERSUSTEAMS_14AGAINST23,
	eVERSUSTEAMS_1AGAINSTREST,
	eVERSUSTEAMS_PRACTICE1,    // one player practises
	eVERSUSTEAMS_PRACTICE2     // two do
};

enum eVERSUSPAGE {
	eVERSUSPAGE_GAME       = 1,
	eVERSUSPAGE_CHARACTERS,
	eVERSUSPAGE_TAGS,
	eVERSUSPAGE_MISSION,        // the end of the menu: the mission starts
	eVERSUSPAGE_LEAVE           // the end of the menu without one
};

struct CVersusMenu : CActBase {
	int  shownPage;   // 0x44, eVERSUSPAGE
	int  previousPage;   // 0x48
	int  requestedPage;   // 0x4C, 0 for none
	DWORD unused_0x50;

	CVersusMenu(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag);
	virtual ~CVersusMenu();
	virtual void Exec0Default();
	void SetVsMission();
	void RequestPage(int page);
	int  ShownPage();
};

#endif
