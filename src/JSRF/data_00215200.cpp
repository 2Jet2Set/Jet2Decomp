/* JSRF Decompilation: JSRF/data_00215200.cpp
Data only: tables used from several objects, between the data of two others.
*/
// Layout: stand-in (data in a file named by its address; which object defines it is not known)
#include "Player/PlayerStateTables.hpp"


// Address: 0x00215200
// Layout: stand-in (member functions of other signatures cast into the type of the table)
PlayerContactMethod g_skateContactMethods[12] = {
	0,
	(PlayerContactMethod)&CPlayer::GroundPlayerContact,
	(PlayerContactMethod)&CPlayer::GroundEnemyContact,
	(PlayerContactMethod)&CPlayer::GroundEnemyContact,
	(PlayerContactMethod)&CPlayer::MiscContact,
	(PlayerContactMethod)&CPlayer::BarricadeContact,
	(PlayerContactMethod)&CPlayer::ExplosionContact,
	(PlayerContactMethod)&CPlayer::FireContact,
	(PlayerContactMethod)&CPlayer::GunContact,
	(PlayerContactMethod)&CPlayer::ResetBoostToFlatSkate,
	(PlayerContactMethod)&CPlayer::GroundRammedContact,
	(PlayerContactMethod)&CPlayer::MiscContact
};
