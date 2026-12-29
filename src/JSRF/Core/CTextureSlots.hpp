/* JSRF Decompilation: JSRF/Core/CTextureSlots.hpp
CTextureSlots, the textures by key.
*/

#ifndef CTEXTURESLOTS_HPP
#define CTEXTURESLOTS_HPP

#include <xtl.h>

// The keys that are not from a file
enum eTEXTUREKEY {
	eTEXTUREKEY_CHARACTERLIGHT = 0x100, // the textures of the light region the camera is in
	eTEXTUREKEY_STAGELIGHT,
	eTEXTUREKEY_MARK1,                 // the two pictures of the default marks
	eTEXTUREKEY_MARK2
};

// TextureKeyForKind, whose light a model takes
enum eTEXTUREKIND {
	eTEXTUREKIND_CHARACTER,
	eTEXTUREKIND_STAGE
};

// A key with the texture slot of CMGameGL that it holds
struct TextureSlot {
	UINT                     key;      // 0x00
	int                      refCount; // 0x04
	UINT                     slot;     // 0x08, index into slotUsed
	TextureSlot * * prev;     // 0x0C, the link that points to this node: a next, or the bucket
	TextureSlot *   next;     // 0x10, in the bucket
	TextureSlot *   freeNext; // 0x14
};
// The slots by key: the low byte of a key names its bucket; each key takes a node of the
// pool and one of 500 slots.
struct CTextureSlots {
	TextureSlot *   pool;             // 0x04, 0x400 nodes
	TextureSlot *   freeHead;         // 0x08
	TextureSlot *   freeTail;         // 0x0C
	int                      freeCount;        // 0x10
	TextureSlot *   buckets[256];     // 0x14
	TextureSlot * * bucketTails[256]; // 0x414, the last link of each bucket
	BOOL                     slotUsed[500];    // 0x814
	UINT                     characterLightIndex;       // the entry of characterLightHandles that key 0x100 stands for
	UINT                     stageLightIndex;           // the entry of stageLightHandles that key 0x101 stands for
	UINT                     characterLightHandles[10]; // keys of textures of the stage, chosen by the light region
	UINT                     stageLightHandles[10];
	UINT                     lastKey;          // 0x103C, the last that CreateRenderTargetKey made

	CTextureSlots();
	virtual ~CTextureSlots();
	void Link(TextureSlot * node, UINT key, UINT bucket);
	void Free(TextureSlot * node);

	void ReleaseTexture(UINT key);
	int getTexIndex(UINT key);
	void SetCharacterLightIndex(UINT index);
	void SetStageLightIndex(UINT index);
	UINT CreateRenderTargetKey(UINT size);
	UINT CreateBlankTextureKey(UINT size);
	UINT LoadFixedKeyTexture(int index, UINT texture);
	void SetCharacterLightHandle(UINT index, DWORD handle);
	void SetStageLightHandle(UINT index, DWORD handle);
	DWORD ParseTexture(void * texData);
	DWORD ParseTextureList(void * records);
	void ReleaseTextureList(DWORD handle);
};
extern CTextureSlots g_textureSlots;

#endif
