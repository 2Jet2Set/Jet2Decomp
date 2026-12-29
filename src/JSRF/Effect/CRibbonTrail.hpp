/* JSRF Decompilation: JSRF/Effect/CRibbonTrail.hpp
CRibbonTrail, the ribbon behind a moving point (vtable 0x001C4500), and its settings.
*/
#ifndef CRIBBONTRAIL_HPP
#define CRIBBONTRAIL_HPP

#include "../Event/Action.hpp"

struct TrailEntry;
struct CVertexBuffer;

// The settings of a ribbon (0x2C bytes)
struct TrailParam {
	D3DVECTOR position;     // 0x00
	float     width;        // 0x0C
	UINT      maxPoints;    // 0x10
	DWORD     colour;       // 0x14
	UINT      texKey;       // 0x18, key in g_textureSlots
	float     alongStart;   // 0x1C, texture coordinate along the ribbon at its newest point
	float     acrossFirst;        // 0x20, texture coordinate across, on the first side
	float     alongEnd;     // 0x24, the same at its oldest point
	float     acrossSecond;       // 0x28, on the second side

	float getWidth() { return this->width; }
};

struct CRibbonTrail : CActBase {
	TrailParam   param;          // 0x44
	TrailEntry * live[8];        // 0x70, one per camera that draws
	TrailEntry * dying[8];       // 0x90, they lose a point each frame
	UINT             liveCount;      // 0xB0
	UINT             dyingCount;     // 0xB4
	CVertexBuffer * buffer;        // 0xB8
	BOOL             enabled;        // 0xBC

	CRibbonTrail(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, TrailParam * param);
	virtual ~CRibbonTrail();
	virtual void Exec0Default();
	virtual void DrawListDefault(unsigned);
	virtual void Exec0Event()                { this->Exec0Default(); }
	virtual void DrawListEvent(unsigned phase) { this->DrawListDefault(phase); }
	virtual void Exec0FreezeCam()            { this->Exec0Default(); }
	virtual void DrawListFreezeCam(unsigned phase) { this->DrawListDefault(phase); }

	void AddPoint();
	void AddPointInView();
	void DrawEntry(TrailEntry * entry);
	void RemoveDying(UINT index);
	void EndEntry(UINT index);
	void SetEnabled(BOOL enabled);
};

#endif
