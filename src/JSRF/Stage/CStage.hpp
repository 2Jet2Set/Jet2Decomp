/* JSRF Decompilation: JSRF/Stage/CStage.hpp
CStage, the action of a loaded stage file: hands its collisions and grind paths to g_collisionManager and
draws it.
*/

#ifndef CSTAGE_HPP
#define CSTAGE_HPP

#include "../Event/Action.hpp"
#include "../Mission/RacePathManager.hpp" // StageBin


// vtable 0x001CCC98
struct CStage : CActBase {
	StageBin *      stageFile;
	CollisionsEntry collisions;
	GrindPathEntry  grindPaths;

	CStage(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, StageBin * stageBin);
	virtual ~CStage();
	virtual void Exec0Default();
	virtual void DrawListDefault(unsigned);
	virtual void DrawListEvent(unsigned);
	virtual void DrawListFreezeCam(unsigned);
	virtual void DrawListUncoveredPause(unsigned);
};

#endif
