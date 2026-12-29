/* JSRF Decompilation: JSRF/Mission/MissionOverlay.hpp
What MissionOverlay.cpp and its neighbours need; the class is in CMissionOverlay.hpp.
*/

#ifndef MISSIONOVERLAY_HPP
#define MISSIONOVERLAY_HPP

#include "CMissionOverlay.hpp"

void FillPauseSummary(struct MissionStats * out);


BOOL IsMessageBoxAbsent();
void SetPauseMenuFlag(int kind, BOOL set);
void ClearWindows();
void SetCancelAllowed(int allowed);

// What it makes
struct CMissionClock;
struct CPlayerBadges;
struct CLapMarkers;
struct CRaceMarkers;
struct CCountdown;

#include "../Hud/CBallMarker.hpp"
#include "../Menu/CCharacterSelectOverlay.hpp"
#endif
