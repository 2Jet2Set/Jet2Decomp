/* The NV2A, the console's graphics processor: its registers, its objects' classes and the methods of its 3D class.
   A field's values are indented under their register or method. */
#ifndef D3D_NV2A_H
#define D3D_NV2A_H

// Memory controller
#define NV_PMC_INTR_0                     0x00000100
#define   NV_PMC_INTR_0_PFIFO_PENDING     0x00000100
#define   NV_PMC_INTR_0_PGRAPH_PENDING    0x00001000
#define   NV_PMC_INTR_0_PVIDEO_PENDING    0x00010000
#define   NV_PMC_INTR_0_PTIMER_PENDING    0x00100000
#define   NV_PMC_INTR_0_PCRTC_PENDING     0x01000000
#define NV_PMC_INTR_EN_0                  0x00000140
#define   NV_PMC_INTR_EN_0_INTA_HARDWARE  0x00000001
#define NV_PMC_ENABLE                     0x00000200
#define   NV_PMC_ENABLE_PGRAPH            0x00001000

// Bus
#define NV_PBUS_FBIO_RAM                      0x00001218
#define   NV_PBUS_FBIO_RAM_TYPE_MASK          0x00000100
#define NV_PBUS_PCI_NV_0                      0x00001800
#define NV_PBUS_PCI_NV_1                      0x00001804
#define NV_PBUS_PCI_NV_2                      0x00001808
#define NV_PBUS_PCI_NV_3                      0x0000180c
#define   NV_PBUS_PCI_NV_3_LATENCY_TIMER_248  0x0000f800
#define NV_PBUS_PCI_NV_12                     0x00001830
#define NV_PBUS_PCI_NV_19                     0x0000184c
#define   NV_PBUS_PCI_NV_19_AGP_COMMAND_MASK  0x00000300

// FIFO
#define NV_PFIFO_DELAY_0                             0x00002040
#define NV_PFIFO_DMA_TIMESLICE                       0x00002044
#define NV_PFIFO_TIMESLICE                           0x0000204c
#define NV_PFIFO_DEBUG_0                             0x00002080
#define NV_PFIFO_INTR_0                              0x00002100
#define   NV_PFIFO_INTR_0_CACHE_ERROR                0x00000001
#define   NV_PFIFO_INTR_0_DMA_PUSHER                 0x00001000
#define   NV_PFIFO_INTR_0_SEMAPHORE                  0x00100000
#define   NV_PFIFO_INTR_0_ACQUIRE_TIMEOUT            0x01000000
#define NV_PFIFO_INTR_EN_0                           0x00002140
#define NV_PFIFO_RAMHT                               0x00002210
#define NV_PFIFO_RAMFC                               0x00002214
#define NV_PFIFO_RUNOUT_STATUS                       0x00002400
#define   NV_PFIFO_RUNOUT_STATUS_LOW_MARK_EMPTY      0x00000010
#define NV_PFIFO_RUNOUT_PUT                          0x00002410
#define NV_PFIFO_RUNOUT_GET                          0x00002420
#define NV_PFIFO_CACHES                              0x00002500
#define   NV_PFIFO_CACHES_DMA_SUSPEND_BUSY           0x00000010
#define NV_PFIFO_MODE                                0x00002504
#define NV_PFIFO_DMA                                 0x00002508
#define NV_PFIFO_SIZE                                0x0000250c
#define NV_PFIFO_CACHE0_PUSH0                        0x00003000
#define NV_PFIFO_CACHE0_PULL0                        0x00003050
#define NV_PFIFO_CACHE0_HASH                         0x00003058
#define NV_PFIFO_CACHE1_PUSH0                        0x00003200
#define NV_PFIFO_CACHE1_PUSH1                        0x00003204
#define   NV_PFIFO_CACHE1_PUSH1_MODE_DMA             0x00000100
#define NV_PFIFO_CACHE1_PUT                          0x00003210
#define NV_PFIFO_CACHE1_STATUS                       0x00003214
#define   NV_PFIFO_CACHE1_STATUS_LOW_MARK_EMPTY      0x00000010
#define NV_PFIFO_CACHE1_DMA_PUSH                     0x00003220
#define   NV_PFIFO_CACHE1_DMA_PUSH_ACCESS_ENABLED    0x00000001
#define   NV_PFIFO_CACHE1_DMA_PUSH_STATE_BUSY        0x00000010
#define   NV_PFIFO_CACHE1_DMA_PUSH_STATUS_SUSPENDED  0x00001000
#define NV_PFIFO_CACHE1_DMA_FETCH                    0x00003224
#define   NV_PFIFO_CACHE1_DMA_FETCH_LITTLE_ENDIAN    0x00000000
#define NV_PFIFO_CACHE1_DMA_STATE                    0x00003228
#define NV_PFIFO_CACHE1_DMA_INSTANCE                 0x0000322c
#define NV_PFIFO_CACHE1_DMA_CTL                      0x00003230
#define NV_PFIFO_CACHE1_DMA_PUT                      0x00003240
#define NV_PFIFO_CACHE1_DMA_GET                      0x00003244
#define NV_PFIFO_CACHE1_REF                          0x00003248
#define NV_PFIFO_CACHE1_DMA_SUBROUTINE               0x0000324c
#define NV_PFIFO_CACHE1_PULL0                        0x00003250
#define   NV_PFIFO_CACHE1_PULL0_HASH_STATE_BUSY      0x00001000
#define NV_PFIFO_CACHE1_PULL1                        0x00003254
#define NV_PFIFO_CACHE1_HASH                         0x00003258
#define NV_PFIFO_CACHE1_ACQUIRE_0                    0x00003260
#define NV_PFIFO_CACHE1_ACQUIRE_1                    0x00003264
#define NV_PFIFO_CACHE1_ACQUIRE_2                    0x00003268
#define NV_PFIFO_CACHE1_SEMAPHORE                    0x0000326c
#define NV_PFIFO_CACHE1_GET                          0x00003270
#define NV_PFIFO_CACHE1_ENGINE                       0x00003280

// Timer
#define NV_PTIMER_INTR_0              0x00009100
#define NV_PTIMER_INTR_EN_0           0x00009140
#define NV_PTIMER_NUMERATOR           0x00009200
#define   NV_PTIMER_NUMERATOR_MASK    0x0000ffffU
#define NV_PTIMER_DENOMINATOR         0x00009210
#define   NV_PTIMER_DENOMINATOR_MASK  0x0000ffffU
#define NV_PTIMER_TIME_0              0x00009400
#define NV_PTIMER_TIME_1              0x00009410
#define NV_PTIMER_ALARM_0             0x00009420

// Video overlay
#define NV_PVIDEO_DEBUG_2           0x00008088
#define NV_PVIDEO_DEBUG_3           0x0000808c
#define NV_PVIDEO_INTR              0x00008100
#define NV_PVIDEO_LUMINANCE(i)      (0x00008910 + (i) * 4)
#define NV_PVIDEO_CHROMINANCE(i)    (0x00008918 + (i) * 4)
#define NV_PVIDEO_SIZE_IN(i)        (0x00008928 + (i) * 4)
#define NV_PVIDEO_POINT_IN(i)       (0x00008930 + (i) * 4)
#define NV_PVIDEO_DS_DX(i)          (0x00008938 + (i) * 4)
#define NV_PVIDEO_DT_DY(i)          (0x00008940 + (i) * 4)

// Frame buffer
#define NV_PFB_CFG0                     0x00100200
#define NV_PFB_CFG1                     0x00100204
#define NV_PFB_CSTATUS                  0x0010020c
#define NV_PFB_NVM                      0x00100214
#define NV_PFB_TILE(i)                  (0x00100240 + (i) * 16)
#define   NV_PFB_TILE_REGION_INVALID    0x00000000
#define   NV_PFB_TILE_REGION_VALID      0x00000001
#define   NV_PFB_TILE_BANK0_SENSE_1     0x00000002
#define NV_PFB_TLIMIT(i)                (0x00100244 + (i) * 16)
#define NV_PFB_TSIZE(i)                 (0x00100248 + (i) * 16)
#define NV_PFB_ZCOMP(i)                 (0x00100300 + (i) * 4)
#define   NV_PFB_ZCOMP_EN_FALSE         0x00000000
#define   NV_PFB_ZCOMP_MODE_32          0x04000000
#define   NV_PFB_ZCOMP_EN_TRUE          0x80000000
#define NV_PFB_ZCOMP_OFFSET             0x00100324
#define   NV_PFB_ZCOMP_OFFSET_EN_FALSE  0x00000000
#define   NV_PFB_ZCOMP_OFFSET_EN_TRUE   0x80000000
#define NV_PFB_WBC                      0x00100410
#define   NV_PFB_WBC_FLUSH              0x00010000

// Graphics engine
#define NV_PGRAPH_DEBUG_0                      0x00400080
#define NV_PGRAPH_DEBUG_1                      0x00400084
#define NV_PGRAPH_DEBUG_3                      0x0040008c
#define NV_PGRAPH_DEBUG_4                      0x00400090
#define NV_PGRAPH_DEBUG_5                      0x00400094
#define NV_PGRAPH_DEBUG_8                      0x00400098
#define NV_PGRAPH_DEBUG_9                      0x0040009c
#define NV_PGRAPH_INTR                         0x00400100
#define   NV_PGRAPH_INTR_NOTIFY                0x00000001
#define   NV_PGRAPH_INTR_CONTEXT_SWITCH        0x00001000
#define   NV_PGRAPH_INTR_ERROR                 0x00100000
#define NV_PGRAPH_NSOURCE                      0x00400108
#define   NV_PGRAPH_NSOURCE_ILLEGAL_MTHD       0x00000040
#define NV_PGRAPH_INTR_EN                      0x00400140
#define NV_PGRAPH_CTX_CONTROL                  0x00400144
#define NV_PGRAPH_CTX_USER                     0x00400148
#define   NV_PGRAPH_CTX_USER_CHANNEL_3D_TRUE   0x00000001
#define NV_PGRAPH_CTX_SWITCH1                  0x0040014c
#define NV_PGRAPH_CTX_SWITCH2                  0x00400150
#define NV_PGRAPH_CTX_SWITCH3                  0x00400154
#define NV_PGRAPH_CTX_SWITCH4                  0x00400158
#define NV_PGRAPH_STATUS                       0x00400700
#define NV_PGRAPH_TRAPPED_ADDR                 0x00400704
#define NV_PGRAPH_TRAPPED_DATA_LOW             0x00400708
#define NV_PGRAPH_INCREMENT                    0x0040071c
#define   NV_PGRAPH_INCREMENT_READ_3D_TRIGGER  0x00000002
#define NV_PGRAPH_FIFO                         0x00400720
#define NV_PGRAPH_RDI_INDEX                    0x00400750
#define NV_PGRAPH_RDI_DATA                     0x00400754
#define NV_PGRAPH_FFINTFC_ST2                  0x00400764
#define NV_PGRAPH_CHANNEL_CTX_TABLE            0x00400780
#define NV_PGRAPH_CHANNEL_CTX_POINTER          0x00400784
#define NV_PGRAPH_CHANNEL_CTX_TRIGGER          0x00400788
#define NV_PGRAPH_DEBUG_2                      0x00400880
#define NV_PGRAPH_TILE(i)                      (0x00400900 + (i) * 16)
#define NV_PGRAPH_TLIMIT(i)                    (0x00400904 + (i) * 16)
#define NV_PGRAPH_TSIZE(i)                     (0x00400908 + (i) * 16)
#define NV_PGRAPH_ZCOMP(i)                     (0x00400980 + (i) * 4)
#define NV_PGRAPH_ZCOMP_OFFSET                 0x004009a0
#define NV_PGRAPH_FBCFG0                       0x004009a4
#define NV_PGRAPH_FBCFG1                       0x004009a8
#define NV_PGRAPH_DEBUG_6                      0x00400b80
#define NV_PGRAPH_DEBUG_7                      0x00400b84
#define NV_PGRAPH_DEBUG_10                     0x00400b88
#define NV_PGRAPH_COLORCLEARVALUE              0x0040186c
#define NV_PGRAPH_ZSTENCILCLEARVALUE           0x00401a88

// State the graphics engine reads and writes through an index register
#define NV_IGRAPH_XF_LTC0_MONE                        1
#define NV_IGRAPH_XF_LTC1_r0                          4
#define NV_IGRAPH_XF_LTC1_r1                          5
#define NV_IGRAPH_XF_LTC1_r2                          6
#define NV_IGRAPH_XF_LTC1_r3                          7
#define NV_IGRAPH_XF_LTC1_r4                          8
#define NV_IGRAPH_XF_LTC1_r5                          9
#define NV_IGRAPH_XF_LTC1_r6                          10
#define NV_IGRAPH_XF_LTC1_r7                          11
#define NV_IGRAPH_XF_LTCTXA_EYED                      0x10
#define NV_IGRAPH_XF_LTCTXA_FR_AMB                    0x11
#define NV_IGRAPH_XF_LTCTXA_CM_COL                    0x13
#define NV_IGRAPH_XF_LTCTXA_ZERO                      0x16
#define NV_IGRAPH_XF_LTCTXA_FOGLIN                    0x18
#define NV_IGRAPH_XF_XFCTX_EYEP                       0x38
#define NV_IGRAPH_XF_XFCTX_FOG                        0x39
#define NV_IGRAPH_XF_XFCTX_CONS0                      0x3c
#define NV_IGRAPH_XF_XFCTX_CONS1                      0x3d
#define NV_IGRAPH_XF_XFCTX_CONS2                      0x3e
#define NV_IGRAPH_XF_XFCTX_CONS3                      0x3f
#define NV_IGRAPH_TC_MINTFCDEBUG_SELECT               0x00400750
#define NV_IGRAPH_TC_TPA_INDEX_SELECT                 0x00400750
#define NV_IGRAPH_TC_MINTFCDEBUG_DATA                 0x00400754
#define NV_IGRAPH_TC_TPA_INDEX_DATA                   0x00400754
#define NV_IGRAPH_TC_DXP_DXTDITH_INDEX_ADDRESS        0x00df0008
#define NV_IGRAPH_TC_TPA_DXTDITH_INDEX_ADDRESS        0x00e00050
#define NV_IGRAPH_TC_MINTFCDEBUG_TILE_ADDRESS(i)      (0x00ea0000 | (((i) * 4 + 0x10) & 0x1ffc))
#define NV_IGRAPH_TC_MINTFCDEBUG_TLIMIT_ADDRESS(i)    (0x00ea0000 | (((i) * 4 + 0x30) & 0x1ffc))
#define NV_IGRAPH_TC_MINTFCDEBUG_TPITCH_ADDRESS(i)    (0x00ea0000 | (((i) * 4 + 0x50) & 0x1ffc))
#define NV_IGRAPH_TC_MINTFCDEBUG_ZCOMP_ADDRESS(i)     (0x00ea0000 | (((i) * 4 + 0x90) & 0x1ffc))

// CRTC
#define NV_PCRTC_INTR_0                 0x00600100
#define   NV_PCRTC_INTR_0_VBLANK_RESET  0x00000001
#define NV_PCRTC_INTR_EN_0              0x00600140
#define NV_PCRTC_START                  0x00600800
#define NV_PCRTC_CONFIG                 0x00600804
#define NV_PRMCIO_CRX__COLOR            0x006013d4
#define NV_PRMCIO_CR__COLOR             0x006013d5

// DAC and PLLs
#define NV_PRAMDAC_NVPLL_COEFF            0x00680500
#define NV_PRAMDAC_MPLL_COEFF             0x00680504
#define NV_PRAMDAC_VPLL_COEFF             0x00680508
#define NV_USER_DAC_WRITE_MODE_ADDRESS    0x006813C8
#define NV_USER_DAC_PALETTE_DATA          0x006813C9

// Instance memory
#define NV_PRAMIN    0x00700000

// A channel's control area
#define NV_USER_PUT     0x40

// A FIFO context in instance memory
#define NV_RAMFC_DMA_PUT                 0x00
#define NV_RAMFC_DMA_GET                 0x04
#define NV_RAMFC_REF_CNT                 0x08
#define NV_RAMFC_DMA_INST                0x0c
#define NV_RAMFC_DMA_METHOD              0x10
#define NV_RAMFC_DMA_FETCH_TRIG          0x14
#define NV_RAMFC_ENGINE_SUB_0            0x18
#define NV_RAMFC_PULL1_ENGINE            0x1c
#define NV_RAMFC_ACQUIRE_VALUE           0x20
#define NV_RAMFC_ACQUIRE_TIMESTAMP       0x24
#define NV_RAMFC_ACQUIRE_TIMEOUT         0x28
#define NV_RAMFC_SEMAPHORE_CTXDMA        0x2c
#define NV_RAMFC_DMA_SUBROUTINE_STATE    0x30

// The hash table of objects
#define NV_RAMHT_ENGINE_GRAPHICS    1
#define NV_RAMHT_STATUS_VALID       1

// A DMA context
#define NV_DMA_TARGET_NODE_NVM                   0x00000000
#define NV_DMA_PAGE_ENTRY_LINEAR                 0x00001000
#define NV_DMA_PAGE_TABLE_PRESENT                0x00002000
#define NV_DMA_FLAGS_MAPPING_COHERENCY_CACHED    0x00008000
#define NV_DMA_TARGET_NODE_PCI                   0x00020000
#define NV_DMA_TARGET_NODE_AGP                   0x00030000

// Object classes
#define NV01_CONTEXT_DMA_FROM_MEMORY    0x02
#define NV01_CONTEXT_DMA_TO_MEMORY      0x03
#define NV01_CONTEXT_BETA               0x12
#define NV01_CONTEXT_CLIP_RECTANGLE     0x19
#define NV01_NULL                       0x30
#define NV03_MEMORY_TO_MEMORY_FORMAT    0x39
#define NV01_CONTEXT_DMA_IN_MEMORY      0x3d
#define NV03_CONTEXT_ROP                0x43
#define NV04_CONTEXT_PATTERN            0x44
#define NV04_CONTEXT_COLOR_KEY          0x57
#define NV10_CONTEXT_SURFACES_2D        0x62
#define NV04_CONTEXT_BETA               0x72
#define NV20_KELVIN_PRIMITIVE           0x97
#define NV15_IMAGE_BLIT                 0x9f
#define NV20_CHANNEL_DMA                0x206e

// Methods of the copies' classes: memory to memory, a rectangle, and the surfaces a rectangle is copied between
#define NV039_SET_OBJECT                             0x0000
#define NV039_SET_CONTEXT_DMA_NOTIFIES               0x0180
#define NV09F_SET_OBJECT                             0x0000
#define NV09F_SET_CONTEXT_COLOR_KEY                  0x0184
#define NV09F_SET_OPERATION                          0x02fc
#define   NV09F_SET_OPERATION_SRCCOPY                3
#define NV09F_CONTROL_POINT_IN                       0x0300
#define NV062_SET_OBJECT                             0x0000
#define NV062_SET_CONTEXT_DMA_IMAGE_SOURCE           0x0184
#define NV062_SET_COLOR_FORMAT                       0x0300

// Methods of the 3D class
#define NV097_SET_OBJECT                             0x0000
#define NV097_NO_OPERATION                           0x0100
#define NV097_WAIT_FOR_IDLE                          0x0110
#define NV097_SET_FLIP_READ                          0x0120
#define NV097_FLIP_INCREMENT_WRITE                   0x012c
#define NV097_FLIP_STALL                             0x0130
#define NV097_SET_CONTEXT_DMA_NOTIFIES               0x0180
#define NV097_SET_CONTEXT_DMA_STATE                  0x0190
#define NV097_SET_CONTEXT_DMA_REPORT                 0x01a8
#define NV097_SET_SURFACE_CLIP_HORIZONTAL            0x0200
#define NV097_SET_SURFACE_FORMAT                     0x0208
#define   NV097_SET_SURFACE_FORMAT_COLOR_LE_X1R5G5B5_O1R5G5B5 0x00000001
#define   NV097_SET_SURFACE_FORMAT_COLOR_LE_R5G6B5          0x00000003
#define   NV097_SET_SURFACE_FORMAT_COLOR_LE_X8R8G8B8_O8R8G8B8 0x00000004
#define   NV097_SET_SURFACE_FORMAT_COLOR_LE_A8R8G8B8        0x00000008
#define   NV097_SET_SURFACE_FORMAT_COLOR_LE_B8              0x00000009
#define   NV097_SET_SURFACE_FORMAT_COLOR_LE_G8B8            0x0000000a
#define   NV097_SET_SURFACE_FORMAT_ZETA_Z16                 0x00000010
#define   NV097_SET_SURFACE_FORMAT_ZETA_Z24S8               0x00000020
#define   NV097_SET_SURFACE_FORMAT_TYPE_PITCH        0x00000100
#define   NV097_SET_SURFACE_FORMAT_TYPE_SWIZZLE      0x00000200
#define NV097_SET_SURFACE_PITCH                      0x020c
#define NV097_SET_SURFACE_COLOR_OFFSET               0x0210
#define NV097_SET_SURFACE_ZETA_OFFSET                0x0214
#define NV097_SET_COMBINER_ALPHA_ICW(i)              (0x0260 + (i) * 4)
#define NV097_SET_COMBINER_SPECULAR_FOG_CW0          0x0288
#define NV097_SET_CONTROL0                           0x0290
#define NV097_SET_LIGHT_CONTROL                      0x0294
#define NV097_SET_COLOR_MATERIAL                     0x0298
#define   NV097_SET_COLOR_MATERIAL_EMISSIVE          0x03
#define   NV097_SET_COLOR_MATERIAL_AMBIENT           0x0c
#define   NV097_SET_COLOR_MATERIAL_DIFFUSE           0x30
#define   NV097_SET_COLOR_MATERIAL_SPECULAR          0xc0
#define NV097_SET_FOG_MODE                           0x029c
#define   NV097_SET_FOG_MODE_V_EXP                   0x0800
#define   NV097_SET_FOG_MODE_V_EXP2                  0x0801
#define   NV097_SET_FOG_MODE_V_LINEAR                0x2601
#define NV097_SET_FOG_GEN_MODE                       0x02a0
#define   NV097_SET_FOG_GEN_MODE_V_SPEC_ALPHA        0
#define   NV097_SET_FOG_GEN_MODE_V_RADIAL            1
#define   NV097_SET_FOG_GEN_MODE_V_PLANAR            2
#define NV097_SET_FOG_ENABLE                         0x02a4
#define NV097_SET_FOG_COLOR                          0x02a8
#define NV097_SET_WINDOW_CLIP_TYPE                   0x02b4
#define NV097_SET_WINDOW_CLIP_HORIZONTAL(i)          (0x02c0 + (i) * 4)
#define NV097_SET_WINDOW_CLIP_VERTICAL(i)            (0x02e0 + (i) * 4)
#define NV097_SET_CULL_FACE_ENABLE                   0x0308
#define NV097_SET_DEPTH_TEST_ENABLE                  0x030c
#define NV097_SET_LIGHTING_ENABLE                    0x0314
#define NV097_SET_POINT_PARAMS_ENABLE                0x0318
#define NV097_SET_LINE_SMOOTH_ENABLE                 0x0320
#define NV097_SET_SKIN_MODE                          0x0328
#define NV097_SET_STENCIL_TEST_ENABLE                0x032c
#define NV097_SET_STENCIL_OP_FAIL                    0x0370
#define NV097_SET_LINE_WIDTH                         0x0380
#define NV097_SET_FRONT_POLYGON_MODE                 0x038c
#define NV097_SET_CLIP_MIN                           0x0394
#define NV097_SET_CULL_FACE                          0x039c
#define   NV097_SET_CULL_FACE_V_FRONT                0x404
#define   NV097_SET_CULL_FACE_V_BACK                 0x405
#define NV097_SET_FRONT_FACE                         0x03a0
#define NV097_SET_NORMALIZATION_ENABLE               0x03a4
#define NV097_SET_MATERIAL_EMISSION(i)               (0x03a8 + (i) * 4)
#define NV097_SET_MATERIAL_ALPHA                     0x03b4
#define NV097_SET_SPECULAR_ENABLE                    0x03b8
#define NV097_SET_LIGHT_ENABLE_MASK                  0x03bc
#define   NV097_SET_LIGHT_ENABLE_MASK_LIGHT0_INFINITE 1
#define   NV097_SET_LIGHT_ENABLE_MASK_LIGHT0_LOCAL   2
#define   NV097_SET_LIGHT_ENABLE_MASK_LIGHT0_SPOT    3
#define NV097_SET_TEXGEN_S(i)                        (0x03c0 + (i) * 16)
#define   NV097_SET_TEXGEN_S_V_DISABLE               0
#define   NV097_SET_TEXGEN_S_V_EYE_LINEAR            0x2400
#define   NV097_SET_TEXGEN_S_V_OBJECT_LINEAR         0x2401
#define   NV097_SET_TEXGEN_S_V_SPHERE_MAP            0x2402
#define   NV097_SET_TEXGEN_S_V_NORMAL_MAP            0x8511
#define   NV097_SET_TEXGEN_S_V_REFLECTION_MAP        0x8512
#define NV097_SET_TEXTURE_MATRIX_ENABLE(i)           (0x0420 + (i) * 4)
#define NV097_SET_POINT_SIZE                         0x043c
#define NV097_SET_MODEL_VIEW_MATRIX0(i)              (0x0480 + (i) * 4)
#define NV097_SET_MODEL_VIEW_MATRIX1(i)              (0x04c0 + (i) * 4)
#define NV097_SET_INVERSE_MODEL_VIEW_MATRIX0(i)      (0x0580 + (i) * 4)
#define NV097_SET_INVERSE_MODEL_VIEW_MATRIX1(i)      (0x05c0 + (i) * 4)
#define NV097_SET_COMPOSITE_MATRIX(i)                (0x0680 + (i) * 4)
#define NV097_SET_TEXTURE_MATRIX0(i)                 (0x06c0 + (i) * 4)
#define NV097_SET_TEXGEN_PLANE_S(i)                  (0x0840 + (i) * 0x40)
#define NV097_SET_FOG_PARAMS(i)                      (0x09c0 + (i) * 4)
#define NV097_SET_FOG_PLANE                          0x09d0
#define NV097_SET_SPECULAR_PARAMS(i)                 (0x09e0 + (i) * 4)
#define NV097_SET_FLAT_SHADE_OP                      0x09fc
#define NV097_SET_SCENE_AMBIENT_COLOR(i)             (0x0a10 + (i) * 4)
#define NV097_SET_VIEWPORT_OFFSET(i)                 (0x0a20 + (i) * 16)
#define NV097_SET_POINT_PARAMS(i)                    (0x0a30 + (i) * 4)
#define NV097_SET_EYE_POSITION                       0x0a50
#define NV097_SET_COMBINER_FACTOR0(i)                (0x0a60 + (i) * 4)
#define NV097_SET_COMBINER_ALPHA_OCW                 0x0aa0
#define NV097_SET_COMBINER_COLOR_ICW                 0x0ac0
#define   NV097_SET_COMBINER_COLOR_ICW_D_SOURCE_REG_1       0x01
#define   NV097_SET_COMBINER_COLOR_ICW_D_SOURCE_REG_4       0x04
#define   NV097_SET_COMBINER_COLOR_ICW_D_SOURCE_REG_5       0x05
#define   NV097_SET_COMBINER_COLOR_ICW_D_SOURCE_REG_C       0x0c
#define   NV097_SET_COMBINER_COLOR_ICW_D_SOURCE_REG_D       0x0d
#define   NV097_SET_COMBINER_COLOR_ICW_D_MAP_UNSIGNED_INVERT 0x20
#define   NV097_SET_COMBINER_COLOR_ICW_D_MAP_EXPAND_NORMAL  0x40
#define NV097_SET_COLOR_KEY_COLOR(i)                 (0x0ae0 + (i) * 4)
#define NV097_SET_VIEWPORT_SCALE(i)                  (0x0af0 + (i) * 16)
#define NV097_SET_TRANSFORM_PROGRAM                  0xb00
#define NV097_SET_TRANSFORM_CONSTANT                 0xb80
#define NV097_SET_BACK_LIGHT_AMBIENT_COLOR(i, j)     (0x0c00 + (i) * 0x40 + (j) * 4)
#define NV097_SET_LIGHT_AMBIENT_COLOR(i, j)          (0x1000 + (i) * 0x80 + (j) * 4)
#define NV097_SET_LIGHT_LOCAL_RANGE(i)               (0x1024 + (i) * 0x80)
#define NV097_SET_LIGHT_INFINITE_HALF_VECTOR(i, j)   (0x1028 + (i) * 0x80 + (j) * 4)
#define NV097_SET_LIGHT_SPOT_FALLOFF(i, j)           (0x1040 + (i) * 0x80 + (j) * 4)
#define NV097_SET_LIGHT_LOCAL_POSITION(i, j)         (0x105c + (i) * 0x80 + (j) * 4)
#define NV097_SET_VERTEX4F                           0x1518
#define NV097_SET_EDGE_FLAG                          0x16bc
#define NV097_BREAK_VERTEX_BUFFER_CACHE              0x1710
#define NV097_SET_VERTEX_DATA_ARRAY_OFFSET(i)        (0x1720 + (i) * 4)
#define NV097_SET_VERTEX_DATA_ARRAY_FORMAT(i)        (0x1760 + (i) * 4)
#define   NV097_VERTEX_FORMAT_UB_D3D                 0
#define   NV097_VERTEX_FORMAT_FLOAT                  2
#define   NV097_VERTEX_FORMAT_SIZE(n)                ((n) << 4)
#define NV097_SET_BACK_SCENE_AMBIENT_COLOR(i)        (0x17a0 + (i) * 4)
#define NV097_SET_BACK_MATERIAL_ALPHA                0x17ac
#define NV097_SET_BACK_MATERIAL_EMISSION(i)          (0x17b0 + (i) * 4)
#define NV097_SET_LOGIC_OP_ENABLE                    0x17bc
#define NV097_SET_TWO_SIDE_LIGHT_EN                  0x17c4
#define NV097_SET_SHADER_CLIP_PLANE_MODE             0x17f8
#define NV097_SET_BEGIN_END                          0x17fc
#define   NV097_SET_BEGIN_END_OP_END                 0
#define NV097_ARRAY_ELEMENT16                        0x1800
#define NV097_ARRAY_ELEMENT32                        0x1808
#define NV097_DRAW_ARRAYS                            0x1810
#define NV097_INLINE_ARRAY                           0x1818
#define NV097_SET_EYE_VECTOR(i)                      (0x181c + (i) * 4)
#define NV097_SET_VERTEX_DATA2F_M(r)                 (0x1880 + (r) * 8)
#define NV097_SET_VERTEX_DATA4UB(i)                  (0x1940 + (i) * 4)
#define NV097_SET_VERTEX_DATA4F_M(r)                 (0x1a00 + (r) * 16)
#define NV097_SET_TEXTURE_OFFSET(i)                  (0x1b00 + (i) * 0x40)
#define   NV097_SET_TEXTURE_FORMAT_CUBEMAP_ENABLE    0x00000004
#define   NV097_SET_TEXTURE_FORMAT_DIMENSIONALITY    0x000000f0
#define   NV097_SET_TEXTURE_FORMAT_DIMENSIONALITY_THREE 0x00000030
#define   NV097_SET_TEXTURE_FORMAT_COLOR             0x0000ff00
#define   NV097_SET_TEXTURE_FORMAT_COLOR_SZ_DEPTH_X8_Y24_FIXED 0x00002a00
#define   NV097_SET_TEXTURE_FORMAT_COLOR_LU_IMAGE_DEPTH_Y16_FLOAT 0x00003100
#define NV097_SET_TEXTURE_ADDRESS(i)                 (0x1b08 + (i) * 0x40)
#define NV097_SET_TEXTURE_CONTROL0(i)                (0x1b0c + (i) * 0x40)
#define NV097_SET_TEXTURE_CONTROL1(i)                (0x1b10 + (i) * 0x40)
#define NV097_SET_TEXTURE_FILTER(i)                  (0x1b14 + (i) * 0x40)
#define NV097_SET_TEXTURE_IMAGE_RECT(i)              (0x1b1c + (i) * 0x40)
#define NV097_SET_TEXTURE_BORDER_COLOR(i)            (0x1b24 + (i) * 0x40)
#define NV097_SET_TEXTURE_SET_BUMP_ENV_MAT00(i)      (0x1b28 + (i) * 0x40)
#define NV097_SET_SEMAPHORE_OFFSET                   0x1d6c
#define NV097_SET_ZMIN_MAX_CONTROL                   0x1d78
#define NV097_BACK_END_WRITE_SEMAPHORE_RELEASE       0x1d70
#define NV097_SET_ANTI_ALIASING_CONTROL              0x1d7c
#define NV097_SET_COMPRESS_ZBUFFER_EN                0x1d80
#define NV097_SET_OCCLUDE_ZSTENCIL_EN                0x1d84
#define NV097_SET_ZSTENCIL_CLEAR_VALUE               0x1d8c
#define NV097_SET_COLOR_CLEAR_VALUE                  0x1d90
#define NV097_SET_CLEAR_RECT_HORIZONTAL              0x1d98
#define NV097_SET_SPECULAR_FOG_FACTOR(i)             (0x1e20 + (i) * 4)
#define NV097_SET_BACK_SPECULAR_PARAMS(i)            (0x1e28 + (i) * 4)
#define NV097_SET_COMBINER_COLOR_OCW(i)              (0x1e40 + (i) * 4)
#define   NV097_SET_COMBINER_COLOR_OCW_SUM_DST_REG_C        0x00000c00
#define   NV097_SET_COMBINER_COLOR_OCW_SUM_DST_REG_D        0x00000d00
#define   NV097_SET_COMBINER_COLOR_OCW_OP_NOSHIFT_BIAS      0x00008000
#define   NV097_SET_COMBINER_COLOR_OCW_OP_SHIFTLEFTBY1      0x00010000
#define   NV097_SET_COMBINER_COLOR_OCW_OP_SHIFTLEFTBY1_BIAS 0x00018000
#define   NV097_SET_COMBINER_COLOR_OCW_OP_SHIFTLEFTBY2      0x00020000
#define NV097_SET_COMBINER_CONTROL                   0x1e60
#define NV097_SET_SHADOW_ZSLOPE_THRESHOLD            0x1e68
#define NV097_SET_SHADOW_DEPTH_FUNC                  0x1e6c
#define NV097_SET_SHADER_STAGE_PROGRAM               0x1e70
#define   NV097_SET_SHADER_STAGE_PROGRAM_NONE        0
#define   NV097_SET_SHADER_STAGE_PROGRAM_2D_PROJECTIVE 1
#define   NV097_SET_SHADER_STAGE_PROGRAM_3D_PROJECTIVE 2
#define   NV097_SET_SHADER_STAGE_PROGRAM_CUBE_MAP    3
#define   NV097_SET_SHADER_STAGE_PROGRAM_BUMPENVMAP  6
#define   NV097_SET_SHADER_STAGE_PROGRAM_BUMPENVMAP_LUMINANCE 7
#define NV097_SET_DOT_RGBMAPPING                     0x1e74
#define NV097_SET_SHADER_OTHER_STAGE_INPUT           0x1e78
#define NV097_SET_TRANSFORM_EXECUTION_MODE           0x1e94
#define NV097_SET_TRANSFORM_PROGRAM_LOAD             0x1e9c
#define NV097_SET_TRANSFORM_PROGRAM_START            0x1ea0
#define NV097_SET_TRANSFORM_CONSTANT_LOAD            0x1ea4

#endif
