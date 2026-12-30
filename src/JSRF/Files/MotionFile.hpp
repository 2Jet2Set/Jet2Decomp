/* JSRF Decompilation: JSRF/Files/MotionFile.hpp
What the loaders and the models use of MotionFile.cpp: the relocation of what a
file holds (offsets into pointers), the materials of CMGameGL and the aligned blocks. */

#ifndef MOTIONFILE_HPP
#define MOTIONFILE_HPP

#include "FileSection.hpp"
#include "../Player/Motion.hpp"

struct ModelNode;
struct CameraAnim;

void __stdcall RelocateModel(FileSection * section, ModelNode * nodes);
void __stdcall RelocateMotion(Motion * motion);
void __stdcall RelocateCameraMotion(CameraAnim * anim);

extern UINT g_materialRefs[0x1000];

int __stdcall CreateMaterial(void * material);
void __stdcall ReleaseMaterial(UINT handle);

void * __stdcall AllocAligned16(UINT size);
void __stdcall FreeAligned16(void * block);
BOOL CheckSaveIntegrity();
BOOL IsMessageBoxAbsent();

#endif
