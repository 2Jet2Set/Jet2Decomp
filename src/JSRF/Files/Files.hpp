/* JSRF Decompilation: JSRF/Files/Files.hpp
The file manager's kinds of file and the calls that queue, load, fetch and free them
(FileTypeReaders).
*/

#ifndef FILES_HPP
#define FILES_HPP

#include <xtl.h>

// Identifiers for different kinds of files, used by file manager class to
// implement filetype-generic methods
enum eFILETYPE {
	eFILETYPE_MISSIONBIN,
	eFILETYPE_CURRENT_PLAYER,
	eFILETYPE_PLAYER,
	eFILETYPE_STAGE1,
	eFILETYPE_STAGE2,
	eFILETYPE_ENEMY,
	eFILETYPE_STAGEOBJ,
	eFILETYPE_CAROBJ,
	eFILETYPE_TALKEVENT,
	eFILETYPE_EVENT,
	eFILETYPE_SPRNORM,
	eFILETYPE_MISC,
	eFILETYPE_PEOPLE,
	eFILETYPE_CHARICON,
	eFILETYPE_EFFECT,
	eFILETYPE_MAP,
	eFILETYPE_CURRENT_CHARICON_MAYBE,
	eFILETYPE_MARKFONTORDEFAULT,
	eFILETYPE_GARAGE,
	eFILETYPE_MARK,
	eFILETYPE_TITLE,
	eFILETYPE_ENDING,
	eFILETYPE_LOGO,
	eFILETYPE_PROGRESS,
	eFILETYPE_MARKTEX,
	eFILETYPE_MARKPRESSORTEX,
	eFILETYPE_MARKDEFAULT,
	eFILETYPE_UNK_27,          // the five FileManager tables have 33 entries
	eFILETYPE_UNK_28,
	eFILETYPE_MISSIONDAT,      // 29
	eFILETYPE_CACHETABLEENTRY,
	eFILETYPE_CACHE,
	eFILETYPE_DMCACHE,
	eFILETYPE_NUM
};

// The files of eFILETYPE_ENEMY, in the order of their names (enemyFilenames)
enum eENEMY {
	eENEMY_KEIKAN,            // a policeman
	eENEMY_HAYASHI,           // Captain Hayashi
	eENEMY_PATCAR,            // a patrol car
	eENEMY_ZAKO,
	eENEMY_ARMED,             // an armed soldier
	eENEMY_KIGURUMI,          // a man in a costume
	eENEMY_HELI,
	eENEMY_HARRIER,
	eENEMY_TANK,
	eENEMY_BENZ,
	eENEMY_FIREKAIJIN,
	eENEMY_ARMKAIJIN,
	eENEMY_ROBO,
	eENEMY_TRAIN,
	eENEMY_UNUSED14,          // no file
	eENEMY_NOISETANK,
	eENEMY_SEARCHLIGHT,
	eENEMY_BARRICADE,
	eENEMY_EFFECT,
	eENEMY_AKUMU,
	eENEMY_LASTSTAGE,
	eENEMY_TOWER,
	eENEMY_SWITCH,
	eENEMY_MANIKIN,
};

void   initFileManager(struct CActRoot* parent);
BOOL   FileCheck(enum eFILETYPE fileType, UINT id);
BOOL   FileExists(char* path);
void   FileFree(enum eFILETYPE fileType, UINT id);
void * FileGet(enum eFILETYPE fileType, UINT id, UINT unknown3, UINT unknown4);
BOOL   FileQueue(enum eFILETYPE fileType, UINT id);
BOOL   IsReadPending();

#endif
