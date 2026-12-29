/* JSRF Decompilation: MUSASHI/dinput.h
DirectInput 8 as far as MUSASHI uses it, under the names and with the layouts of DirectX 8's dinput.h: the XDK has no
DirectInput. CDirectInput8 and CGamepad implement its interfaces over XInput, and the input library (CMGameInput8,
CInputDevice) sits on them as it does on a PC's. Ids go by pointer, as in the header's declarations for C. */

#ifndef MUSASHI_DINPUT_H
#define MUSASHI_DINPUT_H

#include <xtl.h>

#define DIRECTINPUT_VERSION 0x0800

#define DIERR_OLDDIRECTINPUTVERSION 0x8007047EL
#define DIERR_NOTFOUND              0x80070002L
#define DIERR_OBJECTNOTFOUND        0x800710D8L
#define DIERR_NOTINITIALIZED        0x800401F0L

#define DIDEVTYPE_MOUSE      2
#define DIDEVTYPE_KEYBOARD   3
#define DIDEVTYPE_JOYSTICK   4
#define DI8DEVTYPE_MOUSE     0x12
#define DI8DEVTYPE_KEYBOARD  0x13
#define DI8DEVTYPE_JOYSTICK  0x14
#define GET_DIDEVICE_TYPE(dwDevType)  LOBYTE(dwDevType)

#define DIEDFL_ATTACHEDONLY  0x00000001

#define DISCL_EXCLUSIVE      0x00000001
#define DISCL_NONEXCLUSIVE   0x00000002
#define DISCL_FOREGROUND     0x00000004

#define DI_DEGREES           100

// ---- effects ----

#define DIEFF_OBJECTOFFSETS  0x00000002
#define DIEFF_CARTESIAN      0x00000010
#define DIEFF_POLAR          0x00000020
#define DIEB_NOTRIGGER       0xFFFFFFFF
#define DI_FFNOMINALMAX      10000

struct DICONSTANTFORCE {
	LONG lMagnitude;
};

struct DIRAMPFORCE {
	LONG lStart;
	LONG lEnd;
};

struct DIPERIODIC {
	DWORD dwMagnitude;
	LONG  lOffset;
	DWORD dwPhase;
	DWORD dwPeriod;
};

struct DICONDITION {
	LONG  lOffset;
	LONG  lPositiveCoefficient;
	LONG  lNegativeCoefficient;
	DWORD dwPositiveSaturation;
	DWORD dwNegativeSaturation;
	LONG  lDeadBand;
};

struct DIENVELOPE;

struct DIEFFECT {
	DWORD   dwSize;                   // 0x38
	DWORD   dwFlags;                  // DIEFF_*
	DWORD   dwDuration;               // microseconds
	DWORD   dwSamplePeriod;
	DWORD   dwGain;
	DWORD   dwTriggerButton;
	DWORD   dwTriggerRepeatInterval;
	DWORD   cAxes;
	DWORD * rgdwAxes;
	LONG *  rglDirection;
	DIENVELOPE * lpEnvelope;
	DWORD   cbTypeSpecificParams;
	void *  lpvTypeSpecificParams;
	DWORD   dwStartDelay;
};

struct DIEFFESCAPE;

struct __declspec(novtable) IDirectInputEffect {
	virtual HRESULT __stdcall QueryInterface(REFIID riid, void * * ppvObj) = 0;
	virtual ULONG   __stdcall AddRef() = 0;
	virtual ULONG   __stdcall Release() = 0;
	virtual HRESULT __stdcall Initialize(HINSTANCE hinst, DWORD dwVersion, REFGUID rguid) = 0;
	virtual HRESULT __stdcall GetEffectGuid(GUID * pguid) = 0;
	virtual HRESULT __stdcall GetParameters(DIEFFECT * peff, DWORD dwFlags) = 0;
	virtual HRESULT __stdcall SetParameters(const DIEFFECT * peff, DWORD dwFlags) = 0;
	virtual HRESULT __stdcall Start(DWORD dwIterations, DWORD dwFlags) = 0;
	virtual HRESULT __stdcall Stop() = 0;
	virtual HRESULT __stdcall GetEffectStatus(DWORD * pdwFlags) = 0;
	virtual HRESULT __stdcall Download() = 0;
	virtual HRESULT __stdcall Unload() = 0;
	virtual HRESULT __stdcall Escape(DIEFFESCAPE * pesc) = 0;
};

// ---- devices ----

struct DIDEVCAPS {
	DWORD dwSize;                     // 0x2C
	DWORD dwFlags;
	DWORD dwDevType;
	DWORD dwAxes;
	DWORD dwButtons;
	DWORD dwPOVs;
	DWORD dwFFSamplePeriod;
	DWORD dwFFMinTimeResolution;
	DWORD dwFirmwareRevision;
	DWORD dwHardwareRevision;
	DWORD dwFFDriverVersion;
};

// The type of an object: what it is, and its number in the bits above.
#define DIDFT_ALL              0x00000000
#define DIDFT_AXIS             0x00000003
#define DIDFT_BUTTON           0x0000000C
#define DIDFT_POV              0x00000010
#define DIDFT_MAKEINSTANCE(n)  ((WORD)(n) << 8)
#define DIDFT_GETTYPE(n)       LOBYTE(n)
#define DIDFT_GETINSTANCE(n)   LOWORD((n) >> 8)

// The way a device reports: the offset of each of its objects in the state.
struct DIOBJECTDATAFORMAT {
	const GUID * pguid;
	DWORD dwOfs;
	DWORD dwType;                     // DIDFT_*
	DWORD dwFlags;
};

#define DIDF_ABSAXIS  0x00000001

struct DIDATAFORMAT {
	DWORD dwSize;                     // 0x18
	DWORD dwObjSize;
	DWORD dwFlags;
	DWORD dwDataSize;
	DWORD dwNumObjs;
	DIOBJECTDATAFORMAT * rgodf;
};

// A button or an axis of a device.
struct DIDEVICEOBJECTINSTANCE {
	DWORD dwSize;                     // 0x13C
	GUID  guidType;
	DWORD dwOfs;
	DWORD dwType;                     // DIDFT_*
	DWORD dwFlags;
	char  tszName[MAX_PATH];
	DWORD dwFFMaxForce;
	DWORD dwFFForceResolution;
	WORD  wCollectionNumber;
	WORD  wDesignatorIndex;
	WORD  wUsagePage;
	WORD  wUsage;
	DWORD dwDimension;
	WORD  wExponent;
	WORD  wReserved;
};
typedef BOOL (__stdcall * LPDIENUMDEVICEOBJECTSCALLBACK)(const DIDEVICEOBJECTINSTANCE * lpddoi, void * pvRef);

struct DIDEVICEINSTANCE {
	DWORD dwSize;                     // 0x244
	GUID  guidInstance;
	GUID  guidProduct;
	DWORD dwDevType;
	char  tszInstanceName[MAX_PATH];
	char  tszProductName[MAX_PATH];
	GUID  guidFFDriver;
	WORD  wUsagePage;
	WORD  wUsage;
};

// The properties. An id below 0x10000 is a number, not a pointer.
#define MAKEDIPROP(prop)     (*(const GUID *)(prop))
#define DIPROP_GRANULARITY   MAKEDIPROP(3)
#define DIPROP_RANGE         MAKEDIPROP(4)
#define DIPROP_DEADZONE      MAKEDIPROP(5)

// What dwObj of a property's header is
#define DIPH_DEVICE    0
#define DIPH_BYOFFSET  1
#define DIPH_BYID      2

struct DIPROPHEADER {
	DWORD dwSize;
	DWORD dwHeaderSize;               // 0x10
	DWORD dwObj;
	DWORD dwHow;                      // DIPH_*
};

struct DIPROPDWORD {
	DIPROPHEADER diph;
	DWORD        dwData;
};

struct DIPROPRANGE {
	DIPROPHEADER diph;
	LONG         lMin;
	LONG         lMax;
};

// The states of the data formats
struct DIMOUSESTATE2 {
	LONG lX;
	LONG lY;
	LONG lZ;
	BYTE rgbButtons[8];
};

struct DIJOYSTATE {
	LONG  lX;
	LONG  lY;
	LONG  lZ;
	LONG  lRx;
	LONG  lRy;
	LONG  lRz;
	LONG  rglSlider[2];
	DWORD rgdwPOV[4];                 // hundredths of a degree clockwise from north, -1 centred
	BYTE  rgbButtons[32];
};

#define DIMOFS_X          FIELD_OFFSET(DIMOUSESTATE2, lX)
#define DIMOFS_Y          FIELD_OFFSET(DIMOUSESTATE2, lY)
#define DIMOFS_Z          FIELD_OFFSET(DIMOUSESTATE2, lZ)

#define DIJOFS_X          FIELD_OFFSET(DIJOYSTATE, lX)
#define DIJOFS_Y          FIELD_OFFSET(DIJOYSTATE, lY)
#define DIJOFS_Z          FIELD_OFFSET(DIJOYSTATE, lZ)
#define DIJOFS_RX         FIELD_OFFSET(DIJOYSTATE, lRx)
#define DIJOFS_RY         FIELD_OFFSET(DIJOYSTATE, lRy)
#define DIJOFS_RZ         FIELD_OFFSET(DIJOYSTATE, lRz)
#define DIJOFS_SLIDER(n)  (FIELD_OFFSET(DIJOYSTATE, rglSlider) + (n) * sizeof(LONG))
#define DIJOFS_POV(n)     (FIELD_OFFSET(DIJOYSTATE, rgdwPOV) + (n) * sizeof(DWORD))
#define DIJOFS_BUTTON(n)  (FIELD_OFFSET(DIJOYSTATE, rgbButtons) + (n))

struct __declspec(novtable) IDirectInputDevice8 {
	virtual HRESULT __stdcall QueryInterface(REFIID riid, void * * ppvObj) = 0;
	virtual ULONG   __stdcall AddRef() = 0;
	virtual ULONG   __stdcall Release() = 0;
	virtual HRESULT __stdcall GetCapabilities(DIDEVCAPS * lpDIDevCaps) = 0;
	virtual HRESULT __stdcall EnumObjects(LPDIENUMDEVICEOBJECTSCALLBACK lpCallback, void * pvRef, DWORD dwFlags) = 0;
	virtual HRESULT __stdcall GetProperty(REFGUID rguidProp, DIPROPHEADER * pdiph) = 0;
	virtual HRESULT __stdcall SetProperty(REFGUID rguidProp, const DIPROPHEADER * pdiph) = 0;
	virtual HRESULT __stdcall Acquire() = 0;
	virtual HRESULT __stdcall Unacquire() = 0;
	virtual HRESULT __stdcall GetDeviceState(DWORD cbData, void * lpvData) = 0;
	virtual HRESULT __stdcall GetDeviceData(DWORD cbObjectData, struct DIDEVICEOBJECTDATA * rgdod, DWORD * pdwInOut, DWORD dwFlags) = 0;
	virtual HRESULT __stdcall SetDataFormat(const DIDATAFORMAT * lpdf) = 0;
	virtual HRESULT __stdcall SetEventNotification(HANDLE hEvent) = 0;
	virtual HRESULT __stdcall SetCooperativeLevel(DWORD hwnd, DWORD dwFlags) = 0;
	virtual HRESULT __stdcall GetObjectInfo(DIDEVICEOBJECTINSTANCE * pdidoi, DWORD dwObj, DWORD dwHow) = 0;
	virtual HRESULT __stdcall GetDeviceInfo(DIDEVICEINSTANCE * pdidi) = 0;
	virtual HRESULT __stdcall RunControlPanel(DWORD hwndOwner, DWORD dwFlags) = 0;
	virtual HRESULT __stdcall Initialize(DWORD hinst, DWORD dwVersion, REFGUID rguid) = 0;
	virtual HRESULT __stdcall CreateEffect(REFGUID rguid, const DIEFFECT * lpeff, IDirectInputEffect * * ppdeff, IUnknown * punkOuter) = 0;
	virtual HRESULT __stdcall EnumEffects(void * lpCallback, void * pvRef, DWORD dwEffType) = 0;
	virtual HRESULT __stdcall GetEffectInfo(struct DIEFFECTINFO * pdei, REFGUID rguid) = 0;
	virtual HRESULT __stdcall GetForceFeedbackState(DWORD * pdwOut) = 0;
	virtual HRESULT __stdcall SendForceFeedbackCommand(DWORD dwFlags) = 0;
	virtual HRESULT __stdcall EnumCreatedEffectObjects(void * lpCallback, void * pvRef, DWORD fl) = 0;
	virtual HRESULT __stdcall Escape(DIEFFESCAPE * pesc) = 0;
	virtual HRESULT __stdcall Poll() = 0;
	virtual HRESULT __stdcall SendDeviceData(DWORD cbObjectData, const struct DIDEVICEOBJECTDATA * rgdod, DWORD * pdwInOut, DWORD fl) = 0;
	virtual HRESULT __stdcall EnumEffectsInFile(const char * lpszFileName, void * pec, void * pvRef, DWORD dwFlags) = 0;
	virtual HRESULT __stdcall WriteEffectToFile(const char * lpszFileName, DWORD dwEntries, struct DIFILEEFFECT * rgDiFileEft, DWORD dwFlags) = 0;
	virtual HRESULT __stdcall BuildActionMap(struct DIACTIONFORMAT * lpdiaf, const char * lpszUserName, DWORD dwFlags) = 0;
	virtual HRESULT __stdcall SetActionMap(struct DIACTIONFORMAT * lpdiActionFormat, const char * lptszUserName, DWORD dwFlags) = 0;
	virtual HRESULT __stdcall GetImageInfo(struct DIDEVICEIMAGEINFOHEADER * lpdiDevImageInfoHeader) = 0;
};

// ---- the library ----

typedef BOOL (__stdcall * LPDIENUMDEVICESCALLBACK)(const DIDEVICEINSTANCE * lpddi, void * pvRef);

struct __declspec(novtable) IDirectInput8 {
	virtual HRESULT __stdcall QueryInterface(REFIID riid, void * * ppvObj) = 0;
	virtual ULONG   __stdcall AddRef() = 0;
	virtual ULONG   __stdcall Release() = 0;
	virtual HRESULT __stdcall CreateDevice(REFGUID rguid, IDirectInputDevice8 * * lplpDirectInputDevice, IUnknown * pUnkOuter) = 0;
	virtual HRESULT __stdcall EnumDevices(DWORD dwDevType, LPDIENUMDEVICESCALLBACK lpCallback, void * pvRef, DWORD dwFlags) = 0;
	virtual HRESULT __stdcall GetDeviceStatus(REFGUID rguidInstance) = 0;
	virtual HRESULT __stdcall RunControlPanel(DWORD hwndOwner, DWORD dwFlags) = 0;
	virtual HRESULT __stdcall Initialize(DWORD hinst, DWORD dwVersion) = 0;
	virtual HRESULT __stdcall FindDevice(REFGUID rguidClass, const char * ptszName, GUID * pguidInstance) = 0;
	virtual HRESULT __stdcall EnumDevicesBySemantics(const char * ptszUserName, struct DIACTIONFORMAT * lpdiActionFormat, void * lpCallback, void * pvRef, DWORD dwFlags) = 0;
	virtual HRESULT __stdcall ConfigureDevices(void * lpdiCallback, struct DICONFIGUREDEVICESPARAMS * lpdiCDParams, DWORD dwFlags, void * pvRefData) = 0;
};

extern const IID CLSID_DirectInput8;
extern const IID IID_IDirectInput8;
extern const IID IID_IDirectInputDevice8;

extern const GUID GUID_XAxis;
extern const GUID GUID_YAxis;
extern const GUID GUID_Slider;
extern const GUID GUID_Button;

extern const GUID GUID_ConstantForce;
extern const GUID GUID_RampForce;
extern const GUID GUID_Triangle;
extern const GUID GUID_SawtoothUp;
extern const GUID GUID_SawtoothDown;
extern const GUID GUID_Spring;

HRESULT __stdcall DirectInput8Create(DWORD hinst, DWORD dwVersion, REFIID riidltf, void * * ppvOut, IUnknown * punkOuter);

#endif
