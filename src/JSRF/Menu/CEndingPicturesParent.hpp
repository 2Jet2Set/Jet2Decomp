/* JSRF Decompilation: JSRF/Menu/CEndingPicturesParent.hpp
CEndingPicturesParent, the parent of the ending pictures (CEndingPictures).
*/
#ifndef CENDINGPICTURESPARENT_HPP
#define CENDINGPICTURESPARENT_HPP

#include "../Event/Action.hpp"

// vtable 0x001CCB28
struct CEndingPicturesParent : CDrawBase {
	BYTE pad_0x98[0xB0 - 0x98];

	CEndingPicturesParent(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag);
	virtual ~CEndingPicturesParent();
	virtual void Exec0Default();
	virtual void DrawListDefault(unsigned);
};

#endif
