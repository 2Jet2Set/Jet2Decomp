/* JSRF Decompilation: MUSASHI/VertexFormat.hpp
The size of a vertex of a flexible vertex format (DeviceSetup.cpp): an empty base of the buffers and of the shaders'
declarations. */

#ifndef VERTEXFORMAT_HPP
#define VERTEXFORMAT_HPP

#include <xtl.h>

struct VertexFormat {
	DWORD   GetVertexSize(DWORD format);
};

#endif
