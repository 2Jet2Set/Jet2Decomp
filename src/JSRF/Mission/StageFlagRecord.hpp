/* The records of the table at 0x0021C270, which the 0x1167 object (PauseScreen) and the state machines of
CPlacedEnemy and PlacedEnemyAnimations read. */
#ifndef STAGEFLAGRECORD_HPP
#define STAGEFLAGRECORD_HPP

#include <xtl.h>

// Record of the table at 0x0021C270 (23 records, 0x14 bytes): the flags of a stage
// in eFLAGLIST_RIDDLETAPE, read by the constructor of CPauseScreen and FillStageItems
struct StageFlagRecord {
	DWORD presentFlag;  // flag tested by the constructor
	DWORD enableFlag;  // flag that enables the item
	DWORD tapeFlag;   // flag for bit 31 of the value, or -1
	DWORD bit25Flag;  // flag for bit 25
	DWORD bit30Flag;  // first of five flags for bits 30-26
};

#endif
