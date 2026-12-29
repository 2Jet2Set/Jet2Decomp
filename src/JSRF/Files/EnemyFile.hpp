/* JSRF Decompilation: JSRF/Files/EnemyFile.hpp
The files of an enemy (D:\Media\Enemy\<name>.dat and .bin) and those of the people
(D:\Media\People), as FileGet returns them for eFILETYPE_ENEMY and eFILETYPE_PEOPLE: the
models of the .dat and the tables of the .bin. */

#ifndef ENEMYFILE_HPP
#define ENEMYFILE_HPP

#include <xtl.h>

struct CModel;
struct Motion;
struct CollisionTreeNode;
struct FileSection;

struct EnemyFile {
	CModel **     models;            // 0x00, the class of each follows the flags of the enemy (ParseEnemyDat)
	UINT          modelCount;        // 0x04
	UINT **       partTextures;      // 0x08, first section of the .bin, CModel::partTextures of each model
	UINT          partTexturesCount; // 0x0C
	DWORD *       textureKeys;       // 0x10, -1 for none
	UINT          textureCount;      // 0x14
	Motion **     animations;        // 0x18, second section of the .bin, relocated
	UINT          animationCount;    // 0x1C
	CollisionTreeNode ** collisions; // 0x20, third section of the .bin, relocated
	UINT          collisionCount;    // 0x24
	FileSection * file;              // 0x28, the .bin
	BOOL          present;           // 0x2C
};

// The models of a PeopleFile, which are the kinds of CPeople. The kinds without a name are people.
enum ePEOPLE {
	ePEOPLE_PIGEON       = 0x21,
	ePEOPLE_CROW,
	ePEOPLE_SHADOW       = 0x27, // of a person or a bird
	ePEOPLE_DOG1,
	ePEOPLE_DOG2,
	ePEOPLE_DOG3,
	ePEOPLE_DOG4,
	ePEOPLE_CAT1,
	ePEOPLE_CAT2,
	ePEOPLE_CAT3,
	ePEOPLE_CAT4,
	ePEOPLE_ANIMALSHADOW,        // of a dog or a cat
	ePEOPLE_COUNT
};

struct PeopleFile {
	CModel **     models;            // 0x00, the .dat sections
	UINT          modelCount;        // 0x04
	UINT **       partTextures;      // 0x08, first section of the .bin, CModel::partTextures of each model
	UINT          partTexturesCount; // 0x0C
	DWORD *       textureKeys;       // 0x10, -1 for none
	UINT          textureCount;      // 0x14
	Motion **     variantAnimations; // 0x18, second section of the .bin, relocated
	UINT          variantAnimationCount; // 0x1C
	Motion **     sharedAnimations;  // 0x20, third section of the .bin, relocated
	UINT          sharedAnimationCount; // 0x24
	FileSection * file;              // 0x28, the .bin
	BOOL          present;           // 0x2C
};

#endif
