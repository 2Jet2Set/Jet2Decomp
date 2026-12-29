/* JSRF Decompilation: MUSASHI/SGraphicsPerformanceCounters.hpp
The counters of a frame, which the action manager copies for its debug display. */

#ifndef SGRAPHICSPERFORMANCECOUNTERS_HPP
#define SGRAPHICSPERFORMANCECOUNTERS_HPP

struct SGraphicsPerformanceCounters {
	UINT fps;
	UINT trianglesPerSecond;
	UINT frameTriangleCnt;
	UINT drawCallCount;
	UINT unused_0x10;
	UINT unused_0x14;
};

#endif
