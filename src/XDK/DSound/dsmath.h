/* Vector, volume and pitch arithmetic. */
#ifndef DSOUND_DSMATH_H
#define DSOUND_DSMATH_H

typedef struct _VECTOR4
{
    float x;
    float y;
    float z;
    float w;
} VECTOR4;

// 10 to the power x, on the x87.
float ds_alog(const float x);

#define CHECKRANGE(value, min, max) \
    { if((value) < (min)) { (value) = (min); } else if((value) > (max)) { (value) = (max); } }

// A debug build has dsmath.cpp check the application's numbers; the retail library takes them as they are.
#define NormalizeFloat(a) (a)

namespace DirectSound
{
    namespace Math
    {
        double NormalizeVector3(D3DVECTOR *pdst, double x, double y, double z);
        float NormalizeVector3(D3DVECTOR *pdst, const D3DVECTOR *psrc);
        float NormalizeVector3(D3DVECTOR *pdst);

        double NormalizeVector2(D3DVECTOR *pdst, double x, double z);
        float NormalizeVector2(D3DVECTOR *pdst, const D3DVECTOR *psrc);
        float NormalizeVector2(D3DVECTOR *pdst);

        LONG RatioToPitch(float flRatio);

        VECTOR4 *Vec3Transform(VECTOR4 *pOut, const D3DVECTOR *pV, const D3DMATRIX *pM);
        D3DMATRIX *MatrixRotationAxis(D3DMATRIX *pOut, const D3DVECTOR *pV, float angle);

        // Index of the lowest set bit.
        static UINT __fastcall lsb(UINT x)
        {
            __asm
            {
                bsf eax, ecx
            }
        }

        static __declspec(naked) LONG FloatToLong(float x)
        {
            __asm
            {
                cvttss2si eax, [esp+4]
                ret 4
            }
        }

        __inline double MagnitudeVector3(double x, double y, double z)
        {
            return sqrt((x * x) + (y * y) + (z * z));
        }

        __inline float MagnitudeVector3(const D3DVECTOR *p)
        {
            return (float)sqrt((double)((p->x * p->x) + (p->y * p->y) + (p->z * p->z)));
        }

        __inline double MagnitudeVector2(double x, double z)
        {
            return sqrt((x * x) + (z * z));
        }

        __inline float MagnitudeVector2(const D3DVECTOR *p)
        {
            return (float)sqrt((p->x * p->x) + (p->z * p->z));
        }

        // The attenuation at a distance, in hundredths of a decibel: none below one meter.
        __inline LONG MetersToVolume(float x)
        {
            if(x >= 1.0f)
            {
                return FloatToLong(-2000.0f * (float)log10(x));
            }

            return DSBVOLUME_MAX;
        }

        // A power ratio in hundredths of a decibel.
        __inline LONG PowerToVolume(float x)
        {
            if(x <= 0.0f)
            {
                return DSBVOLUME_MIN;
            }
            else if(x >= 1.0f)
            {
                return DSBVOLUME_MAX;
            }
            else
            {
                return FloatToLong(1000.0f * (float)log10((double)x));
            }
        }
    }
}

#endif
