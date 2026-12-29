/* JSRF Decompilation: JSRF/Hud/CMissionPausePanel.hpp
CMissionPausePanel, the options of the pause screen (CPauseScreen) in a mission.
*/
#ifndef CMISSIONPAUSEPANEL_HPP
#define CMISSIONPAUSEPANEL_HPP

#include "../Event/Action.hpp"


// Panel of the 0x1167 object: the options of the pause in a mission (vtable 0x1D2AA8, 0x1A0 bytes)
struct CMissionPausePanel : CActBase {
    CModel * noiseTop;
    CModel * noiseBottom;
    CModel * returnIcon;
    CModel * restartIcon;
    CModel * unused_0x54;
    CModel * unusedSprite;
    CModel * corners;
    Motion * cornersAnim;   // 0x60
    float cornersFrame;             // 0x64
    CModel * background;
    CModel * introSprite;        // FileGet(eFILETYPE_MISC, 0, 1, 0x10) for kinds 4 and 0xC
    Motion * introAnim;    // 0x70
    float introFrame;                   // 0x74
    CModel * stick;
    Motion * stickAnim;     // 0x7C
    float stickFrame;               // 0x80
    D3DVECTOR position;             // 0x84
    BYTE pad_0x90[0x190 - 0x90];
    int unused_0x190;
    int unused_0x194;
    int selection;                  // 0x198
    float timer;                    // 0x19C

    CMissionPausePanel(CActBase *, eACTID, eACTFLAG);
    virtual ~CMissionPausePanel();
    virtual void Exec0CoveredPause();
    virtual void DrawListCoveredPause(unsigned pass);
    void Exec0Event() { Exec0Default(); }
    void Exec0FreezeCam() { Exec0Default(); }
};

#endif
