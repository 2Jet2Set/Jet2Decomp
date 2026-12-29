/* JSRF Decompilation: JSRF/data_002152C4.cpp
Data only: tables used from several objects, between the data of two others.
*/
// Layout: stand-in (data in a file named by its address; which object defines it is not known)
#include "Player/PlayerStateTables.hpp"


// Address: 0x002152C4
// Layout: stand-in (member functions of other signatures cast into the type of the table)
PlayerContactMethod g_wallrideContactMethods[12] = {
	0,
	(PlayerContactMethod)&CPlayer::AirPlayerContact,
	0,
	0,
	0,
	(PlayerContactMethod)&CPlayer::AirBarricadeContact,
	(PlayerContactMethod)&CPlayer::AirExplosionContact,
	0,
	0,
	(PlayerContactMethod)&CPlayer::ResetBoostToFlatSkate,
	(PlayerContactMethod)&CPlayer::AirRammedContact,
	(PlayerContactMethod)&CPlayer::AirMiscContact
};
