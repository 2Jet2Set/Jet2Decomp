/* JSRF Decompilation: JSRF/Mission/CTalkEvent.hpp
Types of the object at 0x0006CEE0-0x0006DA7F: CTalkEvent, the action that plays a talk event file
(eFILETYPE 8): its text lines, voices and camera.
*/

#ifndef CTALKEVENT_HPP
#define CTALKEVENT_HPP

#include "../Event/Action.hpp"
#include "../Player/CPlayer.hpp" // CPlayer, CameraBlock
#include "../Effect/CLensFlare.hpp" // CollisionQuery
#include "../../MUSASHI/MMatrix.hpp"
#include "../Files/TalkEventFiles.hpp"

#include "../Event/PlayerCamera.hpp"


// Camera offsets of a talk event (0x28 bytes, table g_talkCameraSets)
struct TalkCameraSet {
	DWORD     unused_0x00[4];
	D3DVECTOR positionOffset;  // 0x10, added to the camera block position
	D3DVECTOR targetOffset;    // 0x1C, offset of the camera target
};

// The talk event (vtable 0x001CC5D0, 0x188 bytes)
struct CTalkEvent : CActBase {
	DWORD               unused_0x44;
	UINT                mappingIndex;   // getTalkEventMappingIndex of the event
	UINT                eventId;        // 0x4C, talk event file id
	DWORD               active;         // 0x50, 1
	int *               responses;      // 0x54, the mission's yes/no responses, passed to ShowMessageWithResponses
	int                 state;          // 0x58
	TalkEventNode *     file;           // 0x5C
	UINT                count;          // 0x60, lines
	char * *            lineStrings;    // 0x64, per line, from file->texts
	int                 line;           // 0x68
	int                 part;           // 0x6C, part of the line
	UINT *              lineCharacters; // 0x70, file->lineCharacters[0]
	int                 delay;          // 0x74, frames left of the part
	int                 startWait;      // 0x78, frames before the first line (30)
	int                 endWait;        // 0x7C, frames after the last line (30)
	CameraAnim *        anims[4];       // 0x80
	CameraBlock *   animInputs[4];  // 0x90
	D3DVECTOR           positionOffset; // 0xA0, camera position offset
	D3DVECTOR           targetOffset;   // 0xAC, offset of the camera target
	float               frame;          // 0xB8
	DWORD               unused_0xBC;      // 0xBC, cleared when the camera matrices are built
	int                 cameraSet;      // 0xC0, camera set, then matrix index
	int                 mode;           // 0xC4, -1: no camera
	float               frameCounts[4]; // 0xC8
	float               matrices[2][16]; // 0xD8
	int                 roll;           // 0x158, file->roll
	DWORD               pad_0x15C[4];
	BOOL                speakerStarted; // 0x16C, the speaker has talked (camera mode 0-1)
	BOOL                windowOpen[6];  // 0x170, per entry of g_talkWindows used

	CTalkEvent(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, UINT eventId, int mode, float * matrix, int * responses);
	virtual ~CTalkEvent();
	virtual void Exec0Default();
	virtual void Exec1Default();
	virtual void Exec0Event();  // inline, folded into 0x000AECC0
	virtual void Exec1Event();  // inline, folded into 0x000AEE80

	void LoadEventFile();
	BOOL AdvanceLine();
	void BuildCameraMatrices(float * matrix);
	void PlaceCamera(int matrixIndex);
};

// Talk text and voice functions (cdecl)
void __cdecl SetBarsTarget(int target);
void EndWindow(int window);
void TurnPage(int window);
int  GetWindowState(int window);
void ShowTextMessage(int window, int iconCharacter, UINT charDelay, char * str, int canSkip);
void ShowMessageWithResponses(int window, int iconCharacter, UINT charDelay, char * str, BOOL canSkip, int * responses);
void __fastcall vNormalized(D3DVECTOR * out, D3DVECTOR * v);

#endif
