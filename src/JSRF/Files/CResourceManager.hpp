/* JSRF Decompilation: JSRF/Files/CResourceManager.hpp
The resources a mission loads and frees (g_ResourceManager, CMission).
*/

#ifndef CRESOURCEMANAGER_HPP
#define CRESOURCEMANAGER_HPP

#include <xtl.h>
#include "Files.hpp"

union OffPtr {
	void * p;
	UINT   o;
};

struct OffCnt {
	OffPtr offset;
	UINT   count;
};

struct Resource {
	eFILETYPE resType;
	DWORD     dwResId;
	OffCnt    conditions;
	OffCnt    writes;
	UINT      unused_0x18[2];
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
