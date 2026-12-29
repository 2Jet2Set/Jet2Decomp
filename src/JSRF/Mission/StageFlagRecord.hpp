/* JSRF Decompilation: JSRF/Mission/StageFlagRecord.hpp
StageFlagRecord, the flags of eFLAGLIST_RIDDLETAPE that belong to a stage. The pause screen and CPlacedEnemy
read them.
*/
#ifndef STAGEFLAGRECORD_HPP
#define STAGEFLAGRECORD_HPP

#include <xtl.h>

struct StageFlagRecord {
	DWORD presentFlag;  // the stage is on the city map
	DWORD enableFlag;  // the stage can be picked on the page of the stages
	DWORD tapeFlag;   // the stage's tape is found, -1 for a stage without one
	DWORD bit25Flag;
	DWORD bit30Flag;  // the first of five; the page of the stages shows them once the tape is found
};

#endif
