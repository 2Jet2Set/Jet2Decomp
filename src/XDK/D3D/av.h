/* The words the kernel's AV calls take and give. ntos.h has the standard's mask, which the console's EEPROM shares. */
#ifndef D3D_AV_H
#define D3D_AV_H

// AvInfo: the pack in the low byte, the television's standard in the second byte, the flags above
#define AV_PACK_MASK                    0x000000ff
#define   AV_PACK_NONE                  0x00000000
#define   AV_PACK_HDTV                  0x00000004
#define AV_FLAGS_WIDESCREEN             0x00010000
#define AV_HDTV_MODE_MASK               0x000e0000
#define   AV_FLAGS_HDTV_720p            0x00020000
#define   AV_FLAGS_HDTV_1080i           0x00040000
#define AV_FLAGS_INTERLACED             0x00200000
#define AV_REFRESH_MASK                 0x00c00000
#define   AV_FLAGS_60Hz                 0x00400000
#define   AV_FLAGS_50Hz                 0x00800000
#define AV_FLAGS_FIELD                  0x01000000
#define AV_FLAGS_10x11PAR               0x02000000

// The kernel's display modes
#define AV_MODE_OUT_MASK                0xc0000000
#define   AV_MODE_OUT_480P              0x40000000
#define   AV_MODE_OUT_HDTV              0x80000000

// AvSendTVEncoderOption
#define AV_QUERY_AV_CAPABILITIES        6
#define AV_OPTION_BLANK_SCREEN          9
#define AV_OPTION_FLICKER_FILTER        11
#define AV_OPTION_ENABLE_LUMA_FILTER    14
#define AV_OPTION_GUESS_FIELD           15

#endif
