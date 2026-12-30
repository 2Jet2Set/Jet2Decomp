/* JSRF Decompilation: JSRF/Actor/PortalMember.hpp
PortalMember, a thing that can go through a portal: the way it went in this frame and where the portal leads.
The members of the teleporter and death warp managers have the same layout up to the links.
*/
#ifndef PORTALMEMBER_HPP
#define PORTALMEMBER_HPP

#include "../../MUSASHI/CollisionPlane.hpp"

struct PortalMember {
	CollisionSegment       line;        // 0x00
	PortalMember * *  prevNext;    // 0x30
	PortalMember *    next;        // 0x34
	BOOL                  crossed;     // 0x38
	D3DVECTOR             destination; // 0x3C, of the portal it went through
};

#endif
