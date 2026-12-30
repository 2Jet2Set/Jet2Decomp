/* JSRF Decompilation: JSRF/Actor/TeleporterMember.hpp
TeleporterMember, a thing that can go through a teleporter: the way it went in this frame and the one behind
the teleporter, which the player skates by itself.
*/
#ifndef TELEPORTERMEMBER_HPP
#define TELEPORTERMEMBER_HPP

#include "../../MUSASHI/CollisionPlane.hpp"

struct TeleporterMember {
	CollisionSegment        line;       // 0x00
	TeleporterMember * * prevNext; // 0x30
	TeleporterMember * next;       // 0x34
	BOOL                   crossed;    // 0x38
	D3DVECTOR              start;      // 0x3C
	D3DVECTOR              end;        // 0x48
	D3DVECTOR              cameraPosition; // 0x54, of the player's camera after it

	TeleporterMember();
};

#endif
