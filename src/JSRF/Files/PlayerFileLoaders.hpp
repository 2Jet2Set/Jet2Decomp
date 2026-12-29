/* JSRF Decompilation: JSRF/Files/PlayerFileLoaders.hpp
Types of the object at 0x00031450-0x0003317F: the loaders for the player files
(the current players and one player) of FileManager.

FileManager (FileManager.hpp) declares the methods and members.
*/

#ifndef PLAYERFILELOADERS_HPP
#define PLAYERFILELOADERS_HPP

#include "FileManager.hpp"
#include "../Mission/CPaintModel.hpp" // CLayeredModel
#include "../Mission/RacePathManager.hpp" // CShadowModel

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

// The blocks of the first and the fourth section of an animations file
struct PlayerStatsBlock {
	BYTE pad_0x000[0xB40];
	UINT colliderParts;    // offset from the block, relocated to a pointer
};
struct PlayerTablesEntry {
	UINT offset; // 0x00, from the table, relocated to a pointer
	UINT pad_0x04[3];
};
struct PlayerTables {
	BYTE                      pad_0x000[0x904];
	PlayerTablesEntry entries[30];     // 0x904
	BYTE                      pad_0xAE4[0xAF0 - 0xAE4];
	UINT                      count;       // 0xAF0
};

// A player's animations (0x550 bytes),
// shared by the players of one size class; counted in references.
struct LoadedSharedAnims {
	UINT                id;                // 0x00, SharedAnimsId
	int                 refCount;          // 0x04
	void *              buf;               // 0x08, D:\Media\Player\<size>.bin
	void *              motions[0x149];   // 0x0C, relocated entries of the second section
	PlayerStatsBlock * stats;      // 0x530, first section
	PlayerTables * tables;         // 0x534, fourth section
	void *              cameraMotions[4]; // 0x538, third section
	LoadedSharedAnims ** ptrToNextOfPrev;  // 0x548
	LoadedSharedAnims *  next;             // 0x54C
};

// A loaded player (0x660 bytes): the
// contents of the player's .bin and .dat
struct LoadedCharacter {
	UINT                 current;          // 0x00, set for the players of the slots (freed when not requested)
	UINT                 requested;        // 0x04, set by the initializer of a player
	UINT                 charId;           // 0x08
	BOOL                 hasAnims;         // 0x0C, holds a reference to the shared animations
	UINT                 animsId;          // 0x10, SharedAnimsId
	BOOL                 hasCommonSounds;  // 0x14, counted in FileManager::commonSoundUsers
	BOOL                 hasPlayerSounds;  // 0x18, counted in FileManager::playerSoundUsers[charId]
	UINT                 pvFileId;         // 0x1C
	DWORD                textureKey;       // 0x20
	DWORD                textureKeys[10];  // 0x24
	UINT                 textureCount;     // 0x4C
	void *               partTextures[13];       // 0x50, copies of the first .dat section
	CLayeredModel *       models[13];                // 0x84, built from the second .dat section
	void *               gizaPartTextures;     // 0xB8
	CGizaModel *       gizaModel;                      // 0xBC
	void *               shadowPartTextures;   // 0xC0
	CShadowModel *       shadowModel;            // 0xC4
	void *               clothPartTextures[10];  // 0xC8
	CLayeredModel *       clothModels[10];                 // 0xF0
	void *               binBuf;           // 0x118, D:\Media\Player\<name>.bin
	void *               binMotions[0x149]; // 0x11C, relocated entries of the second .bin section
	void *               binStats;        // 0x640
	void *               binTables;       // 0x644
	void *               binCameraMotions[4]; // 0x648
	LoadedCharacter **   ptrToNextOfPrev;  // 0x658
	LoadedCharacter *    next;             // 0x65C
};

#endif
