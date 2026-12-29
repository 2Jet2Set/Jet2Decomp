/* JSRF Decompilation: JSRF/Player/PlayerSkateFrame.cpp
The frame of the skating state.
*/

#include "PlayerStateTables.hpp"

// Address: 0x000A1BE0
// Status: matching
void CPlayer::UpdateSkateFrame() {
	UpdateSkate();
	AddGroundStageQuery();
	UpdateTalkTrigger(1);
	QueueTagLookup();
	PlaceBackTag();
	SetupSphereQuery();
	QueueCylinder();
}
