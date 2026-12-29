/* JSRF Decompilation: JSRF/data_0020E524.cpp
Data only: tables used from several objects, between the data of two others.
*/
// Layout: stand-in (data in a file named by its address; which object defines it is not known)
#include "Player/PlayerGrind.hpp"


// Address: 0x0020E524
// Layout: stand-in (member functions of other signatures cast into the type of the table)
PlayerContactMethod g_halfpipeAirContactMethods[12] = {
	0,
	(PlayerContactMethod)&CPlayer::AirPlayerContact,
	(PlayerContactMethod)&CPlayer::AirEnemyContact,
	(PlayerContactMethod)&CPlayer::AirEnemyContact,
	(PlayerContactMethod)&CPlayer::AirMiscContact,
	(PlayerContactMethod)&CPlayer::AirBarricadeContact,
	(PlayerContactMethod)&CPlayer::AirExplosionContact,
	(PlayerContactMethod)&CPlayer::FireContact,
	(PlayerContactMethod)&CPlayer::AirGunContact,
	(PlayerContactMethod)&CPlayer::ResetBoost,
	(PlayerContactMethod)&CPlayer::AirRammedContact,
	(PlayerContactMethod)&CPlayer::AirMiscContact
};
