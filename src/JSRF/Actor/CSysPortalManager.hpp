/* JSRF Decompilation: JSRF/Actor/CSysPortalManager.hpp
CSysPortalManager: the portals of a stage and the members tested against them.
*/

#ifndef CSYSPORTALMANAGER_HPP
#define CSYSPORTALMANAGER_HPP

#include <xtl.h>

struct CSysPortalManager {
	struct Portal *         portals;      // 0x04
	struct Portal * *       portalsTail;  // 0x08
	struct PortalMember *   members;      // 0x0C
	struct PortalMember * * membersTail;  // 0x10

	CSysPortalManager() : portals(NULL), portalsTail(&portals), members(NULL), membersTail(&members) { }

	virtual ~CSysPortalManager();

	struct Portal * AddPortal(struct RaceSectionSource * section, D3DVECTOR * destination);
	void freePortal(struct Portal * portal);
	struct PortalMember * AddMember();
	void TestMembers();
	void RemoveMember(void * memberToUnlink);
	// Doesn't use this: it is called on g_TeleporterManager and g_DeathWarpManager too
	void SetMemberLine(struct PortalMember * member, D3DVECTOR * previous, D3DVECTOR * position);
};

void ShowSaveLoadErr();
void ShowMessage(char * msg, int timeout, DWORD flags, int controllerThatCanDismiss);
void showReconnectControllerMessage();
void showReconnectNMessage(UINT controllerId);
void ShowProblemWithDisc();
void showCharacterJoinMessage(int character, int controller);
void showInsufficientMemory(int controller);
void showReconnectNAndStartAsActiveMessage(UINT controllerId);
void showReconnectNAndStartMessage(UINT controllerId);
void showUnableToLoadGraffiti(int controller);

extern CSysPortalManager g_PortalManager;

#endif
