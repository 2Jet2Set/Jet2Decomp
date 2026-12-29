/* JSRF Decompilation: JSRF/Event/CSunFlareSpawner.hpp
The child of an event's camera that makes the sun flare in the stages that have one (vtable 0x001CA7D8).
*/
#ifndef CSUNFLARESPAWNER_HPP
#define CSUNFLARESPAWNER_HPP

#include "Action.hpp"

struct CSunFlareSpawner : CActBase {
	CSunFlareSpawner(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, DWORD unused);
	virtual ~CSunFlareSpawner();
};

#endif
