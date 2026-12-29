/* JSRF Decompilation: MUSASHI/SseHelpers.hpp
Declarations for SseHelpers.cpp (MUSASHI, 0x00186950-0x00186B9E): the SSE and x87 helpers of
the graphics library and the compiler's exception frame helper. The vector helpers are declared
where they are used (MGameGL.hpp: elementMul, ElementMulAdd, UnpackColourRGB, UnpackColour, ReciprocalEstimate;
GraphicsInitialize.hpp: FloatPow; DrawObjects.hpp: TriangleNormal).
*/

#ifndef SSEHELPERS_HPP
#define SSEHELPERS_HPP

#include "DrawObjects.hpp"

extern float g_floatResults[8];     // [.data] 0x00264BB4 (MMath.cpp): the scratch cells of the float returning helpers

#endif
