/* JSRF Decompilation: JSRF/Sound/SoundPosition3D.cpp
CTrtSoundXbox: a sound is given its place.
*/

#include "TrtSoundXbox.hpp"

// Address: 0x001189D0
// Status: matching
void CTrtSoundXbox::SetPosition3D(UINT id, UINT index, D3DVECTOR * position, int bank) {
	Buffer3DBlock buffer;
	memset(&buffer, 0, sizeof(buffer));
	buffer.size = sizeof(buffer);
	buffer.position.x = position->x;
	buffer.position.y = position->y;
	buffer.position.z = position->z;
	SoundParameters settings;
	memset(&settings, 0, sizeof(settings));
	settings.block3D = &buffer;
	settings.size = sizeof(settings);
	settings.flags = 8;
	g_soundSystem->ApplySoundParams(id, index + 1, &settings);
}

// Address: 0x00118A60
// Status: matching
// Puts a sound at a position, without one at the camera. Beyond ten times its range it is stopped.
BOOL CTrtSoundXbox::PlaceSound(int handle, D3DVECTOR * position) {
	if (handle < 0) {
		return FALSE;
	}
	UINT id = handle >> 16 & 0xFFFF;
	UINT index = handle & 0xFFFF;
	int bank = this->FindWavInfo(id);
	if (bank < 0) {
		return FALSE;
	}
	WavInfo * wav = this->wavInfoArrs[bank];
	D3DVECTOR place;
	if (position != NULL) {
		if ((wav->flags & WavInfo::FLAG_NO_PLACES) == 0) {
			float range = wav->entries[index].range * 10.0f;
			if (range * range < vDistSquared(&this->listener, position)) {
				this->StopBankSound(id, index);
				return FALSE;
			}
		}
		place.x = position->x;
		place.y = position->y;
		place.z = position->z;
	} else {
		CDrawBase * camera = (CDrawBase *)g_lpActMan->GetAction(eACTID_PLAYERCAMERA_MIN);
		if (camera != NULL) {
			place = camera->cameraPosition;
		} else {
			memset(&place, 0, sizeof(place));
		}
	}
	this->SetPosition3D(id, index, &place, bank);
	return TRUE;
}
