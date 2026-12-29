/* JSRF Decompilation: JSRF/Mission/CTalkEvent.hpp
CTalkEvent, the action that plays a talk event file: its lines, sound and camera.
*/

#ifndef CTALKEVENT_HPP
#define CTALKEVENT_HPP

#include "../Event/Action.hpp"
#include "../Player/CPlayer.hpp" // CPlayer, CameraBlock
#include "../Effect/CLensFlare.hpp" // CollisionQuery
#include "../../MUSASHI/MMatrix.hpp"
#include "../Files/TalkEventFiles.hpp"

#include "../Event/PlayerCamera.hpp"
#include "../Hud/MessageWindowCalls.hpp"
#include "../Menu/ScreenBars.hpp"

// Where the camera of a talk event stands and looks
struct TalkCameraSet {
	DWORD     unused_0x00[4];
	D3DVECTOR positionOffset;  // 0x10
	D3DVECTOR targetOffset;    // 0x1C
};

// vtable 0x001CC5D0
struct CTalkEvent : CActBase {
	enum {
		STATE_LOADS,
		STATE_LOADED,
		STATE_STOPS_SOUNDS,
		STATE_FIRST_SOUND,  // of the speaker
		STATE_TALKS
	};

	DWORD               unused_0x44;
	UINT                mappingIndex;   // from getTalkEventMappingIndex
	UINT                eventId;        // 0x4C, of the file
	DWORD               active;         // 0x50
	int *               responses;      // 0x54, CMission::yesNoResponses
	int                 state;          // 0x58
	TalkEventNode *     file;           // 0x5C
	UINT                count;          // 0x60, of the lines
	char * *            lineStrings;    // 0x64, by line, from file->texts
	int                 line;           // 0x68
	int                 part;           // 0x6C, of the line
	UINT *              lineCharacters; // 0x70, file->lineCharacters[0]
	int                 delay;          // 0x74, the frames left of the part
	int                 startWait;      // 0x78, the frames before the first line, 30
	int                 endWait;        // 0x7C, the frames after the last line, 30
	CameraAnim *        anims[4];       // 0x80
	CameraBlock *   animInputs[4];  // 0x90
	D3DVECTOR           positionOffset; // 0xA0
	D3DVECTOR           targetOffset;   // 0xAC
	float               frame;          // 0xB8
	DWORD               unused_0xBC;
	int                 cameraSet;      // 0xC0, the row in g_talkCameraSets and in matrices
	int                 mode;           // 0xC4, -1: no camera
	float               frameCounts[4]; // 0xC8
	D3DMATRIX           matrices[2]; // 0xD8
	int                 roll;           // 0x158, file->roll
	DWORD               unused_0x15C[4];
	BOOL                speakerStarted; // 0x16C, the speaker has talked
	BOOL                windowOpen[6];  // 0x170, by entry of g_talkWindows

	CTalkEvent(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, UINT eventId, int mode, D3DMATRIX * matrix, int * responses);
	virtual ~CTalkEvent();
	virtual void Exec0Default();
	virtual void Exec1Default();
	virtual void Exec0Event();
	virtual void Exec1Event();

	void LoadEventFile();
	BOOL AdvanceLine();
	void BuildCameraMatrices(D3DMATRIX * matrix);
	void PlaceCamera(int matrixIndex);
};

#endif
