/* JSRF Decompilation: JSRF/Menu/CMarquee.cpp
CMarquee, a line of text that scrolls from the right edge of the screen to the left and starts again once it
is out.
*/

#include "CMarquee.hpp"

// Address: 0x000F97D0
// Status: matching
CMarquee::CMarquee(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, float unusedX, float y, float speed, char * text)
	: CActBase(lpParent, ActID, ActFlag) {
	this->unusedX = unusedX;
	this->y = y;
	this->unused_0x50 = NULL;
	this->state = 0;
	this->speed = speed;
	this->text = text;
	this->unused_0x70 = 0;
}

// Address: 0x000F9820
// Status: matching
CMarquee::~CMarquee() {
}

// Address: 0x000F9830
// Status: matching
void CMarquee::Exec0Default() {
	switch (this->state) {
	case 0:
		this->x = 640.0f;
		this->y2 = this->y;
		this->width = TextStringWidth(1.0f, this->text);
		this->state = 1;
	case 1:
		this->x = this->x - this->speed;
		if (this->x < -this->width) {
			this->x = 640.0f;
		}
		break;
	}
}

// Inline: the body of 0x00115F40 (slot 3)
inline void CMarquee::DrawListDefault(unsigned phase) {
	switch (phase) {
	case eDRAWPHASE_OPAQUE1:
	case eDRAWPHASE_SORTED1:
	case eDRAWPHASE_OPAQUE2:
	case eDRAWPHASE_SORTED2:
		drawText(this->x, this->y2, 1.1f, 0xFFFFFFFF, 1.0f, 1.0f, this->text);
	}
}

// Address: 0x000F9890
// Status: matching
// CMarquee::`scalar_deleting_destructor', generated with the vtable.
