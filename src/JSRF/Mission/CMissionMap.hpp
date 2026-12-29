/* JSRF Decompilation: JSRF/Mission/CMissionMap.hpp
CMissionMap (vtable 0x001D27C8), the map of a running mission. The map of the pause screen, CPauseMap, shares
its drawing.
*/
#ifndef CMISSIONMAP_HPP
#define CMISSIONMAP_HPP

#include "../Event/Action.hpp"

struct PauseOptions;

struct CMissionMap : CDrawBase {
    CModel * map;                // 0x98, FileGet(eFILETYPE_MAP, ...)
    CModel * sprites[35];     // 0x9C, SPRNORM 0x6C-0x77, then 0xBE-0xD4 (the pins, by item type)
    float scale;                    // 0x128
    D3DVECTOR position;             // 0x12C, from g_stageCameraPositions by stage number
    D3DVECTOR target;               // 0x138, from g_stageCameraTargets
    int angles[3];                  // 0x144, from g_stageCameraAngles in 16-bit angles
    D3DVECTOR offset;               // 0x150, (-32, 24, 42)
    int state;                      // 0x15C, set to 2 by SetState
    DWORD unused_0x160;
    DWORD stageId;                  // 0x164, constructor argument 4
    DWORD file;                     // 0x168, high word of stageId
    UINT stageNumber;               // 0x16C
    int hasPath;                   // 0x170
    int frame;                      // 0x174
    int pathCount;                  // 0x178
    int pathIndex;                  // 0x17C
    D3DVECTOR * path;               // 0x180, FileGet(eFILETYPE_MAP, ..., 3, ...)
    PauseOptions * settings; // 0x184

    CMissionMap(CActBase *, eACTID, eACTFLAG, DWORD stageId);
    virtual ~CMissionMap();
    virtual void Exec0Default();
    virtual void DrawListDefault(unsigned pass);
    void Exec0Event() { Exec0Default(); }
    void Exec0CoveredPause() { Exec0Default(); }
    void DrawListEvent(unsigned pass);
    void DrawListCoveredPause(unsigned pass) { DrawListDefault(pass); }
    int HeadingBetween(float * from, float * to);
    void DrawTagMarkers();
    void DrawTalkMarkers();
    void DrawBallMarker();
    void DrawFlagMarker();
    void StepPath();
    void DrawPath();
    void SetState(int);
    void DrawMapItems();
};

#endif
