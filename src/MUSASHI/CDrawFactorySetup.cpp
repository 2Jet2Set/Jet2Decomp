/* JSRF Decompilation: MUSASHI/CDrawFactorySetup.cpp
The registry of the drawing objects, and Setup and Shutdown of their maker. Setup has eight steps, one for each part of the
drawing code, of which the first and the third (the shadow volumes) have code in this build.
*/
#include "fold_CDrawFactorySetup.h"
#include "DrawObjects.hpp"

// Address: 0x00265110
CMGameGL * g_drawGraphics = 0;

// Address: 0x00265114
CDrawFactory * g_setupDrawFactory = 0;

// Address: 0x00265118
void * g_sinCosTable = 0;

// Address: 0x0026511C
void * g_currentMatrixSlot = 0;

// Address: 0x00265120
void * * g_registry = 0;

// Address: 0x00265124
UINT g_registryCapacity = 0;

// Address: 0x00159E20
// Status: matching
// Releases what is still in the registry, until nobody has it.
void __stdcall ReleaseRegistry(void * node) {
	if (g_registryCapacity != 0) {
		for (UINT i = 0; i < g_registryCapacity; i++) {
			if (g_registry[i] != NULL) {
				IUnknown * object;
				do {
					object = (IUnknown *)g_registry[i];
				} while (object->Release() != 0);
				g_registry[i] = NULL;
			}
		}
		if (g_registry != NULL) {
			GlobalFree(g_registry);
			g_registry = NULL;
			g_registryCapacity = 0;
		}
	}
}

// Address: 0x00159E90
// Status: matching
// The result is 1 without a registry, here and in RemoveFromRegistry.
HRESULT __stdcall AddToRegistry(void * node, void * self) {
	if (g_registryCapacity != 0) {
		void * * grown;
		do {
			for (UINT i = 0; i < g_registryCapacity; i++) {
				if (g_registry[i] == NULL) {
					g_registry[i] = self;
					return 0;
				}
			}
			grown = (void * *)GlobalAlloc(GPTR, (g_registryCapacity + 0x200) * sizeof(void *));
			memcpy(grown, g_registry, g_registryCapacity * sizeof(void *));
			GlobalFree(g_registry);
			g_registry = grown;
			g_registryCapacity += 0x200;
		} while (grown != NULL);
		return E_OUTOFMEMORY;
	}
	return 1;
}

// Address: 0x00159F30
// Status: matching
HRESULT __stdcall RemoveFromRegistry(void * node, void * self) {
	UINT count = g_registryCapacity;
	if (count != 0) {
		for (UINT i = 0; i < count; i++) {
			if (g_registry[i] == self) {
				g_registry[i] = NULL;
				return 0;
			}
		}
		return E_NOINTERFACE;
	}
	return 1;
}

// Address: 0x00159F80
// Status: matching
// Gets the libraries of the graphics object and makes the registry.
HRESULT __stdcall SetGraphicsObject(void * node, CMGameGL * graphics, CDrawFactory * com) {
	HRESULT res = MMath_ImportLibrary((SMMathExport *)graphics->ExportLibrary(eLIBRARY_MATH));
	if (res >= 0) {
		res = MMatrix_ImportLibrary((SMMatrixExport *)graphics->ExportLibrary(eLIBRARY_MATRIX));
		if (res >= 0) {
			void * * registry = (void * *)GlobalAlloc(GPTR, 0x200 * sizeof(void *));
			if (registry != NULL) {
				g_registry = registry;
				g_registryCapacity = 0x200;
				g_drawGraphics = graphics;
				g_setupDrawFactory = com;
				g_sinCosTable = ((SMMathExport *)graphics->ExportLibrary(eLIBRARY_MATH))->m_lpSinCosTable;
				g_currentMatrixSlot = ((SMMatrixExport *)graphics->ExportLibrary(eLIBRARY_MATRIX))->m_lplpCurrentMatrix;
				return 0;
			}
			res = E_OUTOFMEMORY;
			ReleaseRegistry(node);
		}
	}
	return res;
}

// When a step fails it and those before it are undone in reverse.
// Address: 0x0015A020
// Status: matching
HRESULT __stdcall CDrawFactory::Setup(CMGameGL * graphics) {
	HRESULT res;
	if (graphics != NULL) {
		res = SetGraphicsObject(&this->refCnt, graphics, this);
		if (res >= 0) {
			res = InitDrawPart2(this);
			if (res >= 0) {
				res = InitShadowLight(this);
				if (res >= 0) {
					res = InitDrawPart4(this);
					if (res >= 0) {
						res = InitDrawPart5(this);
						if (res >= 0) {
							res = InitDrawPart6(this);
							if (res >= 0) {
								res = InitDrawPart7(this);
								if (res >= 0) {
									res = InitDrawPart8(this);
									if (res >= 0) {
										return 0;
									}
									ReleaseDrawPart8(this);
								}
								ReleaseDrawPart7(this);
							}
							ReleaseDrawPart6(this);
						}
						ReleaseDrawPart5(this);
					}
					ReleaseDrawPart4(this);
				}
				ReleaseShadowShader(this);
			}
			ReleaseDrawPart2(this);
		}
		ReleaseRegistry(&this->refCnt);
		g_drawGraphics = NULL;
		g_setupDrawFactory = NULL;
		g_sinCosTable = NULL;
		g_currentMatrixSlot = NULL;
		return res;
	}
	return E_INVALIDARG;
}

// Address: 0x0015A110
// Status: matching
void __stdcall CDrawFactory::Shutdown() {
	ReleaseDrawPart8(this);
	ReleaseDrawPart7(this);
	ReleaseDrawPart6(this);
	ReleaseDrawPart5(this);
	ReleaseDrawPart4(this);
	ReleaseShadowShader(this);
	ReleaseDrawPart2(this);
	ReleaseRegistry(&this->refCnt);
	g_drawGraphics = NULL;
	g_setupDrawFactory = NULL;
	g_sinCosTable = NULL;
	g_currentMatrixSlot = NULL;
}
