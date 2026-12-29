/* JSRF Decompilation: JSRF/Player/Motion.hpp
An animation of a model (a motion); KeyframeAnimation.cpp poses and draws the mesh trees of CModel with it.
*/

#ifndef MOTION_HPP
#define MOTION_HPP

#include <xtl.h>

// 0x10000 is a full turn
struct AngleTriple {
	short x;
	short y;
	short z;
};

// By frame
struct KeyArrays {
	D3DVECTOR *   translation; // 0x00
	AngleTriple * rotation;    // 0x04
	D3DVECTOR *   scale;       // 0x08
};

// The keys of one bone
struct BoneKeys {
	DWORD     channels; // 0x00, eANIMCHANNEL, the arrays that are there
	KeyArrays arrays;   // 0x04
};

// A motion, the keys of every bone
struct Motion {
	BYTE          channels; // 0x00, eANIMCHANNEL, those of all bones
	BYTE          bones;    // 0x01
	short         frames;   // 0x02
	BoneKeys * keys;    // 0x04, by bone; the arrays lie behind them
};

#endif
