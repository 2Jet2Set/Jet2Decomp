/* A panel of the 0x1167 object (CPauseScreen): the options of the pause in the city, with the soul and tag counts (vtable 0x001D2A00, 0x1B8 bytes,
MissionMap). */
#ifndef CCITYPAUSEPANEL_HPP
#define CCITYPAUSEPANEL_HPP

#include "../Event/Action.hpp"


// Panel of the 0x1167 object: the options of the pause in the city (vtable 0x1D2A00, 0x1B8 bytes)
struct CCityPausePanel : CActBase {
    CModel * noiseTop;
    CModel * noiseBottom;
    CModel * returnIcon;
    CModel * charactersIcon;
    CModel * unused_0x54;
    CModel * saveIcon;
    CModel * notebookIcon;
    CModel * unused_0x60;
    CModel * unusedSprite;
    CModel * heldSoulsSprite;        // FileGet 0x9C, kept enabled
    CModel * soulCountSprite;
    CModel * corners;
    Motion * cornersAnim;   // 0x74
    float cornersFrame;             // 0x78
    CModel * background;
    CModel * rButton;
    CModel * lButton;
    Motion * buttonAnim;    // 0x88
    float buttonFrame;              // 0x8C
    CModel * stick;
    Motion * stickAnim;     // 0x94
    float stickFrame;               // 0x98
    D3DVECTOR position;             // 0x9C
    BYTE pad_0xA8[0x1A8 - 0xA8];
    int unused_0x1A8;
    int unused_0x1AC;
    int selection;                  // 0x1B0
    float timer;                    // 0x1B4

    CCityPausePanel(CActBase *, eACTID, eACTFLAG);
    virtual ~CCityPausePanel();
    virtual void Exec0CoveredPause();
    virtual void DrawListCoveredPause(unsigned pass);
    // The Event and FreezeCam execute slots call Exec0Default, which this panel leaves empty
    void Exec0Event() { Exec0Default(); }
    void Exec0FreezeCam() { Exec0Default(); }
};

#endif
