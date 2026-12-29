/* JSRF Decompilation: JSRF/Actor/CSysTeleporterManager.hpp
CSysTeleporterManager: the teleporters of a stage and the members tested against them.
*/

#ifndef CSYSTELEPORTERMANAGER_HPP
#define CSYSTELEPORTERMANAGER_HPP

#include <xtl.h>

// A teleporter of a mission file: the four corners of the gate, then the way behind it
struct TeleporterSource {
	D3DVECTOR corners[4];   // 0x00
	D3DVECTOR start;        // 0x30
	D3DVECTOR end;          // 0x3C
	DWORD     unused_0x48[2];
	D3DVECTOR cameraPosition; // 0x50, of the player's camera after it
	DWORD     unused_0x5C;
};

struct Teleporter;
struct TeleporterMember;

struct CSysTeleporterManager {
	Teleporter *         teleporters;     // 0x04
	Teleporter * *       teleportersTail; // 0x08
	TeleporterMember *   members;         // 0x0C
	TeleporterMember * * membersTail;     // 0x10

	CSysTeleporterManager() : teleporters(NULL), teleportersTail(&teleporters), members(NULL), membersTail(&members) { }
	virtual ~CSysTeleporterManager();

	TeleporterMember * AddMember();
	void RemoveMember(TeleporterMember * member);
	void TestMembers();
	void freeTeleporter(Teleporter * teleporter);
	Teleporter * AddTeleporter(TeleporterSource * source);
	void SetMemberLine(TeleporterMember * member, D3DVECTOR * previous, D3DVECTOR * position);

};

#endif
