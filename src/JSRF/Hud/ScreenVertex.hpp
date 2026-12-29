/* JSRF Decompilation: JSRF/Hud/ScreenVertex.hpp
A vertex of the rectangles drawn over the screen through g_quadBatch: the fades of the events and the screen,
and the shadow volumes' darkening.
*/
#ifndef SCREENVERTEX_HPP
#define SCREENVERTEX_HPP

#include <xtl.h>

struct ScreenVertex {
	float    x;
	float    y;
	D3DCOLOR colour;     // 0x08
	float    specular;      // 0
	float    u;          // 0x10
	float    v;          // 0x14
};

#endif
