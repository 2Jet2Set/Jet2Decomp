/* JSRF Decompilation: JSRF/Menu/MissionStartWindow.hpp
CMissionStartWindow, the window at the start of a mission.
*/
#ifndef MISSIONSTARTWINDOW_HPP
#define MISSIONSTARTWINDOW_HPP
#include "../Hud/CCaption.hpp"

#include "../Mission/MissionStats.hpp"

struct CMissionStartWindow : CActBase {
    int confirmFlags;
    CModel * noiseTop;
    CModel * noiseBottom;
    CModel * unusedSprite;
    CModel * corners;
    Motion * cornersAnim;
    float cornersFrame;
    CModel * background;
    CModel * introSprite;
    Motion * introAnim;
    float introFrame;
    D3DVECTOR position;
    UINT state;                       // 0x7C
    UINT previousState;               // 0x80
    DWORD unused_0x84;
    int closed;                       // 0x88, output of the confirmation box
    int choice;                       // 0x8C
    eACTID childId;                    // 0x90
    UINT file;
    UINT variant;
    int unusedArgument;
    PauseOptions * settings;   // 0xA0, mission block's final pointer

    CMissionStartWindow(CActBase *, eACTID, eACTFLAG, int, int);
    virtual ~CMissionStartWindow();
    virtual void Exec0Default();
    virtual void DrawListDefault(unsigned pass);
    void Exec0Event() { Exec0Default(); }
    void Exec0CoveredPause() { Exec0Default(); }
    void DrawListEvent(unsigned pass) { DrawListDefault(pass); }
    void DrawListCoveredPause(unsigned pass) { DrawListDefault(pass); }
    void WaitForAPress();
    BOOL CheckReconnect();
};

// The next object's constructor is at 0x111DF0; its vtable at 0x1D27C8
// and 0x188-byte allocation establish its identity and size.
#include "../Mission/CMissionMap.hpp"
#endif
