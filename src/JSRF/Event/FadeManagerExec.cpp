/* JSRF Decompilation: JSRF/Event/FadeManagerExec.cpp
CFadeManager::Exec0Default, in a file of its own because it stands behind the constructor of CFadeManager.
*/

// Layout: stand-in (one method of CFadeManager in a file of its own so that the constructor is emitted ahead of it; which object holds it is not known)
#include "CEventCamera.hpp"

// Address: 0x00024700
// Status: matching
// Moves each channel of the colour towards the end colour by m_fSpeed.
void CFadeManager::Exec0Default() {
	if (this->m_bFadeOver == 0) {
		int reached = 0;
		for (int i = 0; i < 4; i++) {
			float * start = &this->m_fColour[i];
			float * end = &this->m_fEndColour[i];
			if (*start == *end) {
				reached++;
			}
			if (*start < *end) {
				*start += this->m_fSpeed;
				if (*start >= *end) {
					*start = *end;
					reached++;
				}
			}
			if (*start > *end) {
				*start -= this->m_fSpeed;
				if (*start <= *end) {
					*start = *end;
					reached++;
				}
			}
		}
		if (reached == 4) {
			this->m_bFadeOver = 1;
		}
		this->m_dwCurrentColour = this->PackColour(this->m_fColour);
	}
}
