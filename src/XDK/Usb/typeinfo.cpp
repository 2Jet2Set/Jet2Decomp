// CompileFlags: /O1giy /Gz /Gy
/* xapilib typeinfo: what the XID class driver knows of each device type, its report sizes with their
   default values and its polling parameters. Data only; the section starts on the eight byte boundary
   the type table needs, right after the data of xid.cpp. */
#include "segments.h"
#include "xid.h"

#pragma data_seg(".XPP$Data")
// Address: 0x001BC8D0
XINPUT_GAMEPAD GamepadDefaults = { 0 };

// Address: 0x001BC8E4
XID_REPORT_TYPE_INFO GameInputReportInfoList[] = { { sizeof(XINPUT_GAMEPAD), &GamepadDefaults } };

// Address: 0x001BC8EC
XINPUT_RUMBLE RumbleDefaults = { 0, 0 };

// Address: 0x001BC8F0
XID_REPORT_TYPE_INFO GameOutputReportInfoList[] = { { sizeof(XINPUT_RUMBLE), &RumbleDefaults } };

// Address: 0x001BC8F8
XINPUT_POLLING_PARAMETERS GameDefaultPolling = { TRUE, FALSE, 0, 8, 0, 0 };

// Address: 0x001BC8FC
XINPUT_KEYBOARD KeyboardDefaults = { 0 };

// Address: 0x001BC904
XID_REPORT_TYPE_INFO KeyboardReportInfoList[] = { { sizeof(XINPUT_KEYBOARD), &KeyboardDefaults } };

// Address: 0x001BC909
XINPUT_KEYBOARD_LEDS KeyboardLEDDefaults = { 0 };

// Address: 0x001BC90C
XID_REPORT_TYPE_INFO KeyboardLEDReportInfoList[] = { { sizeof(XINPUT_KEYBOARD_LEDS), &KeyboardLEDDefaults } };

// Address: 0x001BC914
XINPUT_POLLING_PARAMETERS KeyboardDefaultPolling = { TRUE, FALSE, 0, 16, 0, 0 };

// Address: 0x001BC918
XINPUT_IR_REMOTE IrRemoteDefaults = { 0, 0 };

// Address: 0x001BC91C
XID_REPORT_TYPE_INFO IrRemoteReportInfoList[] = { { sizeof(XINPUT_IR_REMOTE), &IrRemoteDefaults } };

// Address: 0x001BC924
XINPUT_POLLING_PARAMETERS IrRemoteDefaultPolling = { TRUE, FALSE, 0, 16, 0, 0 };

// Address: 0x001BC928
XID_TYPE_INFORMATION XID_TypeTable[XID_DEVTYPE_COUNT] = {
    { 4, 1, 0, 0, GameInputReportInfoList, GameOutputReportInfoList, &GameDefaultPolling, XID_ProcessGamepadData, 0 },
    { 1, 1, 0, 0, KeyboardReportInfoList, KeyboardLEDReportInfoList, &KeyboardDefaultPolling, XID_ProcessNewKeyboardData,
      XID_TYPE_NO_CAPABILITIES | XID_TYPE_NO_OUTPUT_HEADER },
    { 1, 1, 0, 0, IrRemoteReportInfoList, NULL, &IrRemoteDefaultPolling, XID_ProcessIRRemoteData, 0 }
};
#pragma data_seg()
