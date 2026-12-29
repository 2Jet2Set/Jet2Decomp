/* JSRF Decompilation: JSRF/Files/CFileLoader.hpp
CFileLoader, the action that queues twelve files one after the other, and the functions that make it, stop it
and ask for it.
*/

#ifndef CFILELOADER_HPP
#define CFILELOADER_HPP

#include "../Event/Action.hpp"

// Queues the files of g_fileLoaderTypes and g_fileLoaderIds one after the other and deletes itself after the
// last, or when CancelFileLoader has been called.
struct CFileLoader : CActBase {
	UINT loadState; // 0 start the file, 1 wait for it, 2 next file
	UINT cancelRequested; // set by CancelFileLoader
	UINT fileIndex;

	CFileLoader(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag) : CActBase(lpParent, ActID, ActFlag) {
		this->loadState = 0;
		this->cancelRequested = 0;
		this->fileIndex = 0;
	}
	virtual ~CFileLoader();
	virtual void Exec0Default();
	virtual void Exec0Event()          { this->Exec0Default(); }
	virtual void Exec0CoveredPause()   { this->Exec0Default(); }
	virtual void Exec0FreezeCam()      { this->Exec0Default(); }
	virtual void Exec0UncoveredPause() { this->Exec0Default(); }
};

// Stops the loader, if there is one, before its next file
void CancelFileLoader();
BOOL IsFileLoaderNotAllocated();
void AllocFileLoader(CActBase * parent);

#endif
