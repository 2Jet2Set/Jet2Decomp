// CompileFlags: /O1giy /Ob2 /GF /Gz /Gy
/* Copyright (C) 2000 Microsoft Corporation. All Rights Reserved.
   DirectSound HRTF code. CHrtfSource::Calculate3d dispatches on the parameter mask
   through a table of seven functions, which CHrtfSource::SetAlgorithm_FullHrtf fills
   with CFullHrtfSource's; the filter lookup is reached through an eighth pointer. */
#include "dsoundi.h"

using namespace DirectSound;

// Address: 0x001BA080
LPFNHRTFCALC CHrtfSource::m_apfnCalculate[7] = { 0 };
// Address: 0x001BA09C
LPFNGETHRTFFILTERPAIR CHrtfSource::m_pfnGetFilterPair = 0;

// Address: 0x001A0F3D
// Status: matching
// DirectSound::Math::FloatToLong, static in dsmath.h: the copy this object keeps.

// Address: 0x001A0F46
// Status: matching
// DirectSound::Math::MagnitudeVector3, inline in dsmath.h: the copy this object keeps.

// Address: 0x001A0F6D
// Status: matching
// DirectSound::Math::MetersToVolume, inline in dsmath.h: the copy this object keeps.

// Address: 0x001A0F9C
// Status: matching
// DirectSound::Math::PowerToVolume, inline in dsmath.h: the copy this object keeps.

// Address: 0x001A0FE3
// Status: matching
// DirectSound::CHrtfSource::GetHrtfFilterPair, inline in hrtf.h: the copy this object keeps.

// The listener starts out facing along the x axis.
// Address: 0x001A1005
// Status: matching
CHrtfListener::CHrtfListener(const DS3DLISTENER &Params)
    : m_3dParams(Params)
{
    m_vNormOrient.x = 1.0f;
    m_vNormOrient.y = 0.0f;
    m_vNormOrient.z = 0.0f;
}

// Recomputes the listener's orientation normal (front x top) when the orientation
// changed. 4134 has no pan algorithm and no speaker transform.
// Address: 0x001A101F
// Status: matching
void CHrtfListener::Calculate3d(DWORD dwParameterMask)
{
    if(dwParameterMask & DS3DPARAM_LISTENER_ORIENTATION)
    {
        m_vNormOrient.x = (m_3dParams.vOrientFront.z * m_3dParams.vOrientTop.y) - (m_3dParams.vOrientFront.y * m_3dParams.vOrientTop.z);
        m_vNormOrient.y = (m_3dParams.vOrientFront.x * m_3dParams.vOrientTop.z) - (m_3dParams.vOrientFront.z * m_3dParams.vOrientTop.x);
        m_vNormOrient.z = (m_3dParams.vOrientFront.y * m_3dParams.vOrientTop.x) - (m_3dParams.vOrientFront.x * m_3dParams.vOrientTop.y);
    }
}

// Address: 0x001A7808
const HRTFSOURCE CHrtfSource::m_Default3dData = { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 0.0, 0.0f, 0.0f, 0.0f };

// Address: 0x001A7838
const HRTFVOICE CHrtfSource::m_Default3dVoiceData = { 0, 0, 0, 0, 0, { 0, 0 } };

// Address: 0x001A105E
// Status: matching
CHrtfSource::CHrtfSource(const CHrtfListener &Listener, const DS3DSOURCEPARAMS &Params)
    : m_Listener(Listener), m_3dParams(Params)
{
    m_3dData = m_Default3dData;
    m_3dVoiceData = m_Default3dVoiceData;
}

// Runs the calculations selected by the parameter mask.
// Address: 0x001A108E
// Status: matching
void CHrtfSource::Calculate3d(DWORD dwParameterMask)
{
    if(dwParameterMask & MCPX_3DCALC_NORMPOS)
    {
        m_apfnCalculate[0](this);
    }

    if(dwParameterMask & MCPX_3DCALC_LEFTRIGHT)
    {
        m_apfnCalculate[1](this);
    }

    if(dwParameterMask & MCPX_3DCALC_DISTANCE)
    {
        m_apfnCalculate[2](this);
    }

    if(dwParameterMask & MCPX_3DCALC_DIRECTION)
    {
        m_apfnCalculate[3](this);
    }

    if(dwParameterMask & MCPX_3DCALC_CONEVOLUME)
    {
        m_apfnCalculate[4](this);
    }

    if(dwParameterMask & MCPX_3DCALC_FRONTREAR)
    {
        m_apfnCalculate[5](this);
    }

    if(dwParameterMask & MCPX_3DCALC_DOPPLER)
    {
        m_apfnCalculate[6](this);
    }
}

// Calculates the normalized source position and its distance. A head relative
// source is already relative to the listener.
// Address: 0x001A10EF
// Status: matching
void CFullHrtfSource::CalcNormPos(CHrtfSource *pSource)
{
    const DS3DBUFFER &Source = pSource->m_3dParams.HrtfParams;

    if(DS3DMODE_NORMAL == Source.dwMode)
    {
        pSource->m_3dData.vNormPos.x = Source.vPosition.x - pSource->m_Listener.m_3dParams.vPosition.x;
        pSource->m_3dData.vNormPos.y = Source.vPosition.y - pSource->m_Listener.m_3dParams.vPosition.y;
        pSource->m_3dData.vNormPos.z = Source.vPosition.z - pSource->m_Listener.m_3dParams.vPosition.z;
    }
    else
    {
        pSource->m_3dData.vNormPos = Source.vPosition;
    }

    pSource->m_3dData.dMagPos = Math::NormalizeVector3(&pSource->m_3dData.vNormPos);
}

// Calculates the azimuth and elevation of the source relative to the listener's
// orientation and looks up the filter pair.
// Address: 0x001A113B
// Status: matching
void CFullHrtfSource::CalcLeftRightGains(CHrtfSource *pSource)
{
    const CHrtfListener &Listener = pSource->m_Listener;
    HRTFSOURCE &Data = pSource->m_3dData;
    float PdotT;
    float absPdotT;
    float magnitude;
    float absPdotF;
    float absPdotR;

    Data.vPDot.z = (Listener.m_3dParams.vOrientFront.x * Data.vNormPos.x) + (Listener.m_3dParams.vOrientFront.z * Data.vNormPos.z) + (Listener.m_3dParams.vOrientFront.y * Data.vNormPos.y);
    Data.vPDot.x = (Listener.m_vNormOrient.x * Data.vNormPos.x) + (Listener.m_vNormOrient.z * Data.vNormPos.z) + (Listener.m_vNormOrient.y * Data.vNormPos.y);
    Data.vPDot.y = 0.0f;

    if(Data.dMagPos != 0.0)
    {
        PdotT = (Listener.m_3dParams.vOrientTop.x * Data.vNormPos.x) + (Listener.m_3dParams.vOrientTop.z * Data.vNormPos.z) + (Listener.m_3dParams.vOrientTop.y * Data.vNormPos.y);
        absPdotT = fabsf(PdotT);

        magnitude = (float)sqrt((double)(float)((Data.vPDot.x * Data.vPDot.x) + (Data.vPDot.z * Data.vPDot.z)));

        if(absPdotT < magnitude)
        {
            Data.flElevation = absPdotT / magnitude * 45.0f;
        }
        else
        {
            Data.flElevation = 90.0f - (magnitude / absPdotT * 45.0f);
        }

        if(PdotT < 0.0f)
        {
            Data.flElevation = -Data.flElevation;
        }
    }
    else
    {
        Data.flElevation = 0.0f;
    }

    if(Data.dMagPos != 0.0)
    {
        absPdotF = fabsf(Data.vPDot.z);
        absPdotR = fabsf(Data.vPDot.x);

        if(absPdotF > absPdotR)
        {
            Data.flAzimuth = absPdotR / absPdotF * 45.0f;
        }
        else if(absPdotR == 0.0f)
        {
            Data.flAzimuth = 0.0f;
        }
        else
        {
            Data.flAzimuth = 90.0f - (absPdotF / absPdotR * 45.0f);
        }
    }
    else
    {
        Data.flAzimuth = 0.0f;
    }

    if(Data.vPDot.z < 0.0f)
    {
        Data.flAzimuth = 180.0f - Data.flAzimuth;
    }

    if(Data.vPDot.x < 0.0f)
    {
        Data.flAzimuth = -Data.flAzimuth;
    }

    pSource->GetHrtfFilterPair();
}

// Distance attenuation. As the XBE has it: beyond MaxDistance the attenuation is
// 1 + rolloff * (MaxDistance / MinDistance - 1), inside it rolloff * distance /
// MinDistance with no added one.
// Each branch makes its own call; VC7 merges the call tails into the first.
// Address: 0x001A128B
// Status: matching
void CFullHrtfSource::CalcDistanceVolume(CHrtfSource *pSource)
{
    const DS3DBUFFER &Source = pSource->m_3dParams.HrtfParams;
    float flRolloffFactor = pSource->m_Listener.m_3dParams.flRolloffFactor * Source.flRolloffFactor;

    if((Source.flMinDistance >= pSource->m_3dData.dMagPos) || !(flRolloffFactor > 0.0f))
    {
        pSource->m_3dVoiceData.lDistanceVolume = 0;
    }
    else
    {
        if(Source.flMaxDistance <= pSource->m_3dData.dMagPos)
        {
            pSource->m_3dVoiceData.lDistanceVolume = Math::MetersToVolume((Source.flMaxDistance / Source.flMinDistance - 1.0f) * flRolloffFactor + 1.0f);
            return;
        }

        pSource->m_3dVoiceData.lDistanceVolume = Math::MetersToVolume((float)pSource->m_3dData.dMagPos / Source.flMinDistance * flRolloffFactor);
    }
}

// Angle between the source direction and the cone orientation.
// Address: 0x001A12FD
// Status: matching
// The original loads the normalized position first for CplusP.y/z (fld n; fadd cone)
// and the cone term first for x. Source operand order does not change it; reading y and z
// into locals does (so does constructing CplusP from the three sums, as a D3DXVECTOR3
// constructor would).
void CFullHrtfSource::CalcDirection(CHrtfSource *pSource)
{
    const DS3DBUFFER &Source = pSource->m_3dParams.HrtfParams;
    const D3DVECTOR &vNormPos = pSource->m_3dData.vNormPos;
    float absCplusP;
    float absCminusP;
    D3DVECTOR CplusP;
    D3DVECTOR CminusP;

    CminusP.x = Source.vConeOrientation.x - vNormPos.x;
    CminusP.y = Source.vConeOrientation.y - vNormPos.y;
    CminusP.z = Source.vConeOrientation.z - vNormPos.z;

    absCminusP = Math::MagnitudeVector3(&CminusP);

    CplusP.x = Source.vConeOrientation.x + vNormPos.x;
    float y = vNormPos.y;
    CplusP.y = Source.vConeOrientation.y + y;
    float z = vNormPos.z;
    CplusP.z = Source.vConeOrientation.z + z;

    absCplusP = Math::MagnitudeVector3(&CplusP);

    if(absCplusP < absCminusP)
    {
        pSource->m_3dData.flThetaS = 4.0f * (absCplusP / absCminusP * 45.0f);
    }
    else
    {
        pSource->m_3dData.flThetaS = 4.0f * (90.0f - (absCminusP / absCplusP * 45.0f));
    }
}

// Volume from the sound cone.
// Address: 0x001A1394
// Status: matching
void CFullHrtfSource::CalcConeVolume(CHrtfSource *pSource)
{
    const DS3DBUFFER &Source = pSource->m_3dParams.HrtfParams;

    if(pSource->m_3dData.flThetaS <= (float)Source.dwInsideConeAngle)
    {
        pSource->m_3dVoiceData.lConeVolume = 0;
    }
    else if((Source.dwInsideConeAngle < Source.dwOutsideConeAngle) && (pSource->m_3dData.flThetaS >= (float)Source.dwOutsideConeAngle))
    {
        pSource->m_3dVoiceData.lConeVolume = Source.lConeOutsideVolume;
    }
    else
    {
        pSource->m_3dVoiceData.lConeVolume = Math::FloatToLong((pSource->m_3dData.flThetaS - (float)Source.dwInsideConeAngle) * Source.lConeOutsideVolume / (float)max(1, Source.dwOutsideConeAngle - Source.dwInsideConeAngle));
    }
}

// Front and rear gains: all front without surround, otherwise a crossfade by azimuth
// and elevation.
// Address: 0x001A1422
// Status: matching
// The distance is one product as (where the magnitude is a float):
// the (float) conversion of the double magnitude keeps it the first operand loaded.
void CFullHrtfSource::CalcFrontRearGains(CHrtfSource *pSource)
{
    const DS3DBUFFER &Source = pSource->m_3dParams.HrtfParams;
    const CHrtfListener &Listener = pSource->m_Listener;

    if(Listener.m_fSurround)
    {
        float flDistance = (float)pSource->m_3dData.dMagPos * Source.flDistanceFactor * Listener.m_3dParams.flDistanceFactor;
        float flFactor = 0.5f * (1.0f + (fabsf(pSource->m_3dData.flAzimuth) * (1.0f / 90.0f) - 1.0f) * (1.0f - fabsf(pSource->m_3dData.flElevation) * (1.0f / 90.0f)));

        flFactor *= 2.0f;
        flFactor -= 0.5f;

        if(flFactor > 1.0f)
        {
            flFactor = 1.0f;
        }
        else if(flFactor < 0.0f)
        {
            flFactor = 0.0f;
        }

        if(flDistance < 0.5f)
        {
            flFactor = 0.5f + (flFactor - 0.5f) * flDistance / 2.0f;
        }

        pSource->m_3dVoiceData.lFrontVolume = Math::PowerToVolume(1.0f - flFactor);
        pSource->m_3dVoiceData.lRearVolume = Math::PowerToVolume(flFactor);
    }
    else
    {
        pSource->m_3dVoiceData.lFrontVolume = 0;
        pSource->m_3dVoiceData.lRearVolume = DSBVOLUME_MIN;
    }
}

// Doppler pitch from the radial velocity.
// Address: 0x001A14F9
// Status: matching
void CFullHrtfSource::CalcDoppler(CHrtfSource *pSource)
{
    static const float flSpeedOfSound = 342.0f;
    const DS3DBUFFER &Source = pSource->m_3dParams.HrtfParams;
    const DS3DLISTENER &Listener = pSource->m_Listener.m_3dParams;
    const D3DVECTOR &vNormPos = pSource->m_3dData.vNormPos;
    float flVelocity;

    flVelocity = (Source.vVelocity.z - Listener.vVelocity.z) * vNormPos.z + (Source.vVelocity.y - Listener.vVelocity.y) * vNormPos.y + (Source.vVelocity.x - Listener.vVelocity.x) * vNormPos.x;
    flVelocity *= Source.flDopplerFactor;
    flVelocity *= Listener.flDopplerFactor;
    flVelocity *= Source.flDistanceFactor;
    flVelocity *= Listener.flDistanceFactor;

    if(!flVelocity)
    {
        pSource->m_3dVoiceData.lDopplerPitch = 0;
    }
    else if(flVelocity >= flSpeedOfSound)
    {
        pSource->m_3dVoiceData.lDopplerPitch = DSBPITCH_MIN;
    }
    else if(flVelocity <= -flSpeedOfSound)
    {
        pSource->m_3dVoiceData.lDopplerPitch = 4096;
    }
    else
    {
        pSource->m_3dVoiceData.lDopplerPitch = Math::RatioToPitch(1.0f - flVelocity / flSpeedOfSound);
    }
}

// Looks up the pair of 31-tap filters for an azimuth and elevation. The table has 3
// degrees of azimuth and 6 degrees of elevation granularity; with surround the rear
// azimuths fold to the front.
// Address: 0x001A1597
// Status: matching
void CFullHrtfSource::GetHrtfFilterPair(FLOAT flAzimuth, FLOAT flElevation, BOOL fSurround, LPHRTFFILTERPAIR pFilterPair)
{
    static const FIRFILTER8 aFilters[] =
    {
#include "hrtffull.flt"
    };

    static const WORD awFilterIndex[180 / 3 + 1][180 / 6 + 1] =
    {
#include "hrtffull.idx"
    };

    static const int nElevationInnerLimit = 30;
    static const int nElevationOuterLimit = 60;
    int nElevation;
    int nAbsElevation;
    float flAbsAzimuth;
    int nAzimuth;
    int nIndex;

    if(flElevation >= 0.f)
    {
        nElevation = Math::FloatToLong(flElevation + 3.f) / 6 * 6;
    }
    else
    {
        nElevation = Math::FloatToLong(flElevation - 3.f) / 6 * 6;
    }

    nAbsElevation = abs(nElevation);

    flAbsAzimuth = fabsf(flAzimuth);

    if(90 == nAbsElevation)
    {
        nAzimuth = 0;
    }
    else if(nAbsElevation > nElevationOuterLimit)
    {
        nAzimuth = Math::FloatToLong(flAbsAzimuth + 6.f) / 12 * 12;
    }
    else if(nAbsElevation > nElevationInnerLimit)
    {
        nAzimuth = Math::FloatToLong(flAbsAzimuth + 3.f) / 6 * 6;
    }
    else
    {
        nAzimuth = Math::FloatToLong(flAbsAzimuth + 1.5f) / 3 * 3;
    }

    if(fSurround)
    {
        if(nAzimuth > 90)
        {
            nAzimuth = 180 - nAzimuth;
        }
    }

    nAzimuth /= 3;

    nElevation += 90;
    nElevation /= 6;

    if(nAzimuth >= NUMELMS(awFilterIndex))
    {
        nAzimuth = 0;
    }

    if(nElevation >= NUMELMS(awFilterIndex[0]))
    {
        nElevation = 0;
    }

    nIndex = awFilterIndex[nAzimuth][nElevation];

    if(flAzimuth >= 0)
    {
        pFilterPair->pLeftFilter = &aFilters[nIndex];
        pFilterPair->pRightFilter = &aFilters[nIndex + 1];
    }
    else
    {
        pFilterPair->pRightFilter = &aFilters[nIndex];
        pFilterPair->pLeftFilter = &aFilters[nIndex + 1];
    }
}
