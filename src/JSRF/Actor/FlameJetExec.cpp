/* JSRF Decompilation: JSRF/Actor/FlameJetExec.cpp
The Exec functions of CFlameJet, an object of its own.
*/

#include <string.h>
#include "CFlameJet.hpp"

// Address: 0x000DB330
// Status: matching
void CFlameJet::Exec0Default() {
	switch (this->state) {
	case STATE_EMIT:
		this->EmitEffect();
		this->emitFrames++;
		if (this->emitFrames > 60) {
			this->state = STATE_DIE_OUT;
			this->UpdateEffects();
			this->QueueEffectQueries();
			return;
		}
		break;
	case STATE_DIE_OUT:
		if (this->flags & FLAG_EFFECTS_OVER) {
			this->state = STATE_DONE;
			this->SetDelete(this);
			this->SetDeleteChild(this->m_lpChild);
		}
		break;
	case STATE_DONE:
		return;
	case STATE_STOPPED:
		if (this->flags & FLAG_EFFECTS_OVER) {
			this->SetDelete(this);
			this->SetDeleteChild(this->m_lpChild);
		}
		break;
	}
	this->UpdateEffects();
	this->QueueEffectQueries();
}

// Address: 0x000DB3D0
// Status: matching
void CFlameJet::Exec1Default() {
	if (this->state != STATE_DONE) {
		this->TestJetHit();
	}
}
