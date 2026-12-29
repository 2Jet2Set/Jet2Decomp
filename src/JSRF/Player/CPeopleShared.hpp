/* JSRF Decompilation: JSRF/Player/CPeopleShared.hpp
CPeopleShared (vtable 0x001CDDA0), the class of g_peopleShared: where the players are and which way they face.
*/

#ifndef CPEOPLESHARED_HPP
#define CPEOPLESHARED_HPP

#include "CPlayer.hpp" // CPlayer
#include "../../MUSASHI/MMatrix.hpp"

#include "../Effect/LightStack.hpp"
#include "../Actor/CMissionObject.hpp" // Angles

struct CModel;
struct Motion;

struct CPeopleShared {
	virtual ~CPeopleShared();
	UINT             count;         // 0x04, the players found
	D3DVECTOR        positions[4];  // 0x08
	float            speeds[4];     // 0x38
	Angles           angles[4];     // 0x48
	float            directions[4][4]; // 0x78, the angles as vectors
	int              shadowAngle;   // 0xB8, where the shadows of the people fall
	FRNG             random;        // 0xBC, starts at 0x7B
	CModel **        models;        // 0xC0, of the people's file
	Motion **        variantAnimations; // 0xC4
	Motion **        sharedAnimations;  // 0xC8

	CPeopleShared();
	void CopyPlayers();
	void SetShadowAngle();                                      // from the light at g_lightStack.currentPart
};

#endif
