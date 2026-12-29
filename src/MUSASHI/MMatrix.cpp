/* JSRF Decompilation: MUSASHI/MMatrix.cpp
The matrix library: a stack of matrices, on whose top matrix the functions work.

The functions that are not __stdcall are assembly, in MatrixStack.asm and MatrixQuaternions.asm; the fill between them is
the assembler's. Only they read the constants here.
*/

#pragma code_seg("MMATRIX")

#include <stddef.h>
#include <xtl.h>
#include "MMatrix.hpp"

// Address: 0x001E0ED0
extern __declspec(align(16)) float const g_zeroVector[4] = { 0.0f, 0.0f, 0.0f, 0.0f };

// Address: 0x001E0EE0
// The bits of -0.0f: the compiler makes a positive zero of the literal.
extern __declspec(align(16)) DWORD const g_fNegZeros[] = { 0x80000000, 0x80000000, 0x80000000, 0x80000000 };

// Address: 0x001E0EF0
extern float const g_fThrees[] = { 3.3333f, 0.3f };

// Address: 0x00264BD8
float g_MMatrixScratchVectors[2][4] = {0};

// Address: 0x00264BF8
SMMatrixExport g_MMatrixExport = {0};

extern MGLSINCOS * s_lpSinCosTable;

// Address: 0x00264C04
float * * g_lplpCurrentMatrix = {0};

// Address: 0x00264C08
float * g_lpMatrixStackBase = 0;

// Address: 0x00264C0C
float * g_lpMatrixStackAllocation = 0;

// Address: 0x00264C10
float * g_lpMatrixStackHead = 0;

// Address: 0x001BB690
// Status: matching
HRESULT __stdcall MMatrix_Initialize(DWORD dwMatrixCount) {
// Makes a stack of at least so many matrices, all identities, with two for the assembly's own use below it.
	DWORD  i    = (dwMatrixCount + 1) & 0xFFFFFFFE; // Round up
	FLOAT *mats = (FLOAT *)VirtualAlloc(
		NULL,
		(i + 2) * (sizeof *mats) * 16,
		MEM_COMMIT|MEM_RESERVE,
		PAGE_READWRITE
	);
	if (mats != NULL) {
		FLOAT *mat = mats + 2 * 16;

		for (; i > 0; i--) {
			FLOAT *entry = mat;

			for (DWORD j = 0; j < 16; j++) {
				*entry  = 0;
				entry  += 1;
			}

			mat[15] = 1;
			mat[10] = 1;
			mat[ 5] = 1;
			mat[ 0] = 1;
			mat += 16;
		}

		g_lpMatrixStackAllocation = mats;
		g_lpMatrixStackHead       = mats + 32;
		g_lpMatrixStackBase       = mats;
		g_lplpCurrentMatrix       = &g_lpMatrixStackHead;

		return ERROR_SUCCESS;
	}

	return E_OUTOFMEMORY;
}

// Address: 0x001BB720
// Status: matching
void __stdcall MMatrix_Uninitialize() {
	if (g_lpMatrixStackAllocation != NULL) {
		VirtualFree(g_lpMatrixStackAllocation, 0, MEM_RELEASE);
		g_lpMatrixStackAllocation = NULL;
	}

	g_lpMatrixStackBase = NULL;
	g_lplpCurrentMatrix = NULL;
}

// Address: 0x001BB750
// Status: matching
SMVersion * __stdcall MMatrix_ExportLibrary() {
	g_MMatrixExport.m_lplpCurrentMatrix = g_lplpCurrentMatrix;
	g_MMatrixExport.m_Version.m_dwVersion = 0x200;
	g_MMatrixExport.m_lpMatrixStack = g_lpMatrixStackBase;
	return &g_MMatrixExport.m_Version;
}

// Address: 0x001BB780
// Status: matching
DWORD __stdcall MMatrix_ImportLibrary(SMMatrixExport * lpState) {
// Takes the stack of another copy of the library, if that has the version of this one.
	if (lpState->m_Version.m_wVersionMinor == 0) {
		if ((lpState->m_Version).m_cVersionMajor == 2) {
			g_lplpCurrentMatrix = lpState->m_lplpCurrentMatrix;
			g_lpMatrixStackBase = lpState->m_lpMatrixStack;
			return S_OK;
		} else return E_FAIL;
	} else return E_UNEXPECTED;

}
