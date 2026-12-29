/* JSRF Decompilation: JSRF/Menu/CCityMap.hpp
CCityMap, the panel of the pause screen (CPauseScreen) with the map of the city.
*/
#ifndef CCITYMAP_HPP
#define CCITYMAP_HPP

#include "../Event/Action.hpp"


// vtable 0x001D2AE8
struct CCityMap : CDrawBase {
    CModel * stagePieces[23];   // 0x98, of the stages that are open
    CModel * stageNames[23];   // 0xF4, of the stages that are open
    float progress;                 // 0x150
    float speed;                    // 0x154, 1 or -1: progress goes from 0 to 1.5 and back
    BYTE pad_0x158[0x1D8 - 0x158];
    D3DVECTOR eye;                  // 0x1D8, from g_cityMapEye
    int angles[3];                  // 0x1E4, from g_cityMapAngles
    D3DVECTOR target;               // 0x1F0, from g_cityMapTarget
    D3DVECTOR offset;               // 0x1FC, (-32, 24, 42)
    int unused_0x208;
    int unused_0x20C;

    CCityMap(CActBase *, eACTID, eACTFLAG);
    virtual ~CCityMap();
    virtual void Exec0Default();
    virtual void Exec0CoveredPause();
    virtual void DrawListCoveredPause(unsigned pass);
    void Exec0Event() { Exec0Default(); }
    void Exec0FreezeCam() { Exec0Default(); }
};

#endif
