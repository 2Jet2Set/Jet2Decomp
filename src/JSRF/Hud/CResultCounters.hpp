/* JSRF Decompilation: JSRF/Hud/CResultCounters.hpp
CResultCounters, the result of up to four players after a versus game, two digits each, which turn until they
stop on their number.
*/
#ifndef CRESULTCOUNTERS_HPP
#define CRESULTCOUNTERS_HPP
#include "../Menu/CharacterGridMenu.hpp"
struct CounterRow {
    enum {
        STATE_WAITS,
        STATE_SHOWN,
        STATE_TURNS,
        STATE_DONE
    };

    int character;              // 0x00
    int value;                  // 0x04, score or tags
    int state;                  // 0x08, STATE_
    UINT counter;               // 0x0C, frames of the step
    int digitCount;             // 0x10
    int digit;                  // 0x14, the one that stops next
    int current;                // 0x18, the digit that all turning places show
    int cycles;                 // 0x1C
    float slide;                // 0x20
    int digits[2];              // 0x24, where they stop
    int shown[2];               // 0x2C
    int next[2];                // 0x34
    DWORD unused_0x3C[2];
};
struct CResultCounters : CActBase {
	enum {
		STATE_NEW,
		STATE_ROWS_START,
		STATE_ROWS_TURN,
		STATE_DONE,
		STATE_ENDS
	};

    CQuadBatch * quad;          // 0x44
    UINT saved;                 // 0x48
    UINT layout;
    UINT kind;                  // 0x50, 0 score, 1 tags
    int count;                  // 0x54
    DWORD unused_0x58[16];
    int index;                  // 0x98
    CounterRow rows[4];     // 0x9C, 0x44 bytes each
    MenuVertex vertices[4]; // 0x1AC
    int texIndex;               // 0x20C
    UINT state;                 // 0x210
    UINT counter;               // 0x214
    CResultCounters(CActBase *, eACTID, eACTFLAG, UINT, UINT);
    virtual ~CResultCounters();
    virtual void Exec0Default();
    virtual void DrawListDefault(unsigned phase);
    void ResetRows();
    void StepRow(int row);
    void FinishRows();
    int IsFinished();
    void Exec0Event() { Exec0Default(); }
    void DrawListEvent(unsigned arg) { DrawListDefault(arg); }
};
#endif
