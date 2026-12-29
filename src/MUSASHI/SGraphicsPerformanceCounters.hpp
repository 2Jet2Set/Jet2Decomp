/* JSRF Decompilation: MUSASHI/SGraphicsPerformanceCounters.hpp
The frame counters of MUSASHI's graphics (CMGameGL at 0x04), which the action manager copies for its debug display. */

#ifndef SGRAPHICSPERFORMANCECOUNTERS_HPP
#define SGRAPHICSPERFORMANCECOUNTERS_HPP

struct SGraphicsPerformanceCounters {
	UINT fps;
	UINT trianglesPerSecond;
	UINT frameTriangleCnt;
	UINT drawCallCount;          // incremented by every draw call
	UINT unused_0x10;
	UINT unused_0x14;
};

#endif
