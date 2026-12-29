/* JSRF Decompilation: JSRF/Files/PlayerFileLoaders.hpp
What the file manager keeps of a player's files, and the steps of their reads.
*/

#ifndef PLAYERFILELOADERS_HPP
#define PLAYERFILELOADERS_HPP

#include "FileManager.hpp"
#include "../Mission/CPaintModel.hpp" // CLayeredModel
#include "../Mission/RacePathManager.hpp" // CShadowModel
#include "PlayerFile.hpp"

// The steps of readPlayer, in nextCurrentCharReadSwitch.
enum eREADPLAYERPROGRESS {
	eREADPLAYERPROGRESS_CHECKSHAREDANIMS = 0,
	eREADPLAYERPROGRESS_READSHAREDANIMS = 1,
	eREADPLAYERPROGRESS_PARSESHAREDANIMS = 2,
	eREADPLAYERPROGRESS_READBIN = 3,
	eREADPLAYERPROGRESS_PARSEBIN = 4,
	eREADPLAYERPROGRESS_READDAT = 5,
	eREADPLAYERPROGRESS_PARSEDAT = 6,
	eREADPLAYERPROGRESS_ADDTOLINKEDLIST = 7,
	eREADPLAYERPROGRESS_READPCMN = 8,
	eREADPLAYERPROGRESS_PARSEPCMN = 9,
	eREADPLAYERPROGRESS_READPV = 10,
	eREADPLAYERPROGRESS_PARSEPV = 11,
	eREADPLAYERPROGRESS_DONE = 12
};

// The steps of the read of the current player, in nextCurrentCharReadSwitch.
enum eREADCURRENTPLAYERPROGRESS {
	eREADCURRENTPLAYERPROGRESS_CHECKSHAREDANIMS = 0, // looks for the animations of the size class, makes a record for them if none has them
	eREADCURRENTPLAYERPROGRESS_READSHAREDANIMS = 1,  // begins the read of the animations
	eREADCURRENTPLAYERPROGRESS_PARSESHAREDANIMS = 2, // takes them in and links them
	eREADCURRENTPLAYERPROGRESS_READBIN = 3,          // begins the read of the player's .bin
	eREADCURRENTPLAYERPROGRESS_PARSEBIN = 4,         // takes it in
	eREADCURRENTPLAYERPROGRESS_READDAT = 5,          // begins the read of the player's .dat
	eREADCURRENTPLAYERPROGRESS_PARSEDAT = 6,         // takes it in and frees it
	eREADCURRENTPLAYERPROGRESS_READPCMN = 7,         // counts a user of the common sounds, or begins their read
	eREADCURRENTPLAYERPROGRESS_PARSEPCMN = 8,        // takes them in
	eREADCURRENTPLAYERPROGRESS_READPV = 9,           // counts a user of the player's own sounds, or begins their read
	eREADCURRENTPLAYERPROGRESS_PARSEPV = 10,         // takes them in
	eREADCURRENTPLAYERPROGRESS_ADDTOLINKEDLIST = 11, // links the player and goes to the next slot
	eREADCURRENTPLAYERPROGRESS_NEXTSLOT = 12,        // finds the next slot whose player is not loaded; initCurrentPlayer starts here
	eREADCURRENTPLAYERPROGRESS_FINISHED = 13         // the read is over
};

// The animations that the players of one size class share
struct LoadedSharedAnims {
	UINT                id;                // 0x00, the size class: an index in animationsNames
	int                 refCount;          // 0x04
	FileSection *       buf;               // 0x08, D:\Media\Player\<size>.bin
	Motion *            motions[0x149];   // 0x0C, relocated entries of the second section
	PlayerStatsBlock *  stats;             // 0x530, first section
	PlayerTables *      tables;            // 0x534, fourth section
	CameraAnim *        cameraMotions[4]; // 0x538, third section
	LoadedSharedAnims ** ptrToNextOfPrev;  // 0x548
	LoadedSharedAnims *  next;             // 0x54C
};

// A loaded player: what is in the player's .bin and .dat
struct LoadedCharacter {
	UINT                 current;          // 0x00, set for the players of the slots (freed when not requested)
	UINT                 requested;        // 0x04, set by the initializer of a player
	UINT                 charId;           // 0x08
	BOOL                 hasAnims;         // 0x0C, holds a reference to the shared animations
	UINT                 animsId;          // 0x10, LoadedSharedAnims::id
	BOOL                 hasCommonSounds;  // 0x14, counted in FileManager::commonSoundUsers
	BOOL                 hasPlayerSounds;  // 0x18, counted in FileManager::playerSoundUsers[charId]
	UINT                 pvFileId;         // 0x1C
	DWORD                ribbonTextureKeys[1]; // 0x20
	DWORD                textureKeys[10];  // 0x24
	UINT                 textureCount;     // 0x4C
	UINT *               partTextures[13];       // 0x50, copies of the first .dat section
	CLayeredModel *       models[13];                // 0x84, built from the second .dat section
	UINT *               gizaPartTextures[1];  // 0xB8
	CGizaModel *         gizaModels[1];                      // 0xBC
	UINT *               shadowPartTextures[1]; // 0xC0
	CShadowModel *       shadowModels[1];            // 0xC4
	UINT *               clothPartTextures[10];  // 0xC8
	CLayeredModel *       clothModels[10];                 // 0xF0
	FileSection *        binBuf;           // 0x118, D:\Media\Player\<name>.bin
	Motion *             binMotions[0x149]; // 0x11C, relocated entries of the second .bin section
	PlayerStatsBlock *   binStats;        // 0x640
	PlayerTables *       binTables;       // 0x644
	CameraAnim *         binCameraMotions[4]; // 0x648
	LoadedCharacter **   ptrToNextOfPrev;  // 0x658
	LoadedCharacter *    next;             // 0x65C
};

#endif
