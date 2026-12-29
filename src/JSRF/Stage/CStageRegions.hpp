/* JSRF Decompilation: JSRF/Stage/CStageRegions.hpp
The visual regions of the stage (g_stageRegions): which region a position is in, and
the regions visible from the camera's region.
*/

#ifndef CSTAGEREGIONS_HPP
#define CSTAGEREGIONS_HPP

#include <xtl.h>
#include "../Effect/LightStack.hpp"

struct CStageRegions {
	struct StageVisuals * visuals;    // 0x04, StageBin::fileVisuals
	DWORD                     visible[8]; // 0x08, bit per region

	virtual ~CStageRegions();

	void SetVisuals(struct StageVisuals * visuals);
	void UpdateVisibleRegions(D3DVECTOR * position);
	D3DCOLOR PackColour(float * colour);
	D3DCOLOR PackRgb(float * colour);

	// The region of a position, trying hint first (-1 for none), and whether it is visible from
// the region of the camera
	int FindRegion(D3DVECTOR * position, int hint);
	int IsVisible(int region);

	// The light value and the light settings at a position
	float GetLightValue(D3DVECTOR * position, int hint);
	void  GetLightSettings(D3DVECTOR * position, LightSettings * out);
};
extern CStageRegions g_stageRegions;

#endif
