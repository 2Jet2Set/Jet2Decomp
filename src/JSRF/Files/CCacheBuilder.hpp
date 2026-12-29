/* JSRF Decompilation: JSRF/Files/CCacheBuilder.hpp
CCacheBuilder, the action that copies the files named by Cache00.tbl to Cache08.tbl to the Z: drive, one file
a step, and leaves a marker file for each table it has finished.
*/

#ifndef CCACHEBUILDER_HPP
#define CCACHEBUILDER_HPP

#include "../Event/Action.hpp"
#include <xtl.h>

// A cache table file: a count and the offset of
// the list of path offsets, both relocated by FileManager::readCacheTable
struct SCacheTable {
	UINT     count;
	char * * paths;
};

enum eCACHESTATE {
	eCACHESTATE_PICKTABLE,
	eCACHESTATE_PICKFILE,
	eCACHESTATE_QUEUEFILE,
	eCACHESTATE_WAITFORFILE,
	eCACHESTATE_FILEDONE,
	eCACHESTATE_TABLEDONE,
	eCACHESTATE_QUEUETABLE,
	eCACHESTATE_READTABLE
};

// The cache builder (vtable 0x001C4D58). It works on one cache table at a time (currentTable; -1 for none, 9
// for the last, whose marker file has no number). It queues each file whose done bit is clear, which makes
// the file manager copy it, and writes the marker file when all bits are set.
struct CCacheBuilder : CActBase {
	BOOL         active;         // 0x44, set by activateCacheBuilder
	int          currentTable;   // 0x48, the table being worked on
	UINT         nextTable;      // 0x4C, the table to start with
	UINT         pathIndex;       // 0x50, the path being worked on
	UINT         state;          // 0x54, eCACHESTATE
	DWORD        done[9 * 8];    // 0x58, one bit per path, eight words per table
	char * *     cacheTablePaths; // 0x178
	UINT         pathCnt;        // 0x17C

	CCacheBuilder(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag);
	virtual ~CCacheBuilder();
	virtual void Exec0Default();
	virtual void Exec0Event()          { this->Exec0Default(); }
	virtual void Exec0CoveredPause()   { this->Exec0Default(); }
	virtual void Exec0FreezeCam()      { this->Exec0Default(); }
	virtual void Exec0UncoveredPause() { this->Exec0Default(); }

	void SetDoneBit(UINT pathIndex, int value);
	BOOL IsTableDone();
	BOOL cacheTablePathExists(UINT index);
	BOOL writeCacheCheckpoint();
	BOOL checkCacheCheckpoint(UINT checkpointId);
};

void StartBuildCacheIfNeeded(struct CActSequence * lpSeq);
void activateCacheBuilder(UINT table);
void deactivateCacheBuilder();

#endif
