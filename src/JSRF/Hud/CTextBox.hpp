/* JSRF Decompilation: JSRF/Hud/CTextBox.hpp
CTextBox, a message box. It splits a text into lines, writes them a letter at a time, minding the codes that
begin with "$", and waits for the buttons.
*/

#ifndef CTEXTBOX_HPP
#define CTEXTBOX_HPP

#include <stdlib.h>
#include "../Event/Action.hpp"
#include "../Files/SaveData.hpp"
#include "../SharedTables.hpp"

// A line of the message (0x114 bytes), as laid out by LayOutLines
struct TextLine {
	enum {
		KIND_TEXT,
		KIND_CHOICE,
		KIND_BY_CHARACTER, // it names the line to go on with for each character
		KIND_TIMED,        // goes on by itself
		KIND_END
	};

	char  text[0x100];
	int   kind;          // 0x100
	int   next;          // 0x104, lines to the next line
	int   nextOther;     // 0x108, lines to the line of the other choice
	float x;
	float y;
};


// Width of the game text, string helpers (cdecl)
inline UINT TextLength(char * text);
float TextStringWidth(float scale, char * text);
int GetTextNumber(int row, int index);
void WriteDigits(UINT value, UINT digits, int * out, int fill);
int rint(float x);
void drawText(float x, float y, float z, D3DCOLOR colour, float scaleX, float scaleY, char * str);

struct CChoiceBox;

struct CTextBox : CActBase {
	enum {
		STATE_NEW,
		STATE_WAITS_WINDOW,
		STATE_WRITES,
		STATE_LINE_DONE,
		STATE_WAITS,        // for the button, or for a time
		STATE_ASKS = 6,     // the choice box is open
		STATE_FADES,
		STATE_ENDS
	};

	enum {
		FLAG_LINE_DONE = 1 << 31
	};

	enum {
		STYLE_FROM_BOTTOM = 1 << 30, // the lines are counted up from the bottom
		STYLE_CENTRED     = 1 << 31
	};

	// The codes of a text (CodeKind)
	enum {
		CODE_LETTER,
		CODE_DOUBLE_BYTE,
		CODE_OTHER,
		CODE_COLOUR,          // $c
		CODE_COLUMN = 5,      // $x
		CODE_DOLLAR,          // $$
		CODE_LINE_END,        // $r
		CODE_END,             // $e
		CODE_NUMBER,          // $v
		CODE_JUMP,            // $j, to the line after this one
		CODE_CHOICE,          // $s
		CODE_NEW_LINE,        // $n
		CODE_BY_CHARACTER,    // $p, the line depends on the character
		CODE_CHARACTERS,      // $bc
		CODE_CHARACTERS_LINE, // $bj
		CODE_OTHERS_LINE,     // $bo
		CODE_TIMED,           // $a
		CODE_PART_MODEL0,     // $f, this and the next three set a global
		CODE_PART_MODEL2,     // $m
		CODE_PART_MODEL1,     // $h
		CODE_CUE,             // $o
		CODE_SOULS_LEFT       // $g
	};

	UINT               flags;       // 0x44
	UINT               style;          // 0x48, constructor argument
	char *             text;           // 0x4C, copy of the string
	TextLine * lines;          // 0x50, one per '$r'
	char               buffer[0x100];  // 0x54, the letters shown
	UINT               layoutLine;      // line that LayOutLines fills
	UINT               lineCount;      // 0x158
	UINT               line;           // 0x15C, line shown
	UINT               nextLine;       // 0x160, the line after it
	UINT               endLine;      // the line of the end code
	UINT               writePos;       // 0x168, in buffer
	UINT               readPos;        // 0x16C, in the line
	UINT               state;          // 0x170
	UINT               counter;        // 0x174
	UINT               delay;          // 0x178, frames between letters
	UINT               colour;      // colour, constructor argument
	int                done;           // 0x180, set to 1 by the box of two choices
	int                choice;         // 0x184, its answer
	UINT               choiceIndex;      // number of the choice
	int *              choices;        // 0x18C, answers collected, constructor argument
	float              x;
	float              y;
	UINT               unused_0x198;
	int                fade;           // 0x19C, 255 at first
	UINT               canSkip;        // 0x1A0, constructor argument

	CTextBox(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, float x, float y, UINT colour, char * text, UINT delay, UINT canSkip, int * choices, UINT style);
	virtual ~CTextBox();
	virtual void Exec0Default();
	virtual void DrawListDefault(unsigned phase);

	// Inline slots
	void Exec0Event()          { Exec0Default(); }
	void Exec0FreezeCam()      { Exec0Default(); }
	void DrawListEvent         (unsigned phase) { DrawListDefault(phase); }
	void DrawListFreezeCam     (unsigned phase) { DrawListDefault(phase); }
	void DrawListUncoveredPause(unsigned phase) { DrawListDefault(phase); }

	int CodeKind(char * text);
	void CopyNextCode();
	void ShowRestOfLine();
	int FindCharacterLine(int line);
	int WriteNumber(int index, char * out);
	int WriteSoulsLeft(char * code, char * out);
	void AdvanceLine();
	void LayOutLines();
};

#endif
