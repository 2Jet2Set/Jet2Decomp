/* JSRF Decompilation: JSRF/Files/CResourceManager.hpp
The resources a mission loads and frees (g_ResourceManager, CMission).
*/

#ifndef CRESOURCEMANAGER_HPP
#define CRESOURCEMANAGER_HPP

#include <xtl.h>
#include "Files.hpp"

// State flags of the save, to test or to set (CSaveData::CheckFlagConditions, WriteStateFlags)
struct StateFlagList {
	DWORD * flags;
	UINT    count;
};

struct Resource {
	eFILETYPE     resType;
	DWORD         dwResId;
	StateFlagList conditions; // the file is read when they hold
	StateFlagList writes;     // set when it is
	UINT          unused_0x18[2];
};

struct ResourceNode {
	eFILETYPE      resType;
	DWORD          dwResId;
	ResourceNode * lpNext;
	ResourceNode ** lpPrevious;
};

struct CResourceManager {
	ResourceNode* m_lpFront;
	ResourceNode** m_lpBack;

	CResourceManager();
	virtual ~CResourceManager();

	void RegisterResource(eFILETYPE resType, DWORD dwResId);
	void FreeResource(eFILETYPE resType, DWORD dwResId);
	void FreeUnusedResources(Resource* lpResources, UINT count);
	void FreeAllResources();
	void FreeOtherCharacters(UINT * keepIds, UINT idCount);
};

extern CResourceManager g_ResourceManager;

#endif
