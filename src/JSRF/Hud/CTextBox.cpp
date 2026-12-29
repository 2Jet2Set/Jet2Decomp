/* JSRF Decompilation: JSRF/Hud/CTextBox.cpp
CTextBox, a message box.
*/

#include <string.h>
#include "CTextBox.hpp"
#include "CMessageWindow.hpp"
#include "../Menu/CChoiceBox.hpp"
#include "../Files/SaveData.hpp"
#include "../Files/Language.hpp"
#include "../Input/PadHost.hpp"

// Address: 0x000F96A0
// Status: matching
CTextBox::CTextBox(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, float x, float y, UINT colour, char * text, UINT delay, UINT canSkip, int * choices, UINT style)
	: CActBase(lpParent, ActID, ActFlag) {
	this->style = style;
	UINT length = TextLength(text);
	if (length <= 0 || text == NULL) {
		SetDelete(this);
		SetDeleteChild(this->m_lpChild);
	}
	this->x = x;
	this->y = y;
	this->colour = colour & 0xFFFFFF;
	this->text = NULL;
	this->text = (char *)operator new(length);
	memcpy(this->text, text, length);
	this->choices = choices;
	this->delay = delay;
	this->lines = NULL;
	this->canSkip = canSkip;
	this->flags = 0;
	this->layoutLine = 0;
	this->line = 0;
	this->writePos = 0;
	this->state = STATE_NEW;
	this->counter = 0;
	this->readPos = 0;
	this->endLine = 0;
	this->fade = 0xFF;
	this->LayOutLines();
}
// Address: 0x000F80C0
// Status: matching
CTextBox::~CTextBox() {
	if (this->lines != NULL) {
		delete this->lines;
	}
	if (this->text != NULL) {
		delete this->text;
	}
}

// Address: 0x000F8B10
// Status: matching
// A letter is shown every delay frames; the button shows the rest at once. A line that is done waits for the
// button, or 60 frames after a "$a".
void CTextBox::Exec0Default() {
	CMessageWindow * owner = (CMessageWindow *)this->getParentAction();
	switch (this->state) {
	case STATE_NEW:
		this->choiceIndex = 0;
		this->line = 0;
		this->writePos = 0;
		this->counter = 0;
		this->readPos = 0;
		this->fade = 0xFF;
		switch (this->lines[0].kind) {
		case TextLine::KIND_TEXT:
		case TextLine::KIND_TIMED:
			this->CopyNextCode();
			this->nextLine = this->line + this->lines[this->line].next;
			break;
		case TextLine::KIND_BY_CHARACTER:
			this->line = this->FindCharacterLine(0);
			this->CopyNextCode();
			this->nextLine = this->line + this->lines[this->line].next;
			break;
		}
		this->state = STATE_WRITES;
	case STATE_WAITS_WINDOW:
		if (owner->flags & CMessageWindow::FLAG_WRITE) {
			this->state = STATE_WRITES;
			owner->flags &= ~(CMessageWindow::FLAG_WRITE | CMessageWindow::FLAG_NEW_LINE);
		}
		break;
	case STATE_WRITES:
		this->counter++;
		if (this->counter > this->delay) {
			this->counter = 0;
			this->CopyNextCode();
			if (this->flags & FLAG_LINE_DONE) {
				this->state = STATE_LINE_DONE;
			}
		}
		if (this->canSkip != 0
			&& ((g_inputs[0].pressedButtonMask & ePAD_A) || (g_inputs[1].pressedButtonMask & ePAD_A)
				|| (g_inputs[2].pressedButtonMask & ePAD_A) || (g_inputs[3].pressedButtonMask & ePAD_A))) {
			this->ShowRestOfLine();
			this->state = STATE_LINE_DONE;
		}
		break;
	case STATE_LINE_DONE: {
		UINT next = this->line + this->lines[this->line].next;
		if (this->lines[next].kind != TextLine::KIND_CHOICE) {
			this->counter = 0;
			this->state = STATE_WAITS;
		} else {
			new CChoiceBox(this, eACTID_NOTINDEXED, eACTFLAG_SORTED2, &this->done, &this->choice, 0, NULL, 0);
			this->state = STATE_ASKS;
		}
		break;
	}
	case STATE_WAITS:
		owner->flags |= CMessageWindow::FLAG_WAITS;
		if (this->lines[this->nextLine].kind == TextLine::KIND_END || this->nextLine > this->lineCount) {
			owner->flags |= CMessageWindow::FLAG_LAST_LINE;
		}
		if (this->canSkip != 0) {
			owner->SetButtonPrompt(1);
			if (g_inputs[0].pressedButtonMask & ePAD_A) {
				this->AdvanceLine();
			} else if (g_inputs[1].pressedButtonMask & ePAD_A) {
				this->AdvanceLine();
			} else if (g_inputs[2].pressedButtonMask & ePAD_A) {
				this->AdvanceLine();
			} else if (g_inputs[3].pressedButtonMask & ePAD_A) {
				this->AdvanceLine();
			}
		}
		if (this->lines[this->line].kind == TextLine::KIND_TIMED) {
			this->counter++;
			if (this->counter > 0x3C) {
				this->AdvanceLine();
			}
		}
		break;
	case STATE_ASKS:
		if (this->done != 1) {
			break;
		}
		{
			UINT answered = this->line + this->lines[this->line].next;
			if (this->choice == 0) {
				this->line = answered + this->lines[answered].next;
				if (this->choices != NULL) {
					this->choices[this->choiceIndex] = 1;
				}
			} else {
				this->line = answered + this->lines[answered].nextOther;
				if (this->choices != NULL) {
					this->choices[this->choiceIndex] = 0;
				}
			}
			this->choiceIndex++;
			this->writePos = 0;
			this->counter = 0;
			this->readPos = 0;
			this->flags &= ~FLAG_LINE_DONE;
			UINT l = this->line;
			switch (this->lines[l].kind) {
			case TextLine::KIND_TEXT:
			case TextLine::KIND_TIMED:
				this->CopyNextCode();
				this->nextLine = this->line + this->lines[this->line].next;
				owner->flags |= CMessageWindow::FLAG_NEW_LINE;
				this->state = STATE_WAITS_WINDOW;
				break;
			case TextLine::KIND_BY_CHARACTER:
				this->line = this->FindCharacterLine(l) + l;
				this->CopyNextCode();
				this->nextLine = this->line + this->lines[this->line].next;
				owner->flags |= CMessageWindow::FLAG_NEW_LINE;
				this->state = STATE_WAITS_WINDOW;
				break;
			case TextLine::KIND_CHOICE:
				new CChoiceBox(this, eACTID_NOTINDEXED, eACTFLAG_SORTED2, &this->done, &this->choice, 0, NULL, 0);
				this->state = STATE_ASKS;
				break;
			case TextLine::KIND_END:
				this->state = STATE_FADES;
				break;
			}
		}
		break;
	case STATE_FADES:
		this->fade -= 10;
		if (this->fade < 0) {
			this->fade = 0;
			this->state = STATE_ENDS;
		}
		break;
	case STATE_ENDS:
		owner->flags |= CMessageWindow::FLAG_DONE;
		SetDelete(this);
		SetDeleteChild(this->m_lpChild);
		break;
	}
	if ((owner->flags & CMessageWindow::FLAG_END) && this->state != STATE_ENDS) {
		this->state = STATE_FADES;
	}
	if (owner->flags & CMessageWindow::FLAG_TURN_PAGE) {
		owner->flags &= ~CMessageWindow::FLAG_TURN_PAGE;
		this->AdvanceLine();
	}
}

// Address: 0x000F9090
// Status: matching
// Splits the text into lines at each "$r" and notes for each how it ends (kind) and which line follows
// (next). With STYLE_CENTRED a line begins with "$xNNN", the column that centres it on the screen; with
// STYLE_FROM_BOTTOM the lines are counted up from the bottom, 13 units each.
void CTextBox::LayOutLines() {
	char * p = this->text;
	int pos = 0;                 // position in the line being built
	int answerLine = 0;          // line of the other answer, from a $j code
	UINT remaining = TextLength(p);
	int lines = 0;
	char * scan = this->text;
	for (;;) {
		if (*scan++ == '$' && *scan++ == 'r') {
			lines++;
			if (*scan++ == '\0') {
				break;
			}
		}
	}
	this->lineCount = lines;
	this->lines = (TextLine *)operator new(lines * sizeof(TextLine));
	memset(this->lines, 0, this->lineCount * sizeof(TextLine));
	int lineNumber = 0;          // letters counted for the vertical position
	int centred = 0;             // letters of the line in `centre`
	int fieldPos;                // where the digits of the centring code go
	char centre[0x100];
	while (remaining != 0) {
		if ((this->style & STYLE_CENTRED) && pos == 0) {
			this->lines[this->layoutLine].text[0] = '$';
			this->lines[this->layoutLine].text[1] = 'x';
			this->lines[this->layoutLine].text[2] = '0';
			this->lines[this->layoutLine].text[3] = '0';
			this->lines[this->layoutLine].text[4] = '0';
			pos = 5;
			fieldPos = 2;
		}
		switch (this->CodeKind(p)) {
		case CODE_LINE_END:
			this->lines[this->layoutLine].text[pos] = 0;
			p += 2;
			remaining -= 2;
			pos = 0;
			if (this->lines[this->layoutLine].kind != TextLine::KIND_CHOICE) {
				if (answerLine == 0) {
					this->lines[this->layoutLine].next = 1;
				} else {
					this->lines[this->layoutLine].next = answerLine - this->layoutLine;
				}
			}
			if (this->style & STYLE_FROM_BOTTOM) {
				lineNumber++;
				this->lines[this->layoutLine].y = 240.0f - (UINT)lineNumber * 13.0f;
				this->lines[this->layoutLine].x = this->x;
			}
			if (this->style & STYLE_CENTRED) {
				centre[centred] = 0;
				// a defect: the width overwrites the count of letters left; the text ends early only if the next
				// line has more letters than this one has pixels
				remaining = rint(TextStringWidth(1.0f, centre));
				wsprintf(centre, "%03d", rint(320.0f - remaining * 0.5f));
				this->lines[this->layoutLine].text[fieldPos] = centre[0];
				this->lines[this->layoutLine].text[fieldPos + 1] = centre[1];
				this->lines[this->layoutLine].text[fieldPos + 2] = centre[2];
				centred = 0;
			}
			answerLine = 0;
			this->layoutLine++;
			break;
		case CODE_NUMBER:
			pos += this->WriteNumber(p[2], this->lines[this->layoutLine].text + pos);
			p += 3;
			remaining -= 3;
			break;
		case CODE_JUMP:
			answerLine = p[2];
			p += 3;
			remaining -= 3;
			break;
		case CODE_CHOICE:
			this->lines[this->layoutLine].kind = TextLine::KIND_CHOICE;
			this->lines[this->layoutLine].next = p[2] - this->layoutLine;
			this->lines[this->layoutLine].nextOther = p[3] - this->layoutLine;
			p += 4;
			remaining -= 4;
			break;
		case CODE_END:
			this->lines[this->layoutLine].kind = TextLine::KIND_END;
			p += 2;
			this->endLine = this->layoutLine;
			remaining -= 2;
			break;
		case CODE_NEW_LINE:
			lineNumber++;
			this->lines[this->layoutLine].text[pos++] = *p++;
			this->lines[this->layoutLine].text[pos++] = *p++;
			remaining -= 2;
			if (this->style & STYLE_CENTRED) {
				centre[centred] = 0;
				UINT width = rint(TextStringWidth(1.0f, centre));
				float x = 320.0f - width * 0.5f;
				wsprintf(centre, "%03d", rint(x));
				this->lines[this->layoutLine].text[fieldPos] = centre[0];
				this->lines[this->layoutLine].text[fieldPos + 1] = centre[1];
				this->lines[this->layoutLine].text[fieldPos + 2] = centre[2];
				this->lines[this->layoutLine].text[pos] = '$';
				this->lines[this->layoutLine].text[pos + 1] = 'x';
				this->lines[this->layoutLine].text[pos + 2] = '0';
				this->lines[this->layoutLine].text[pos + 3] = '0';
				this->lines[this->layoutLine].text[pos + 4] = '0';
				fieldPos = pos + 2;
				pos += 5;
				centred = 0;
			}
			break;
		case CODE_BY_CHARACTER:
			p += 2;
			this->lines[this->layoutLine].kind = TextLine::KIND_BY_CHARACTER;
			remaining -= 2;
			break;
		case CODE_SOULS_LEFT:
			pos += this->WriteSoulsLeft(p, this->lines[this->layoutLine].text + pos);
			p += 4;
			remaining -= 4;
			break;
		case CODE_TIMED:
			p += 2;
			this->lines[this->layoutLine].kind = TextLine::KIND_TIMED;
			remaining -= 2;
			break;
		default:
			if (this->style & STYLE_CENTRED) {
				centre[centred++] = *p;
			}
			this->lines[this->layoutLine].text[pos++] = *p++;
			remaining--;
			break;
		}
		if (this->layoutLine >= this->lineCount) {
			break;
		}
	}
}

// Address: 0x000F8130
// Status: matching
// Draws the letters shown so far, at the place of the line.
void CTextBox::DrawListDefault(unsigned phase) {
	if (this->state >= STATE_WRITES && this->state <= STATE_FADES) {
		D3DCOLOR colour = (this->fade << 24) | this->colour;
		if (!(this->style & STYLE_FROM_BOTTOM)) {
			drawText(this->x, this->y, 1.1f, colour, 1.0f, 1.0f, this->buffer);
		} else {
			drawText(this->x, this->lines[this->line].y, 1.1f, colour, 1.0f, 1.0f, this->buffer);
		}
	}
}

// Address: 0x000F81B0
// Status: matching
// The kind of the letter or "$" code at text.
int CTextBox::CodeKind(char * text) {
	int kind;
	WORD c = *text & 0xFF;
	if (c >= 0x80 && c < 0xA0) {
		kind = CODE_DOUBLE_BYTE;
	} else if (c == '$') {
		switch (text[1]) {
		case 'c': kind = CODE_COLOUR; break;
		case 'n': kind = CODE_NEW_LINE; break;
		case 'r': kind = CODE_LINE_END; break;
		case 'e': kind = CODE_END; break;
		case '$': kind = CODE_DOLLAR; break;
		case 's': kind = CODE_CHOICE; break;
		case 'v': kind = CODE_NUMBER; break;
		case 'j': kind = CODE_JUMP; break;
		case 'x': kind = CODE_COLUMN; break;
		case 'p': kind = CODE_BY_CHARACTER; break;
		case 'b':
			switch (text[2]) {
			case 'o': kind = CODE_OTHERS_LINE; break;
			case 'j': kind = CODE_CHARACTERS_LINE; break;
			case 'c': kind = CODE_CHARACTERS; break;
			// a defect: with another third letter kind is not set
			}
			break;
		case 'a': kind = CODE_TIMED; break;
		case 'f': kind = CODE_PART_MODEL0; break;
		case 'm': kind = CODE_PART_MODEL2; break;
		case 'h': kind = CODE_PART_MODEL1; break;
		case 'o': kind = CODE_CUE; break;
		case 'g': kind = CODE_SOULS_LEFT; break;
		default: kind = CODE_OTHER; break;
		}
	} else {
		kind = CODE_LETTER;
	}
	return kind;
}

// Address: 0x000F8360
// Status: matching
// Copies the code at readPos to the letters shown and goes on up to the next letter. "$f", "$m", "$h" and
// "$o" set a global. Sets FLAG_LINE_DONE at the end of the line.
void CTextBox::CopyNextCode() {
	char * line = this->lines[this->line].text;
	char * code = line + this->readPos;
	switch (this->CodeKind(code)) {
	case CODE_LETTER:
		this->buffer[this->writePos] = *code;
		this->writePos++;
		this->readPos++;
		this->buffer[this->writePos] = 0;
		break;
	case CODE_DOUBLE_BYTE:
	case CODE_DOLLAR:
		this->buffer[this->writePos] = *code;
		this->writePos++;
		this->readPos++;
		this->buffer[this->writePos] = line[this->readPos];
		this->writePos++;
		this->readPos++;
		this->buffer[this->writePos] = 0;
		break;
	case CODE_OTHER:
	case CODE_NEW_LINE:
		this->buffer[this->writePos] = *code;
		this->writePos++;
		this->readPos++;
		this->buffer[this->writePos] = line[this->readPos];
		this->writePos++;
		this->readPos++;
		this->CopyNextCode();
		break;
	case CODE_COLOUR:
		this->buffer[this->writePos] = *code;
		this->writePos++;
		this->readPos++;
		this->buffer[this->writePos] = line[this->readPos];
		this->writePos++;
		this->readPos++;
		this->buffer[this->writePos] = line[this->readPos];
		this->writePos++;
		this->readPos++;
		this->CopyNextCode();
		break;
	case 4:
		this->buffer[this->writePos] = *code;
		this->writePos++;
		this->readPos++;
		this->buffer[this->writePos] = line[this->readPos];
		this->writePos++;
		this->readPos++;
		this->buffer[this->writePos] = line[this->readPos];
		this->writePos++;
		this->readPos++;
		this->buffer[this->writePos] = line[this->readPos];
		this->writePos++;
		this->readPos++;
		this->CopyNextCode();
		break;
	case CODE_COLUMN:
		this->buffer[this->writePos] = *code;
		this->writePos++;
		this->readPos++;
		this->buffer[this->writePos] = line[this->readPos];
		this->writePos++;
		this->readPos++;
		this->buffer[this->writePos] = line[this->readPos];
		this->writePos++;
		this->readPos++;
		this->buffer[this->writePos] = line[this->readPos];
		this->writePos++;
		this->readPos++;
		this->buffer[this->writePos] = line[this->readPos];
		this->writePos++;
		this->readPos++;
		this->CopyNextCode();
		break;
	case CODE_PART_MODEL0:
		this->readPos += 2;
		{
		int c = line[this->readPos++];
		g_lpActMan->SetGlobal(eGLOBAL_TALKPARTMODEL0, c - '0');
		}
		this->CopyNextCode();
		break;
	case CODE_PART_MODEL2:
		this->readPos += 2;
		{
		int c = line[this->readPos++];
		g_lpActMan->SetGlobal(eGLOBAL_TALKPARTMODEL2, c - '0');
		}
		this->CopyNextCode();
		break;
	case CODE_PART_MODEL1:
		this->readPos += 2;
		{
		int c = line[this->readPos++];
		g_lpActMan->SetGlobal(eGLOBAL_TALKPARTMODEL1, c - '0');
		}
		this->CopyNextCode();
		break;
	case CODE_CUE: {
		this->readPos += 2;
		int tens = line[this->readPos++];
		int ones = line[this->readPos++];
		g_lpActMan->SetGlobal(eGLOBAL_TALKCUE, (tens - '0') * 10 + (ones - '0'));
		this->CopyNextCode();
		break;
	}
	}
	if (this->readPos > strlen(line)) {
		this->flags |= FLAG_LINE_DONE;
	}
}

// Address: 0x000F86A0
// Status: matching
// Shows the rest of the line at once.
void CTextBox::ShowRestOfLine() {
	char * text = this->lines[this->line].text;
	while (this->readPos < strlen(text)) {
		this->CopyNextCode();
	}
}

// Address: 0x000F8700
// Status: matching
// The line to go on with for the character of the first pad, as the number of lines to go down: "$bc" names
// characters (indices of g_portraitCharIds), "$bj" their line, and "$bo" the line for all others.
int CTextBox::FindCharacterLine(int line) {
	BOOL found = FALSE;
	int state = 0;
	ePLAYERCHARID character = (ePLAYERCHARID)g_lpActMan->GetGlobal(eGLOBAL_CHARID_P1);
	char * p = this->lines[line].text;
	int kind = this->CodeKind(p);
	while (kind != CODE_OTHERS_LINE) {
		switch (state) {
		case 0:
			if (kind == CODE_CHARACTERS) {
				state = 1;
				p += 2;
			} else if (kind == CODE_CHARACTERS_LINE) {
				state = 3;
				p += 2;
			}
			break;
		case 1:
			if (kind == CODE_CHARACTERS_LINE) {
				state = 3;
				p += 2;
			} else if (g_portraitCharIds[*p] == character) {
				found = TRUE;
				state = 2;
			}
			break;
		case 2:
			if (kind == CODE_CHARACTERS_LINE) {
				state = 3;
				p += 2;
			}
			break;
		case 3:
			if (found) {
				return *p - line;
			}
			state = 0;
			break;
		}
		p++;
		kind = this->CodeKind(p);
	}
	return p[3] - line;
}

// Address: 0x000F87D0
// Status: matching
// Writes a number as text (two-byte digits in Japanese) and returns its length.
int CTextBox::WriteNumber(int index, char * out) {
	int digits[10];
	CMessageWindow * owner = (CMessageWindow *)this->m_lpParent;
	int digitCount = 0;
	int count = 0;
	eLANGUAGE lang = g_Language.Get();
	int value = GetTextNumber(owner->row, index);
	if (value < 0) {
		if (lang == eLANGUAGE_JA) {
			out[0] = 5;
			out[1] = 0xB;
			count = 2;
		} else {
			out[0] = '-';
			count = 1;
		}
	}
	if (value != 0) {
		do {
			digits[digitCount++] = value % 10;
			value = value / 10;
		} while (value != 0);
	}
	if (digitCount == 0) {
		digits[0] = 0;
		digitCount = 1;
	}
	for (int i = digitCount - 1; i >= 0; i--) {
		if (lang == eLANGUAGE_JA) {
			WORD code = (char)digits[i] + 0x824F;
			out[count] = (char)(code >> 8);
			count++;
			out[count] = (char)code;
		} else {
			out[count] = (char)digits[i] + '0';
		}
		count++;
	}
	return count;
}

// Address: 0x000F8890
// Status: matching
// Writes the number of souls still to find, as two digits; the code has the total ("$g" and two digits).
int CTextBox::WriteSoulsLeft(char * code, char * out) {
	int count = 0;
	eLANGUAGE lang = g_Language.Get();
	char number[3];
	number[0] = code[2];
	number[1] = code[3];
	number[2] = 0;
	int missing = atol(number) - g_SaveData.GetHeldSoulCount();
	if (missing < 0) {
		missing = 0;
	}
	int digits[2];
	WriteDigits(missing, 2, digits, -1);
	for (int i = 0; i < 2; i++) {
		if (digits[i] >= 0) {
			if (lang == eLANGUAGE_JA) {
				WORD letter = (char)digits[i] + 0x824F;
				out[count] = (char)(letter >> 8);
				count++;
				out[count] = (char)letter;
			} else {
				out[count] = (char)digits[i] + '0';
			}
			count++;
		}
	}
	return count;
}

// Address: 0x000F8930
// Status: matching
// Goes on to the next line: ends the message, starts the line (or the one FindCharacterLine picks) or opens
// the box with two choices.
void CTextBox::AdvanceLine() {
	CMessageWindow * owner = (CMessageWindow *)this->getParentAction();
	UINT next = this->nextLine;
	if (this->lines[next].kind == TextLine::KIND_END || next > this->lineCount) {
		this->state = STATE_FADES;
	} else {
		this->line = this->line + this->lines[this->line].next;
		this->writePos = 0;
		this->counter = 0;
		this->readPos = 0;
		this->flags &= ~FLAG_LINE_DONE;
		UINT l = this->line;   // not set further up: there the function compiles differently
		switch (this->lines[l].kind) {
		case TextLine::KIND_TEXT:
		case TextLine::KIND_TIMED:
			this->CopyNextCode();
			this->nextLine = this->line + this->lines[this->line].next;
			owner->flags |= CMessageWindow::FLAG_NEW_LINE;
			this->state = STATE_WAITS_WINDOW;
			break;
		case TextLine::KIND_BY_CHARACTER:
			this->line = this->FindCharacterLine(l) + l;
			this->CopyNextCode();
			this->nextLine = this->line + this->lines[this->line].next;
			owner->flags |= CMessageWindow::FLAG_NEW_LINE;
			this->state = STATE_WAITS_WINDOW;
			break;
		case TextLine::KIND_CHOICE:
			new CChoiceBox(this, eACTID_NOTINDEXED, eACTFLAG_SORTED2, &this->done, &this->choice, 0, NULL, 0);
			this->state = STATE_ASKS;
			break;
		}
	}
	owner->flags &= ~(CMessageWindow::FLAG_WAITS | CMessageWindow::FLAG_LAST_LINE);
	owner->SetButtonPrompt(0);
}

// Address: 0x000F8AF0
// Status: matching
// CTextBox::`scalar_deleting_destructor', generated with the vtable.

