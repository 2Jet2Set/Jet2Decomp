/* JSRF Decompilation: JSRF/Graffiti/Graffiti.hpp
What the graffiti files share: the surface of a texture, the vertex and the buffer of quads, and the letters,
the view and the selected tags of the editor.
*/
#ifndef GRAFFITI_HPP
#define GRAFFITI_HPP

#include <xtl.h>

struct CDrawFactory;

// The surfaces the graffiti is drawn into
#include "../../MUSASHI/CSurface.hpp"

#include "../../MUSASHI/CQuadBatch.hpp"

struct GraffitiVertex {
	float    x;
	float    y;
	D3DCOLOR colour;
	DWORD    specular;       // 0x0C, 0, or -1 on some quads of the colour picker
	float    u;
	float    v;
};

struct GraffitiPos { float x; float y; };

// The tags that a player has chosen, by size: whether it is a custom one, and its number
struct GraffitiTags {
	BOOL  custom[5];
	int   selected[5];
};

#include "../Player/Motion.hpp"
#include "../../MUSASHI/CDrawFactory.hpp"
// One part of a tag being edited
struct GraffitiPart {
	int   id;        // 0x00, the glyph, of three kinds (GraffitiPartKind); -1 for none
	BYTE  voicingMark; // 0x04, of a kana: 0 none, 1 or 2
	BYTE  unused_0x05;
	WORD  font;    // 0x06, for the first two kinds
	WORD  textureIndex; // 0x08, in textures1 and textures2 of the menu
	WORD  unused_0x0A;
	float x;         // 0x0C, starts from g_partPositions
	float y;         // 0x10
	float depth;     // 0x14, 9 to 14; 10 is the plane of the layer
	int   angleX;    // 0x18
	int   angleY;    // 0x1C
	int   angleZ;    // 0x20
	float scaleX;    // 0x24, 0.1 to 5; starts from g_partScales
	float scaleY;    // 0x28, 0.1 to 5
	float scaleZ;    // 0x2C, 0.5 to 5
};

// How a layer is turned and seen; the angles are in degrees
struct GraffitiView {
	int angleX;      // 0x00
	int angleY;      // 0x04
	int angleZ;      // 0x08
	int perspective; // 0x0C, 1 to 7, the index in g_perspectiveAngles; 3 after a reset
};

#endif
