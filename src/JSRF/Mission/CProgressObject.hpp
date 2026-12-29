/* JSRF Decompilation: JSRF/Mission/CProgressObject.hpp
What CProgressObject.cpp needs; the class is in CProgress.hpp.
*/

#ifndef CPROGRESSOBJECT_HPP
#define CPROGRESSOBJECT_HPP

#include "../Event/Action.hpp"
#include "../Files/LoadedFiles.hpp"
#include "../Player/Motion.hpp"
#include "../Hud/Timer.hpp" // Timer, g_timer, ShowProblemWithDisc
#include "../../MUSASHI/MMatrix.hpp"

void pauseMusicVoiceStreams(BOOL paused);
BOOL StopSound(int handle);
UINT GetReadAttempts();

// Bits of CProgress::flags
#define PROGRESS_DISC_CHECK  0x01 // set after 15 seconds
#define PROGRESS_NO_DRAW     0x02 // Show(..., TRUE): no animation, only the fade
#define PROGRESS_PAUSED      0x04 // Show paused the music and made a sound
#define PROGRESS_UNCOVERED   0x08 // hidden while the uncovered pause is running

#include "CProgress.hpp"
extern CProgress * g_lpProgress;

#endif
