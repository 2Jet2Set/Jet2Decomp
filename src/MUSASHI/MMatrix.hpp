/* JSRF Decompilation: MUSASHI/MMatrix.hpp
The matrix library: a stack of matrices, on whose top matrix the functions work.
*/

#ifndef MMATRIX_HPP
#define MMATRIX_HPP

#include <xtl.h>

// A vector or a sphere
struct D3DVECTOR4 {
	float x, y, z, w;
};

struct Sphere {
	D3DVECTOR centre;
	float     radius;
};

// Address: 0x0022E5B0
extern D3DVECTOR4* g_lpMMatrix1Vector;

// Address: 0x0022E600
extern float * g_lpMMatrixLookAt;

extern float * * g_lplpCurrentMatrix;

struct SMVersion {
	union {
		DWORD m_dwVersion;
		struct {
			char unused;
			char m_cVersionMajor;
			WORD m_wVersionMinor;
		};
	};
};

struct SMMatrixExport {
	SMVersion     m_Version;
	float     * * m_lplpCurrentMatrix;
	float     *   m_lpMatrixStack;
};

// What TransformVertices works on: it reads three floats of a point and writes four
struct MGLTRANSFORMVERTICES {
	D3DVECTOR4 * m_lpDst;
	D3DVECTOR4 * m_lpSrc;
	DWORD        m_dwDstStrideBytes;
	DWORD        m_dwSrcStrideBytes;
};

struct MGLROTATE {
	D3DVECTOR axis;
	int       angle;
};

struct MGLQUATERNION {
	float w, x, y, z;
};

struct MGLSINCOS {
	float sin;
	float cos;
};

// Angles are whole numbers, 65536 to a full turn; this makes one of degrees
#define DEG(x) ((int)((x) * (65536.0f / 360.0f)))

void                   IdentityMatrix();
void        __fastcall LoadMatrix(D3DMATRIX * m);
void        __fastcall StoreMatrix(D3DMATRIX * out);
float *                GetCurrentMatrixPointer();
void        __fastcall PushMatrix();
void                   PushIdentityMatrix();
void        __fastcall PopMatrix() throw();
void                   Translate(float x, float y, float z);
void        __fastcall TranslateCoord(D3DVECTOR * v);
void        __fastcall TranslateNegativeCoord(D3DVECTOR * v);
void        __fastcall TransformVertex(D3DVECTOR * out, D3DVECTOR * v);
void        __fastcall TransformVertices(MGLTRANSFORMVERTICES * srcDst, DWORD n);
void        __fastcall TransformNormal(D3DVECTOR * out, D3DVECTOR * v);
void        __fastcall RotateCoord(int * angles, int unused);
void        __fastcall Rotate(MGLROTATE * rotation);
void        __fastcall MultiMatrix(D3DMATRIX * m);
void        __fastcall MultiMatrixReverse(D3DMATRIX * m);
void        __fastcall LookAt(D3DVECTOR * from, D3DVECTOR * to, int angle);
void                   Scale(float x, float y, float z);
void        __fastcall ScaleCoord(float * v);
void                   ProportionalScale(float a);
void        __fastcall RotateX(int angle);
void        __fastcall RotateY(int angle);
void        __fastcall RotateZ(int angle);
void                   IdentityRotate();
void        __fastcall GetTranslate(D3DVECTOR * out);
void        __fastcall SetTranslate(float * v);
void                   InverseMatrix();
void                   TransposeMatrix();
void                   TranslateX(float a);
void                   TranslateY(float a);
void                   TranslateZ(float a);
HRESULT     __stdcall  MMatrix_Initialize(DWORD dwMatrixCount);
void        __stdcall  MMatrix_Uninitialize();
SMVersion * __stdcall  MMatrix_ExportLibrary();
DWORD       __stdcall  MMatrix_ImportLibrary(SMMatrixExport *lpState);
void        __fastcall RotateQuaternion(MGLQUATERNION * q);
void                   ScaleX(float a);
void                   ScaleY(float a);
void                   ScaleZ(float a);
void                   GetRotationCoord(int * out, int ignored);

#endif
