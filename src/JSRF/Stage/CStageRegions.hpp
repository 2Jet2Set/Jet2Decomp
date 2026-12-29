/* JSRF Decompilation: JSRF/Stage/CStageRegions.hpp
CStageRegions, the class of g_stageRegions: which region of the stage a position is in, and which regions are
visible from the camera's.
*/

#ifndef CSTAGEREGIONS_HPP
#define CSTAGEREGIONS_HPP

#include <xtl.h>
#include "../Effect/LightStack.hpp"

struct CStageRegions {
	struct StageVisuals * visuals;    // 0x04, StageBin::fileVisuals
	DWORD                     visible[8]; // 0x08, a bit for each region

	virtual ~CStageRegions();

	void SetVisuals(struct StageVisuals * visuals);
	void UpdateVisibleRegions(D3DVECTOR * position);
	D3DCOLOR PackColour(float * colour);
	D3DCOLOR PackRgb(float * colour);

	// The region of a position, trying hint first (-1 for none), and whether it is visible from
// the region of the camera
	int FindRegion(D3DVECTOR * position, int hint);
	int IsVisible(int region);

	float GetLightValue(D3DVECTOR * position, int hint);
	void  GetLightSettings(D3DVECTOR * position, LightSettings * out);
};
extern CStageRegions g_stageRegions;

#endif
