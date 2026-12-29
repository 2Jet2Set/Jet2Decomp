/* The library's own math, for it links no C runtime math. */
#ifndef D3D_MATH_HPP
#define D3D_MATH_HPP

namespace D3D {

LONG WINAPI FloatToLong(float x);
float WINAPI Cos(float x);
float WINAPI Exp(float x);
float WINAPI Log(float x);
float WINAPI JBInvSqrt(float x);
int WINAPI Inverse4x4(D3DMATRIX *inverse, CONST D3DMATRIX *src, BOOL bNormalize);
void WINAPI XformBy4x3(D3DVECTOR *res, CONST D3DVECTOR *v, float w, CONST D3DMATRIX *m);
void WINAPI NormalizeVector3(D3DVECTOR *v);
void WINAPI AddVectors3(D3DVECTOR *out, CONST D3DVECTOR *v1, CONST D3DVECTOR *v2);
void WINAPI ScaleVector3(D3DVECTOR *out, CONST D3DVECTOR *v1, float scale);
void WINAPI Explut(float n, float *l, float *m);
void WINAPI MatrixProduct4x4(D3DMATRIX *res, CONST D3DMATRIX *a, CONST D3DMATRIX *b);

D3DCONST D3DMATRIX g_IdentityMatrix =
{
    1.0f, 0.0f, 0.0f, 0.0f,
    0.0f, 1.0f, 0.0f, 0.0f,
    0.0f, 0.0f, 1.0f, 0.0f,
    0.0f, 0.0f, 0.0f, 1.0f,
};

inline LONG Round(float x)
{
    return FloatToLong(x + 0.5f);
}

inline void ReverseVector3(D3DVECTOR *out, CONST D3DVECTOR *v)
{
    out->x = -v->x;
    out->y = -v->y;
    out->z = -v->z;
}

}

#endif
