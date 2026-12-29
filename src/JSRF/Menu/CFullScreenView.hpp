/* JSRF Decompilation: JSRF/Menu/CFullScreenView.hpp
CFullScreenView, the full screen view that the text renderer is drawn in.
*/

#ifndef CFULLSCREENVIEW_HPP
#define CFULLSCREENVIEW_HPP

#include "../Event/Action.hpp"

struct CFullScreenView : CDrawBase {
	UINT childActID;

	virtual ~CFullScreenView();
	void Exec0Default() { SaveLastCamera(); }
	void DrawListDefault(unsigned);

	void Exec0Event()          { Exec0Default(); }
	void Exec0CoveredPause()   { Exec0Default(); }
	void Exec0FreezeCam()      { Exec0Default(); }
	void Exec0UncoveredPause() { Exec0Default(); }

	void DrawListEvent          (unsigned phase) { DrawListDefault(phase); }
	void DrawListCoveredPause   (unsigned phase) { DrawListDefault(phase); }
	void DrawListFreezeCam      (unsigned phase) { DrawListDefault(phase); }
	void DrawListUncoveredPause (unsigned phase) { DrawListDefault(phase); }

	CFullScreenView(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag);
};

#endif
