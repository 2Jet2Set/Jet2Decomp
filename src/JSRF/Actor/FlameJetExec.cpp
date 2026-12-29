/* JSRF Decompilation: JSRF/Actor/FlameJetExec.cpp
The object after CFlameJet: the order the compiler emits CFlameJet in ends there.
*/

#include <string.h>
#include "CFlameJet.hpp"

// Address: 0x000DB330
// Status: matching
void CFlameJet::Exec0Default() {
	switch (this->state) {
	case 0:
		this->EmitEffect();
		this->emitFrames++;
		if (this->emitFrames > 60) {
			this->state = 1;
			this->UpdateEffects();
			this->QueueEffectQueries();
			return;
		}
		break;
	case 1:
		if (this->flags & 1) {
			this->state = 2;
			this->SetDelete(this);
			this->SetDeleteChild(this->m_lpChild);
		}
		break;
	case 2:
		return;
	case 3:
		if (this->flags & 1) {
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
	if (this->state != 2) {
		this->TestJetHit();
	}
}
