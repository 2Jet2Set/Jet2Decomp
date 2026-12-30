/* JSRF Decompilation: JSRF/Core/CTextureSlots.cpp
CTextureSlots finds, loads and frees textures by key.
*/

#include <string.h>
#include "../Stage/CPointRegistry.hpp"
#include "CTextureSlots.hpp"
#include "../../MUSASHI/CMGameGL.hpp"
#include "../../MUSASHI/MGameGL.hpp"

// Address: 0x0006E000
// Status: matching
CTextureSlots::CTextureSlots() {
	TextureSlot * pool = new TextureSlot[0x400];
	this->pool = pool;
	for (int i = 0; i < 0x400; i++) {
		pool[i].freeNext = &pool[i + 1];
	}
	this->freeHead = pool;
	this->freeTail = &pool[0x3FF];
	this->freeTail->freeNext = NULL;
	this->freeCount = 0x400;
	for (int j = 0; j < 256; j++) {
		this->buckets[j] = NULL;
		this->bucketTails[j] = &this->buckets[j];
	}
	for (int m = 0; m < 500; m++) {
		this->slotUsed[m] = FALSE;
	}
	this->characterLightIndex = 0;
	this->stageLightIndex = 0;
	for (int k = 0; k < 10; k++) {
		this->characterLightHandles[k] = 0xFFFFFFFF;
		this->stageLightHandles[k] = 0xFFFFFFFF;
	}
	this->lastKey = 0x10000;
}

// Address: 0x0006E0B0
// Status: matching
void CTextureSlots::SetCharacterLightHandle(UINT index, DWORD handle) {
	if (index < 10) {
		this->characterLightHandles[index] = handle;
	}
}

// Address: 0x0006E0D0
// Status: matching
void CTextureSlots::SetStageLightHandle(UINT index, DWORD handle) {
	if (index < 10) {
		this->stageLightHandles[index] = handle;
	}
}

// Address: 0x0006E0F0
// Status: matching
void CTextureSlots::SetCharacterLightIndex(UINT index) {
	if (index < 10) {
		this->characterLightIndex = index;
	}
}

// Address: 0x0006E110
// Status: matching
void CTextureSlots::SetStageLightIndex(UINT index) {
	if (index < 10) {
		this->stageLightIndex = index;
	}
}

// Address: 0x0006E130
// Status: matching
// The slot of a key, -1 if it has none. 0x100 and 0x101 stand for the current entries of
// characterLightHandles and stageLightHandles.
int CTextureSlots::getTexIndex(UINT key) {
	switch (key) {
	case eTEXTUREKEY_CHARACTERLIGHT:
		key = this->characterLightHandles[this->characterLightIndex];
		break;
	case eTEXTUREKEY_STAGELIGHT:
		key = this->stageLightHandles[this->stageLightIndex];
		break;
	}
	for (TextureSlot * node = this->buckets[key & 0xFF]; node != NULL; node = node->next) {
		if (node->key == key) {
			return node->slot;
		}
	}
	return -1;
}

// Address: 0x0006E190
// Status: matching
// CTextureSlots::`scalar_deleting_destructor', generated with the global.

// A texture as the files hold it; the data follow
struct TextureRecord {
	UINT        key;
	DWORD       unused_0x04[3];
	TextureDesc desc;   // 0x10
};

// Address: 0x0006E1C0
// Status: matching
// Takes a reference to the texture of a TextureRecord, and loads the texture if its key is new. Returns the key.
DWORD CTextureSlots::ParseTexture(void * texData) {
	TextureRecord * record = (TextureRecord *)texData;
	UINT key = record->key;
	UINT bucket = key & 0xFF;
	TextureDesc * header = &record->desc;
	TextureSlot * node;
	for (node = this->buckets[bucket]; node != NULL; node = node->next) {
		if (node->key == key) {
			node->refCount++;
			return key;
		}
	}
	node = this->freeHead;
	if (node != NULL) {
		this->freeHead = node->freeNext;
		if (this->freeHead == NULL) {
			this->freeTail = NULL;
		}
		this->freeCount--;
		this->Link(node, key, bucket);
		TextureDesc desc = *header;
		desc.data = header + 1;
		desc.flags |= eTEXTURE_DEVICELAYOUT;
		if ((desc.flags & eTEXTURE_LEVELS) && desc.levels > 0) {
			for (UINT level = desc.levels - 1; level > 0; level--) {
				if ((desc.dimensions >> level) >= 4) {
					desc.levels = level + 1;
					break;
				}
			}
		}
		UINT slot;
		for (slot = 0; slot < 500; slot++) {
			if (!this->slotUsed[slot]) {
				break;
			}
		}
		if (slot < 500) {
			this->slotUsed[slot] = TRUE;
			g_pMGameGLInterface->LoadTexture(slot, &desc);
		}
		node->slot = slot; // a defect: 500 if no slot is free, and ReleaseTexture frees slot 500
	}
	return key;
}

// Address: 0x0006E360
// Status: matching
// A new key (0x10000 to 0x100FF) with a render target of size by size pixels.
UINT CTextureSlots::CreateRenderTargetKey(UINT size) {
	TextureSlot * node;
	UINT key;
	for (;;) {
		key = (this->lastKey + 1) & 0x100FF;
		this->lastKey = key;
		for (node = this->buckets[key & 0xFF]; node != NULL; node = node->next) {
			if (node->key == key) {
				break;
			}
		}
		if (node == NULL) {
			break;
		}
	}
	UINT bucket = key & 0xFF;
	if (this->freeHead != NULL) {
		node = this->freeHead;
		this->freeHead = node->freeNext;
		if (this->freeHead == NULL) {
			this->freeTail = NULL;
		}
		this->freeCount--;
		this->Link(node, key, bucket);
		TextureDesc desc;
		desc.dimensions = size;
		desc.data = NULL;
		desc.flags = eTEXTURE_LINEAR | eTEXTURE_RENDERTARGET | eTEXTUREFORMAT_R5G6B5;
		desc.levels = 0;
		UINT slot;
		for (slot = 0; slot < 500; slot++) {
			if (!this->slotUsed[slot]) {
				break;
			}
		}
		if (slot < 500) {
			this->slotUsed[slot] = TRUE;
			g_pMGameGLInterface->LoadTexture(slot, &desc);
		}
		node->slot = slot;
	}
	return key;
}

// Address: 0x0006E4E0
// Status: matching
// As CreateRenderTargetKey, but with the flags 0x20806.
UINT CTextureSlots::CreateBlankTextureKey(UINT size) {
	TextureSlot * node;
	UINT key;
	for (;;) {
		key = (this->lastKey + 1) & 0x100FF;
		this->lastKey = key;
		for (node = this->buckets[key & 0xFF]; node != NULL; node = node->next) {
			if (node->key == key) {
				break;
			}
		}
		if (node == NULL) {
			break;
		}
	}
	UINT bucket = key & 0xFF;
	if (this->freeHead != NULL) {
		node = this->freeHead;
		this->freeHead = node->freeNext;
		if (this->freeHead == NULL) {
			this->freeTail = NULL;
		}
		this->freeCount--;
		this->Link(node, key, bucket);
		TextureDesc desc;
		desc.dimensions = size;
		desc.data = NULL;
		desc.flags = eTEXTURE_LINEAR | eTEXTURE_EMPTY | eTEXTUREFORMAT_A8R8G8B8;
		desc.levels = 0;
		UINT slot;
		for (slot = 0; slot < 500; slot++) {
			if (!this->slotUsed[slot]) {
				break;
			}
		}
		if (slot < 500) {
			this->slotUsed[slot] = TRUE;
			g_pMGameGLInterface->LoadTexture(slot, &desc);
		}
		node->slot = slot;
	}
	return key;
}

// Address: 0x0020CC40
// The keys of the two pictures of the default marks
static UINT g_fixedTextureKeys[2] = { eTEXTUREKEY_MARK1, eTEXTUREKEY_MARK2 };

// Address: 0x0018AF50
// Status: matching
// Symbol: _$E1
// Address: 0x0018CAF0
// Status: matching
// Symbol: _$E2
// Address: 0x00252790
CTextureSlots g_textureSlots;

// Address: 0x0006E660
// Status: matching
// Loads the pixels at texture under key 0x102 or 0x103 (index 0 or 1). Returns the key.
UINT CTextureSlots::LoadFixedKeyTexture(int index, UINT texture) {
	UINT key = g_fixedTextureKeys[index];
	UINT bucket = key & 0xFF;
	TextureSlot * node;
	for (node = this->buckets[bucket]; node != NULL; node = node->next) {
		if (node->key == key) {
			goto load;
		}
	}
	node = NULL; // it is NULL already, but without the line the function compiles differently
	if (this->freeHead != NULL) {
		node = this->freeHead;
		this->freeHead = this->freeHead->freeNext; // node->freeNext compiles differently here
		if (this->freeHead == NULL) {
			this->freeTail = NULL;
		}
		this->freeCount--;
		this->Link(node, key, bucket);
		UINT slot;
		for (slot = 0; slot < 500; slot++) {
			if (!this->slotUsed[slot]) {
				break;
			}
		}
		if (slot < 500) {
			node->slot = slot;
			this->slotUsed[slot] = TRUE;
		}
	}
load:
	TextureDesc desc;
	desc.data = (void *)texture;
	desc.dimensions = 0x400;
	desc.flags = eTEXTURE_DEVICELAYOUT | eTEXTURE_DXT2 | eTEXTUREFORMAT_A8R8G8B8;
	desc.levels = 0;
	g_pMGameGLInterface->LoadTexture(node->slot, &desc); // a defect: node is NULL if no node was free
	return key;
}

// Address: 0x0006E7B0
// Status: matching
// Drops a reference to a key; the last one frees its node and slot.
void CTextureSlots::ReleaseTexture(UINT key) {
	for (TextureSlot * node = this->buckets[key & 0xFF]; node != NULL; node = node->next) {
		if (node->key == key) {
			if (--node->refCount <= 0) {
				*node->prev = node->next;
				if (node->next != NULL) {
					node->next->prev = node->prev;
				} else {
					this->bucketTails[key & 0xFF] = node->prev;
				}
				this->Free(node);
				this->slotUsed[node->slot] = FALSE;
				g_pMGameGLInterface->FreeTextures(node->slot);
			}
			this->freeCount++; // a defect: also while references remain; nothing reads the count
			return;
		}
	}
}

// Address: 0x0006E860
// Status: matching
// Takes the textures of a list: a size and a TextureRecord each, up to a size of 0. Returns a block of
// their keys, the count first.
DWORD CTextureSlots::ParseTextureList(void * records) {
	UINT keys[100]; // a defect: the length of the list is not checked
	UINT count = 0;
	DWORD * record = (DWORD *)records;
	DWORD size = *record;
	while (size != 0) {
		record++;
		keys[count] = ParseTexture(record);
		record = (DWORD *)((BYTE *)record + size);
		size = *record;
		count++;
	}
	UINT * block = new UINT[count + 1];
	block[0] = count;
	for (UINT i = 0; i < count; i++) {
		block[i + 1] = keys[i];
	}
	return (DWORD)block;
}

// Address: 0x0006E8D0
// Status: matching
// Releases the textures of a block of ParseTextureList and frees it.
void CTextureSlots::ReleaseTextureList(DWORD handle) {
	UINT * block = (UINT *)handle;
	for (UINT i = 0; i < block[0]; i++) {
		this->ReleaseTexture(block[i + 1]);
	}
	delete[] block;
}

// The inline members stand last: ahead of their callers the functions come out in another order.
inline CTextureSlots::~CTextureSlots() {
	delete[] this->pool;
}

// Gives a node its key and its first reference and puts it at the end of its bucket.
inline void CTextureSlots::Link(TextureSlot * node, UINT key, UINT bucket) {
	node->key = key;
	node->refCount = 1;
	*this->bucketTails[bucket] = node;
	node->prev = this->bucketTails[bucket];
	node->next = NULL;
	this->bucketTails[bucket] = &node->next;
}

// Puts a node back at the end of the free list.
inline void CTextureSlots::Free(TextureSlot * node) {
	if (this->freeTail != NULL) {
		this->freeTail->freeNext = node;
		node->freeNext = NULL;
		this->freeTail = node;
	} else {
		this->freeHead = node;
		node->freeNext = NULL;
		this->freeTail = this->freeHead;
	}
}
