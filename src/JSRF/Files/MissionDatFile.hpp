/* JSRF Decompilation: JSRF/Files/MissionDatFile.hpp
The mission data file (D:\Media\Mission\mssnCCNN.dat, eFILETYPE_MISSIONDAT): one record per tag of the mission.
FileManager keeps a copy of each record's head and draws the mesh behind it with a BatchDrawRecord.
*/

#ifndef MISSIONDATFILE_HPP
#define MISSIONDATFILE_HPP

#include "FileSection.hpp"

struct MissionDatRecordHead {
	int   index;         // 0x00, the tag's idInMssnDat, negative at the end of the list
	UINT  size;          // 0x04, bytes to the next record
	UINT  type;          // 0x08, index of the model in Tag::miscFiles
	DWORD unused_0x0C;
	float matrix[16];    // 0x10
};
struct MissionDatRecord : MissionDatRecordHead {
	FileSection mesh;    // 0x50, a section whose first entry is relocated (0x60)
};

#endif
