/* JSRF Decompilation: JSRF/Effect/CEffectManager.hpp
The effects of the game (eACTID_EFFECTMANAGER, vtable 0x001CB000). The children are the particle systems; the
handle of an effect is the number of its first system, and linkedHandle leads to the others.
*/
#ifndef CEFFECTMANAGER_HPP
#define CEFFECTMANAGER_HPP

#include "../Event/Action.hpp"

struct ParticleParams;

// The effect files that the code asks for, by their names in g_effectPaths. 0 to 5 are chosen by the mission,
// 7 to 24 belong to the enemies.
enum eEFFECTFILE {
	eEFFECTFILE_PLY = 6, // of the players, read with each of the first six
	eEFFECTFILE_00  = 25 // what the file 5 has in its place
};

// The rows of g_effectKinds, by what makes them
enum eEFFECT {
	eEFFECT_GRINDSPARKS      = 0x00,
	eEFFECT_LANDING          = 0x01,
	eEFFECT_FEET             = 0x02,
	eEFFECT_GRINDBRAKE       = 0x03,
	eEFFECT_WIND             = 0x04, // round the player, by the way it turns
	eEFFECT_WIND2            = 0x05,
	eEFFECT_BOOST            = 0x06, // only with the bit 0x80 of the mission's flags
	eEFFECT_SKATERIBBON      = 0x07, // made as WALLRIDERIBBON
	eEFFECT_SKATETRAIL       = 0x08,
	eEFFECT_WALLRIDERIBBON   = 0x09,
	eEFFECT_SPRAYTAG         = 0x0A,
	eEFFECT_SPRAYAIR         = 0x0B,
	eEFFECT_PAINTMARK        = 0x0C,
	eEFFECT_AIRTRICK         = 0x0D,
	eEFFECT_RAMHIT           = 0x0E, // this to SHOTHITPLAYER by eHITEFFECT
	eEFFECT_SLAMHIT          = 0x0F,
	eEFFECT_FIREHIT          = 0x10,
	eEFFECT_BARRICADEHIT     = 0x11,
	eEFFECT_SHOTHITPLAYER    = 0x12,
	eEFFECT_STAMINACAN       = 0x13,
	eEFFECT_BLAST            = 0x14,
	eEFFECT_INVINCIBILITY    = 0x15,
	eEFFECT_PICKUP           = 0x16,
	eEFFECT_HEADWIND         = 0x17,
	eEFFECT_SPLASH           = 0x18,
	eEFFECT_WATERTRAIL       = 0x19, // in water of the attribute 0
	eEFFECT_WATERTRAIL2      = 0x1A, // of the attribute 1
	eEFFECT_SKATETRAIL2      = 0x1B, // the last wall ridden had the attribute 2
	eEFFECT_GRAFFITISTOP     = 0x1C,
	eEFFECT_MUZZLEFLASH      = 0x1D,
	eEFFECT_SHOTHIT          = 0x1F, // the stage
	eEFFECT_SMALLEXPLOSION   = 0x20,
	eEFFECT_LARGEEXPLOSION   = 0x21,
	eEFFECT_SMALLEXPLOSION2  = 0x22,
	eEFFECT_LARGEEXPLOSION2  = 0x23,
	eEFFECT_KNOCKEDENEMY     = 0x24,
	eEFFECT_BEATENENEMY      = 0x26,
	eEFFECT_KNOCKEDARMOUR    = 0x27, // CArmed and the two in costume
	eEFFECT_HAYASHISHOT      = 0x28,
	eEFFECT_HAYASHISHOTBACK  = 0x29,
	eEFFECT_TANKSHELL        = 0x2A,
	eEFFECT_TANKSTOP         = 0x2B, // at four points when its two tags are done
	eEFFECT_TANK             = 0x2C,
	eEFFECT_HELISHOT         = 0x2D,
	eEFFECT_HELISHOT2        = 0x2E,
	eEFFECT_HELIEXPLOSION    = 0x2F,
	eEFFECT_HARRIERHOVER     = 0x30,
	eEFFECT_HARRIERFLY       = 0x31,
	eEFFECT_HARRIEREXPLOSION = 0x32,
	eEFFECT_TRAINTAG         = 0x34, // where a tag of the train was
	eEFFECT_CARSCRAPE        = 0x35,
	eEFFECT_BENZSTOP         = 0x36,
	eEFFECT_PATCAREXPLOSION  = 0x37,
	eEFFECT_BENZEXPLOSION    = 0x38,
	eEFFECT_ROBOSTEP         = 0x3A,
	eEFFECT_ROBOFOOT         = 0x3B,
	eEFFECT_ROBOTOP          = 0x3C,
	eEFFECT_ROBOBOMBS        = 0x3D,
	eEFFECT_ROBOCHARGE       = 0x3E,
	eEFFECT_ROBOCHARGECENTRE = 0x3F,
	eEFFECT_ROBOCHARGED      = 0x40,
	eEFFECT_ROBORING         = 0x41,
	eEFFECT_BARRICADE        = 0x44,
	eEFFECT_NOISETANKVANISH  = 0x45,
	eEFFECT_FLAMEJET         = 0x46,
	eEFFECT_FIREKAIJIN       = 0x47,
	eEFFECT_SPREADINGFIRE    = 0x48,
	eEFFECT_ARMKAIJIN        = 0x49,
	eEFFECT_ARMKAIJINHIT     = 0x4A,
	eEFFECT_TRAINSPARKS      = 0x4C,
	eEFFECT_TRAINSPARKS2     = 0x4D,
	eEFFECT_TRAINTRAIL       = 0x4E,
	eEFFECT_TRAINRIBBON      = 0x4F, // three at each part that lays a ribbon
	eEFFECT_TRAINRIBBON2     = 0x50,
	eEFFECT_TRAINRIBBON3     = 0x51,
	eEFFECT_TRAINSHOT        = 0x53,
	eEFFECT_AKUMUPUNCH       = 0x54,
	eEFFECT_AKUMUCHARGE      = 0x55, // of the homing trail
	eEFFECT_AKUMUTRAIL       = 0x56,
	eEFFECT_AKUMUHITONCE     = 0x57, // stays at the head
	eEFFECT_AKUMUHITTWICE    = 0x58,
	eEFFECT_CROWFLEES        = 0x5C,
	eEFFECT_PIGEONFLEES      = 0x5D,
	eEFFECT_WRECK            = 0x7B,
	eEFFECT_SMALLWRECK       = 0x7C,
	eEFFECT_WRECKPART        = 0x7D,
	eEFFECT_NOISETANKDONE    = 0x7E,
	eEFFECT_AKUMUHIT         = 0x7F,
	eEFFECT_TOWERFAR         = 0x80,
	eEFFECT_TOWERNEAR        = 0x81,
	eEFFECT_LASTSTAGE        = 0x82,
	eEFFECT_HOMINGTRAIL      = 0x83
};

struct CEffectManager : CActBase {
	int  effectFile;     // number of the effect file (0 to 5) that is loaded
	DWORD unused_0x48;
	int  waitingForFile;     // 1 until Exec0Default has found effectFile
	CEffectManager(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, int unused);
	virtual ~CEffectManager();
	virtual void Exec0Default();
	virtual void Exec0Event();
	virtual void Exec0FreezeCam();

	int  CreateEffect(int kind, D3DVECTOR * position, D3DVECTOR * direction);
	int  CreateEffectOn(eACTID id, int kind, D3DVECTOR * position, D3DVECTOR * direction);
	int  CreateEffectTurned(eACTID id, int kind, D3DVECTOR * position, int * angles);
	void SetPosition(int handle, D3DVECTOR * position);
	void SetDirection(int handle, D3DVECTOR * direction);
	void StopEmission(int handle);
	void DeleteEffect(int handle);
	void DeleteGroup(int group);
	void DeleteChildren();
	void SetEmissionStopped(int handle, int stopped);
	int  IsOver(int handle);
	void SetBlend(int handle, float factor);
	int  SystemSize(ParticleParams * settings);
	int  MakeSystem(int kind, CActBase * parent, ParticleParams * settings, ParticleParams * endSettings, D3DVECTOR * position, D3DVECTOR * direction);
	int  MakeEventSystem(ParticleParams * settings, D3DVECTOR * position, D3DVECTOR * direction);
};

#endif
