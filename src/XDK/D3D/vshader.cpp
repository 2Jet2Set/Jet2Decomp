// Pch: precomp.hpp
/* Vertex shaders: their creation, and the parsing of declarations and programs into the push buffer. */
#include "precomp.hpp"
#define FVF_TEXCOORD_NUMBER(fvf) (((fvf) & 0xf00) >> 8)
#define VSHADER_BATCH_LIMIT 8
#define AUTONONE 0
#define AUTONORMAL 1
#define AUTOTEXCOORD 2
namespace D3D {

// Address: 0x0019DDA8
VertexShader g_FvfVertexShader;

// Address: 0x0019DCE8
Stream g_Stream[16];

// Address: 0x0019A488
D3DCONST DWORD g_TextureCount[] = { 2, 3, 4, 1 };

// Address: 0x0019A3C8
D3DCONST DWORD g_PassthruProgramSpecularFog[48] =
{
    0x00000000, 0x0020001b, 0x0836106c, 0x2f100ff8,
    0x00000000, 0x0420061b, 0x083613fc, 0x5011f818,
    0x00000000, 0x002008ff, 0x0836106c, 0x2070f828,
    0x00000000, 0x0240081b, 0x1436186c, 0x2f20f824,
    0x00000000, 0x0060201b, 0x2436106c, 0x3070f800,
    0x00000000, 0x00200200, 0x0836106c, 0x2070f830,
    0x00000000, 0x00200e1b, 0x0836106c, 0x2070f838,
    0x00000000, 0x0020101b, 0x0836106c, 0x2070f840,
    0x00000000, 0x0020121b, 0x0836106c, 0x2070f848,
    0x00000000, 0x0020141b, 0x0836106c, 0x2070f850,
    0x00000000, 0x0020161b, 0x0836106c, 0x2070f858,
    0x00000000, 0x0020181b, 0x0836106c, 0x2070f861,
};

// Address: 0x0019A318
D3DCONST DWORD g_PassthruProgramZFog[44] =
{
    0x00000000, 0x022000aa, 0x0836086c, 0x201ff828,
    0x00000000, 0x0020081b, 0x0836106c, 0x2070f820,
    0x00000000, 0x0420061b, 0x083613fc, 0x5011f818,
    0x00000000, 0x00200e1b, 0x0836106c, 0x2070f838,
    0x00000000, 0x0240021b, 0x14361800, 0x2f20f834,
    0x00000000, 0x0060201b, 0x2436106c, 0x3070f800,
    0x00000000, 0x0020101b, 0x0836106c, 0x2070f840,
    0x00000000, 0x0020121b, 0x0836106c, 0x2070f848,
    0x00000000, 0x0020141b, 0x0836106c, 0x2070f850,
    0x00000000, 0x0020161b, 0x0836106c, 0x2070f858,
    0x00000000, 0x0020181b, 0x0836106c, 0x2070f861,
};

// Address: 0x0019A258
D3DCONST DWORD g_PassthruProgramWFog[48] =
{
    0x00000000, 0x0020001b, 0x0836106c, 0x2f100ff8,
    0x00000000, 0x0420061b, 0x083613fc, 0x5011f818,
    0x00000000, 0x0400001b, 0x083613fc, 0x2070f82c,
    0x00000000, 0x0240081b, 0x1436186c, 0x2f20f824,
    0x00000000, 0x0060201b, 0x2436106c, 0x3070f800,
    0x00000000, 0x00200200, 0x0836106c, 0x2070f830,
    0x00000000, 0x00200e1b, 0x0836106c, 0x2070f838,
    0x00000000, 0x0020101b, 0x0836106c, 0x2070f840,
    0x00000000, 0x0020121b, 0x0836106c, 0x2070f848,
    0x00000000, 0x0020141b, 0x0836106c, 0x2070f850,
    0x00000000, 0x0020161b, 0x0836106c, 0x2070f858,
    0x00000000, 0x0020181b, 0x0836106c, 0x2070f861,
};

// Address: 0x0019A228
D3DCONST DWORD g_FixedFunctionPipelineConstants[12] =
{
    0x00000000, 0x3f000000, 0x3f800000, 0x40000000,
    0xbf800000, 0x00000000, 0x3f800000, 0x40000000,
    0x00000000, 0x00000000, 0xbf800000, 0x00000000,
};

// Address: 0x0018FA90
// Status: matching
void __stdcall InitializeVertexShaderFromFvf(
    VertexShader* pVertexShader,
    DWORD Fvf)
{
    DWORD offset;
    DWORD position;
    DWORD i;
    DWORD weights;

    pVertexShader->Flags = 0;
    pVertexShader->Dimensionality = 0;

    // Kelvin doesn't let us use a type of '0' with a size of '0', so
    // we have to run through and stamp the values:

    for (i = 0; i < 16; i++)
    {
        pVertexShader->Slot[i].SizeAndType = SIZEANDTYPE_DISABLED;
    }

    position = Fvf & D3DFVF_POSITION_MASK;

    offset = 0;

    if (position == D3DFVF_XYZRHW)
    {
        pVertexShader->Flags |= VERTEXSHADER_PASSTHROUGH;

        pVertexShader->Slot[D3DVSDE_POSITION].SizeAndType
             = NV097_VERTEX_FORMAT_SIZE(4)
             | NV097_VERTEX_FORMAT_FLOAT;

        offset = 4 * sizeof(float);
    }
    else if (position != 0)
    {
        pVertexShader->Slot[D3DVSDE_POSITION].SizeAndType
             = NV097_VERTEX_FORMAT_SIZE(3)
             | NV097_VERTEX_FORMAT_FLOAT;

        offset = 3 * sizeof(float);

        if (position >= D3DFVF_XYZB1)
        {
            weights = ((position - D3DFVF_XYZB1) >> 1) + 1;

            if (position == D3DFVF_XYZB1)
            {
                ASSERT(weights == 1);
            }
            else if (position == D3DFVF_XYZB4)
            {
                ASSERT(weights == 4);
            }

            pVertexShader->Slot[D3DVSDE_BLENDWEIGHT].Offset = offset;
            pVertexShader->Slot[D3DVSDE_BLENDWEIGHT].SizeAndType
                 = NV097_VERTEX_FORMAT_SIZE(weights)
                 | NV097_VERTEX_FORMAT_FLOAT;

            offset += weights * sizeof(float);
        }
    }

    if (Fvf & D3DFVF_NORMAL)
    {
        pVertexShader->Slot[D3DVSDE_NORMAL].Offset = offset;
        pVertexShader->Slot[D3DVSDE_NORMAL].SizeAndType
             = NV097_VERTEX_FORMAT_SIZE(3)
             | NV097_VERTEX_FORMAT_FLOAT;

        offset += 3 * sizeof(float);
    }

    if (Fvf & D3DFVF_DIFFUSE)
    {
        pVertexShader->Slot[D3DVSDE_DIFFUSE].Offset = offset;
        pVertexShader->Slot[D3DVSDE_DIFFUSE].SizeAndType
             = NV097_VERTEX_FORMAT_SIZE(4)
             | NV097_VERTEX_FORMAT_UB_D3D;

        pVertexShader->Flags |= VERTEXSHADER_HASDIFFUSE;

        offset += sizeof(DWORD);
    }

    if (Fvf & D3DFVF_SPECULAR)
    {
        pVertexShader->Slot[D3DVSDE_SPECULAR].Offset = offset;
        pVertexShader->Slot[D3DVSDE_SPECULAR].SizeAndType
             = NV097_VERTEX_FORMAT_SIZE(4)
             | NV097_VERTEX_FORMAT_UB_D3D;

        pVertexShader->Flags |= VERTEXSHADER_HASSPECULAR;

        offset += sizeof(DWORD);
    }

    DWORD numTextures = FVF_TEXCOORD_NUMBER(Fvf);
    DWORD textureFormats = Fvf >> 16;

    ASSERT(numTextures <= D3DDP_MAXTEXCOORD);

    // Handle the texture encoding:

    for (i = 0; i < numTextures; i++, textureFormats >>= 2)
    {
        DWORD count = g_TextureCount[textureFormats & 3];
        DWORD size = count << 2;

        pVertexShader->Slot[i + D3DVSDE_TEXCOORD0].Offset = offset;
        pVertexShader->Slot[i + D3DVSDE_TEXCOORD0].SizeAndType
            = NV097_VERTEX_FORMAT_SIZE(count)
            | NV097_VERTEX_FORMAT_FLOAT;

        pVertexShader->Dimensionality |= (count << (i * 8));

        offset += size;
    }
}

#define VSHADER_TYPE_ORDINARY 0x2078
#define VSHADER_TYPE_STATE 0x7378

// ShadowVertexShaderState
// Address: 0x0018FBD0
// Status: matching
// Parses the function stream and updates the shadowed copies of the constant
// registers and program slots. pConstants is uninitialized until the first
// constant-load entry.
void WINAPI ShadowVertexShaderState(
    VertexShader *pVertexShader,
    DWORD Address)
{
    CDevice *pDevice = g_pDevice;

    DWORD *pProgramAndConstants = pVertexShader->ProgramAndConstants;

    DWORD *pSlots = &pDevice->m_VertexShaderProgramSlots[Address][0];

    FLOAT *pConstants;
    DWORD constantSlot;

    do {
        DWORD methodEncode = *pProgramAndConstants++;
        DWORD count = methodEncode >> 18;

        if (count == 1)
        {
            constantSlot = *pProgramAndConstants;

            pConstants = &pDevice->m_VertexShaderConstants[constantSlot][0];
        }
        else if ((methodEncode & 0xffff) == NV097_SET_TRANSFORM_PROGRAM)
        {
            memcpy(pSlots, pProgramAndConstants, count * sizeof(DWORD));

            pSlots += count;
        }
        else
        {
            memcpy(pConstants, pProgramAndConstants, count * sizeof(DWORD));

            pConstants += count;
        }

        pProgramAndConstants += count;

    } while (*pProgramAndConstants != 0);
}
// Address: 0x0018FC80
// Status: matching
PPUSH __stdcall ParseProgram(
    PPUSH pDst,
    const DWORD* pProgram,
    DWORD Dwords) // 'pProgram' size, in dwords
{
    DWORD batchSize;
    PPUSH pPush = (DWORD *)pDst;

    do {
        batchSize = min(Dwords, 4 * VSHADER_BATCH_LIMIT); // In dwords

        *pPush = D3DPUSH_ENCODE(NV097_SET_TRANSFORM_PROGRAM, batchSize);

        memcpy((void*) (pPush + 1), pProgram, batchSize * sizeof(DWORD));

        pProgram += batchSize;
        pPush += batchSize + 1;

    } while ((Dwords -= batchSize) != 0);

    return pPush;
}

// Address: 0x0018FCF0
// Status: matching
void __stdcall ParseDeclarationStream(
    VertexShader* pVertexShader,
    const DWORD* pDeclaration,
    BOOL IsFixedFunction)
{
    DWORD offset = 0;
    DWORD streamIndex = 0;
    DWORD count;
    DWORD sizeAndType;
    DWORD dimensionality;
    DWORD reg;

    while (TRUE)
    {
        DWORD token = *pDeclaration++;

        switch (token & D3DVSD_TOKENTYPEMASK)
        {
        case D3DVSD_MAKETOKENTYPE(D3DVSD_TOKEN_STREAM):
            ASSERTMSG((token & 0x0ffffff0) == 0,
                      "Bad declaration STREAM token");

            streamIndex = token & 0xf;
            offset = 0;
            break;

        default:
            NODEFAULT("Unidentified token");
        case D3DVSD_MAKETOKENTYPE(D3DVSD_TOKEN_STREAMDATA):
            if (token & 0x10000000)
            {
                // Skip case (both D3DVSD_SKIP and D3DVSD_SKIPBYTES):

                ASSERTMSG((token & 0x07f0ffff) == 0,
                          "Bad declaration SKIP token");

                count = (token & D3DVSD_SKIPCOUNTMASK) >> D3DVSD_SKIPCOUNTSHIFT;

                if (!(token & 0x08000000))
                {
                    count <<= 2;
                }

                offset += count;
            }
            else
            {
                ASSERTMSG((token & 0x0f00ffe0) == 0,
                          "Bad declaration REG token");

                sizeAndType = (token & D3DVSD_DATATYPEMASK) >> D3DVSD_DATATYPESHIFT;
                reg = (token & D3DVSD_VERTEXREGMASK) >> D3DVSD_VERTEXREGSHIFT;


                pVertexShader->Slot[reg].Offset = offset;
                pVertexShader->Slot[reg].StreamIndex = streamIndex;
                pVertexShader->Slot[reg].SizeAndType = sizeAndType;
                pVertexShader->Slot[reg].Flags = AUTONONE;

                if (IsFixedFunction)
                {
                    if ((reg >= D3DVSDE_TEXCOORD0) && (reg <= D3DVSDE_TEXCOORD3))
                    {
                        // Compute dimensionality, watching for the 3W and
                        // CMP special cases:

                        dimensionality = (sizeAndType & 0xf0) >> 4;
                        if (dimensionality == 7)
                            dimensionality = 4;
                        else if (sizeAndType == D3DVSDT_NORMPACKED3)
                            dimensionality = 3;

                        DWORD shift = 8 * (reg - D3DVSDE_TEXCOORD0);

                        ASSERT((pVertexShader->Dimensionality
                                    & (0xff << shift)) == 0);

                        pVertexShader->Dimensionality
                            |= (dimensionality << shift);
                    }
                    if (reg == D3DVSDE_DIFFUSE)
                    {
                        pVertexShader->Flags |= VERTEXSHADER_HASDIFFUSE;
                    }
                    if (reg == D3DVSDE_SPECULAR)
                    {
                        pVertexShader->Flags |= VERTEXSHADER_HASSPECULAR;
                    }
                    if (reg == D3DVSDE_BACKDIFFUSE)
                    {
                        pVertexShader->Flags |= VERTEXSHADER_HASBACKDIFFUSE;
                    }
                    if (reg == D3DVSDE_BACKSPECULAR)
                    {
                        pVertexShader->Flags |= VERTEXSHADER_HASBACKSPECULAR;
                    }
                }

                // Finally, advance the current offset based on the size of
                // the attribute:

                offset += g_UnitsOfElement[(sizeAndType & 0xf0) >> 4]
                        * g_BytesPerUnit[sizeAndType & 0xf];
            }
            break;

        case D3DVSD_MAKETOKENTYPE(D3DVSD_TOKEN_TESSELLATOR):
            reg = (token & D3DVSD_VERTEXREGMASK) >> D3DVSD_VERTEXREGSHIFT;

            pVertexShader->Slot[reg].Offset = 0;
            pVertexShader->Slot[reg].StreamIndex = 0;
            pVertexShader->Slot[reg].SizeAndType = SIZEANDTYPE_DISABLED;
            pVertexShader->Slot[reg].Source = (BYTE)
                ((token & D3DVSD_VERTEXREGINMASK) >> D3DVSD_VERTEXREGINSHIFT);

            // Is this a vertex normal definition or a UV definition?

            if (token & 0x10000000)
            {
                pVertexShader->Slot[reg].Flags = AUTOTEXCOORD;
            }
            else
            {
                pVertexShader->Slot[reg].Flags = AUTONORMAL;
            }
            break;

        case D3DVSD_MAKETOKENTYPE(D3DVSD_TOKEN_CONSTMEM):
            ASSERTMSG((token & 0x01ffff00) == 0,
                      "Bad delcaration CONST token");

            count = (token & D3DVSD_CONSTCOUNTMASK) >> D3DVSD_CONSTCOUNTSHIFT;

            pDeclaration += (4 * count);
            break;

        case D3DVSD_MAKETOKENTYPE(D3DVSD_TOKEN_NOP):
            break;

        case D3DVSD_MAKETOKENTYPE(D3DVSD_TOKEN_END):
            return;

        }
    }
}

// Address: 0x0018FE90
// Status: matching
DWORD __stdcall ParseDeclarationConstants(
    const DWORD* pDeclaration,
    PPUSH pPushStart)
{
    PPUSH pPush = pPushStart;
    DWORD oldAddress = 0xdeadbeef;
    DWORD size = 0;

    while (TRUE)
    {
        DWORD token = *pDeclaration++;

        if (token == D3DVSD_END())
        {
            ASSERT((pPush == NULL) || (pPush == pPushStart + size));

            return size;
        }

        if ((token & D3DVSD_TOKENTYPEMASK)
                == D3DVSD_MAKETOKENTYPE(D3DVSD_TOKEN_CONSTMEM))
        {
            DWORD count = (token & D3DVSD_CONSTCOUNTMASK) >>
                D3DVSD_CONSTCOUNTSHIFT;

            DWORD address = (token & D3DVSD_CONSTADDRESSMASK) >>
                D3DVSD_CONSTADDRESSSHIFT;

            // Note that the macros already pre-bias the constant address
            // by 96:

            // Set the start address:

            if (address != oldAddress + 1)
            {
                if (pPush)
                {
                    pPush[0] = D3DPUSH_ENCODE(NV097_SET_TRANSFORM_CONSTANT_LOAD, 1);
                    pPush[1] = address;
                    pPush += 2;
                }

                size += 2;
            }

            oldAddress = address;

            // The transform constant register is replicated only 32 times,
            // which means that we can only load 8 'slots' in a single batch:

            DWORD batchSize;

            do {
                batchSize = min(count, VSHADER_BATCH_LIMIT);

                if (pPush)
                {
                    *pPush++ = D3DPUSH_ENCODE(NV097_SET_TRANSFORM_CONSTANT, 4 * batchSize);

                    memcpy((void*) pPush, pDeclaration, 4 * batchSize * sizeof(DWORD));

                    pPush += 4 * batchSize;
                }

                pDeclaration += 4 * batchSize;

                size += 4 * batchSize + 1;

                address += batchSize;

            } while ((count -= batchSize) != 0);
        }
    }
}

// D3DDevice_CreateVertexShader
// Address: 0x0018FF90
// Status: matching
extern "C"
HRESULT WINAPI D3DDevice_CreateVertexShader(
    CONST DWORD* pDeclaration,
    CONST DWORD* pFunction,
    DWORD* pHandle,
    DWORD Usage)
{
    DWORD shaderType;
    DWORD shaderLength;

    if (pFunction != NULL)
    {
        shaderType = *((WORD*) pFunction);
        shaderLength = *((WORD*) pFunction + 1);
    }

    DWORD programSize = 0;

    if (pFunction != NULL)
    {
        programSize = 16 * shaderLength;

        // Every 32 dwords requires another DWORD to account for a new
        // NV097_SET_TRANSFORM_CONSTANT instruction.
        programSize += 4 * ((programSize + 127) / 128);
    }

    DWORD constantsSize = 0;

    if (pDeclaration != NULL)
    {
        constantsSize = 4 * ParseDeclarationConstants(pDeclaration, NULL);
    }

    DWORD programAndConstantsSize = programSize + constantsSize;

    // The structure declares ProgramAndConstants[1], giving room for the
    // terminating zero dword.
    VertexShader* pVertexShader = (VertexShader*) GlobalAlloc(0,
                        sizeof(*pVertexShader) + programAndConstantsSize);
    if (pVertexShader == NULL)
    {
        return E_OUTOFMEMORY;
    }

    memset(pVertexShader, 0, sizeof(*pVertexShader));

    pVertexShader->RefCount = 1;
    pVertexShader->Flags = Usage;

    // Kelvin does not accept a type of 0 with a size of 0, so every slot is
    // stamped disabled first.
    for (DWORD i = 0; i < 16; i++)
    {
        pVertexShader->Slot[i].SizeAndType = SIZEANDTYPE_DISABLED;
    }

    if (pDeclaration != NULL)
    {
        ParseDeclarationStream(pVertexShader,
                               pDeclaration,
                               pFunction == NULL);
    }

    DWORD functionDwords = 0;

    if (pFunction != NULL)
    {
        pVertexShader->Flags |= VERTEXSHADER_PROGRAM;

        if (shaderType != VSHADER_TYPE_ORDINARY)
        {
            pVertexShader->Flags |= VERTEXSHADER_WRITE;
        }
        if (shaderType == VSHADER_TYPE_STATE)
        {
            pVertexShader->Flags |= VERTEXSHADER_STATE;
        }

        pVertexShader->ProgramSize = shaderLength;

        DWORD* pProgramAndConstants = pVertexShader->ProgramAndConstants;

        functionDwords = (DWORD *)ParseProgram(pProgramAndConstants,
                                      pFunction + 1,
                                      4 * shaderLength) - pProgramAndConstants;
    }

    if (pDeclaration != NULL)
    {
        ParseDeclarationConstants(
            pDeclaration,
            pVertexShader->ProgramAndConstants + functionDwords);
    }

    DWORD programAndConstantsDwords = programAndConstantsSize >> 2;

    pVertexShader->ProgramAndConstantsDwords = programAndConstantsDwords;

    // Zero the last dword for easy parsing.
    pVertexShader->ProgramAndConstants[programAndConstantsDwords] = 0;

    // The reserved bit tells a shader handle from an FVF.
    *pHandle = (DWORD) pVertexShader | D3DFVF_RESERVED0;

    return S_OK;
}

// D3DDevice_SetStreamSource
// Address: 0x001900D0
// Status: matching
extern "C"
void WINAPI D3DDevice_SetStreamSource(
    UINT StreamNumber,
    D3DVertexBuffer *pVertexBuffer,
    UINT Stride)
{
    CDevice *pDevice = g_pDevice;

    if (pVertexBuffer)
    {
        InternalAddRef(pVertexBuffer);
    }

    if (g_Stream[StreamNumber].pVertexBuffer)
    {
        pDevice->RecordResourceReadPush(g_Stream[StreamNumber].pVertexBuffer);

        InternalRelease(g_Stream[StreamNumber].pVertexBuffer);
    }

    // An unchanged stride only needs the vertex offsets reprogrammed.
    if (Stride == g_Stream[StreamNumber].Stride)
    {
        D3D__DirtyFlags |= D3DDIRTYFLAG_VERTEXFORMAT_OFFSETS;
    }
    else
    {
        D3D__DirtyFlags |= D3DDIRTYFLAG_VERTEXFORMAT;
    }

    g_Stream[StreamNumber].pVertexBuffer = pVertexBuffer;
    g_Stream[StreamNumber].Stride = Stride;
}

// D3DDevice_LoadVertexShader
// Address: 0x00190160
// Status: matching
extern "C"
void WINAPI D3DDevice_LoadVertexShader(
    DWORD Handle,
    DWORD Address)
{
    CDevice *pDevice = g_pDevice;

    VertexShader *pVertexShader = (VertexShader *)(Handle - D3DFVF_RESERVED0);

    if (!(pDevice->m_StateFlags & STATE_PUREDEVICE))
    {
        ShadowVertexShaderState(pVertexShader, Address);
    }

    DWORD dwordCount = pVertexShader->ProgramAndConstantsDwords;

    PPUSH pPush = XMETAL_StartPushCount(pDevice, dwordCount + 2);

    Push1(pPush, NV097_SET_TRANSFORM_PROGRAM_LOAD, Address);

    memcpy((void *)(pPush + 2), pVertexShader->ProgramAndConstants, 4 * dwordCount);

    pDevice->EndPush(pPush + dwordCount + 2);
}

// D3DDevice_SelectVertexShader
// Address: 0x001901C0
// Status: matching
extern "C"
void WINAPI D3DDevice_SelectVertexShader(
    DWORD Handle,
    DWORD Address)
{
    CDevice *pDevice = g_pDevice;

    if (Handle != 0)
    {
        VertexShader *pVertexShader = (VertexShader *)(Handle - D3DFVF_RESERVED0);

        pDevice->m_pVertexShader = pVertexShader;
        pDevice->m_VertexShaderHandle = Handle;

        D3D__DirtyFlags |= (D3DDIRTYFLAG_VERTEXFORMAT | 0x1000);

        PPUSH pPush = pDevice->StartPush();

        Push2(pPush,
              NV097_SET_TRANSFORM_EXECUTION_MODE,
              6,
              pVertexShader->Flags & 1);

        pPush = CommonSetViewport(pDevice, pPush + 3);

        pDevice->EndPush(pPush);
    }

    PPUSH pPush = pDevice->StartPush();

    Push1(pPush, NV097_SET_TRANSFORM_PROGRAM_START, Address);

    pDevice->EndPush(pPush + 2);

    pDevice->m_VertexShaderStart = Address;
}

// D3DDevice_SetShaderConstantMode
// Address: 0x00190240
// Status: matching
extern "C"
void WINAPI D3DDevice_SetShaderConstantMode(
    DWORD Mode)
{
    CDevice *pDevice = g_pDevice;

    if (Mode & D3DSCM_NORESERVEDCONSTANTS)
    {
        pDevice->m_StateFlags |= STATE_NORESERVEDCONSTANTS;
    }
    else
    {
        pDevice->m_StateFlags &= ~STATE_NORESERVEDCONSTANTS;
    }

    Mode &= ~D3DSCM_NORESERVEDCONSTANTS;

    pDevice->m_ConstantMode = Mode;

    if (Mode == D3DSCM_96CONSTANTS)
    {
        // Dirty all of the fixed function T&L constants:

        D3D__DirtyFlags |= (D3DDIRTYFLAG_LIGHTS |
                            D3DDIRTYFLAG_TEXTURE_TRANSFORM |
                            D3DDIRTYFLAG_TRANSFORM);

        // Reset the remaining fixed function constants.

        PPUSH pPush = pDevice->StartPush();

        Push1(pPush, NV097_SET_TRANSFORM_CONSTANT_LOAD, 60);

        PushCount(pPush + 2,
                  NV097_SET_TRANSFORM_CONSTANT,
                  sizeof(g_FixedFunctionPipelineConstants) / 4);

        memcpy((void *)(pPush + 3), g_FixedFunctionPipelineConstants,
               sizeof(g_FixedFunctionPipelineConstants));

        pPush += 15;

        // Texgen planes are always the identity.

        DumpMatrixTransposed(pPush, D3DPUSH_ENCODE(NV097_SET_TEXGEN_PLANE_S(0), 16),
                             &g_IdentityMatrix);
        DumpMatrixTransposed(pPush + 17, D3DPUSH_ENCODE(NV097_SET_TEXGEN_PLANE_S(1), 16),
                             &g_IdentityMatrix);
        DumpMatrixTransposed(pPush + 34, D3DPUSH_ENCODE(NV097_SET_TEXGEN_PLANE_S(2), 16),
                             &g_IdentityMatrix);
        DumpMatrixTransposed(pPush + 51, D3DPUSH_ENCODE(NV097_SET_TEXGEN_PLANE_S(3), 16),
                             &g_IdentityMatrix);

        // Planar fog plane.

        Push4f(pPush + 68, NV097_SET_FOG_PLANE, 0.0f, 0.0f, 1.0f, 0.0f);

        pDevice->EndPush(pPush + 73);
    }
}

// RestoreVertexShaders
// Address: 0x00190340
// Status: matching
// Intended for use by state blocks and Present to restore any loaded
// vertex shader programs.
void WINAPI RestoreVertexShaders(
    const DWORD *pProgram,
    DWORD Dwords)
{
    CDevice *pDevice = g_pDevice;

    PPUSH pPush = pDevice->StartPush();

    Push1(pPush, NV097_SET_TRANSFORM_PROGRAM_LOAD, 0);

    pPush = (DWORD *)ParseProgram(pPush + 2, pProgram, Dwords);

    pDevice->EndPush(pPush);
}

// D3DDevice_DeleteVertexShader
// Address: 0x00190380
// Status: matching
extern "C"
void WINAPI D3DDevice_DeleteVertexShader(
    DWORD Handle)
{
    VertexShader *pVertexShader = (VertexShader *)(Handle - D3DFVF_RESERVED0);

    if (!IsVertexProgram(Handle))
    {
        DPF_ERR("D3DDevice_DeleteVertexShader - the handle is not a vertex shader's");
    }

    if (--pVertexShader->RefCount == 0)
    {
        MemFree(pVertexShader);
    }
}

// CommonSetPassthroughProgram
// Address: 0x001903A0
// Status: matching
// Loads the passthrough program for XYZRHW vertices, as appropriate for the
// current fog state.
void D3DFASTCALL CommonSetPassthroughProgram(
    CDevice *pDevice)
{
    DWORD programDwords;
    const DWORD *pProgram;

    if (pDevice->m_pVertexShader->Flags & VERTEXSHADER_PASSTHROUGH)
    {
        if (D3D__RenderState[D3DRS_FOGTABLEMODE] == 0)
        {
            programDwords = sizeof(g_PassthruProgramSpecularFog) / sizeof(DWORD);
            pProgram = g_PassthruProgramSpecularFog;
        }
        else if (pDevice->m_StateFlags & STATE_FOGSOURCEZ)
        {
            programDwords = sizeof(g_PassthruProgramZFog) / sizeof(DWORD);
            pProgram = g_PassthruProgramZFog;
        }
        else
        {
            programDwords = sizeof(g_PassthruProgramWFog) / sizeof(DWORD);
            pProgram = g_PassthruProgramWFog;
        }

        PPUSH pPush = XMETAL_StartPushCount(pDevice, 30 + programDwords);

        Push1(pPush, NV097_SET_TRANSFORM_CONSTANT_LOAD, 0);
        PushCount(pPush + 2, NV097_SET_TRANSFORM_CONSTANT, 8);

        float *pConstant = (float *)(pPush + 3);

        float wScale = (D3D__RenderState[D3DRS_ZENABLE] == D3DZB_USEW)
                     ? pDevice->m_InverseWFar * pDevice->m_ZScale
                     : 1.0f;

        pConstant[0] = pDevice->m_SuperSampleScaleX;
        pConstant[1] = pDevice->m_SuperSampleScaleY;
        pConstant[2] = pDevice->m_ZScale;
        pConstant[3] = wScale;

        // Hardware multisampling applies an implicit 0.5 offset.

        float multiSampleOffset = 0;

        if ((pDevice->m_StateFlags & STATE_MULTISAMPLING) &&
            (D3D__RenderState[D3DRS_MULTISAMPLEANTIALIAS]))
        {
            multiSampleOffset = 0.5f;
        }

        pConstant[4] = pDevice->m_ScreenSpaceOffsetX - multiSampleOffset;
        pConstant[5] = pDevice->m_ScreenSpaceOffsetY - multiSampleOffset;

        pConstant[6] = 0.0f;
        pConstant[7] = 0.0f;

        Push1(pPush + 11, NV097_SET_TRANSFORM_PROGRAM_LOAD, 0);

        pPush = (DWORD *)ParseProgram(pPush + 13, pProgram, programDwords);

        pDevice->EndPush(pPush);
    }
}

// D3DDevice_SetVertexShader
// Address: 0x00190490
// Status: matching
// Symbol: _D3DDevice_SetVertexShader@4
// Calling SetVertexShader invalidates any programs loaded via LoadVertexShader.
extern "C"
void WINAPI D3DDevice_SetVertexShader(
    DWORD Handle)
{
    VertexShader *pVertexShader;

    CDevice *pDevice = g_pDevice;

    DWORD previousFlags = pDevice->m_pVertexShader->Flags;
    DWORD previousDimensionality = pDevice->m_pVertexShader->Dimensionality;

    if (IsVertexProgram(Handle))
    {
        pVertexShader = (VertexShader *)(Handle - D3DFVF_RESERVED0);
    }
    else
    {
        pVertexShader = &g_FvfVertexShader;

        InitializeVertexShaderFromFvf(pVertexShader, Handle);
    }

    D3D__DirtyFlags |= D3DDIRTYFLAG_VERTEXFORMAT;

    if (previousDimensionality != pVertexShader->Dimensionality)
    {
        D3D__DirtyFlags |= D3DDIRTYFLAG_TEXTURE_TRANSFORM;
    }

    if (previousFlags != pVertexShader->Flags)
    {
        D3D__DirtyFlags |= (D3DDIRTYFLAG_LIGHTS | D3DDIRTYFLAG_TRANSFORM);
    }

    pDevice->m_pVertexShader = pVertexShader;
    pDevice->m_VertexShaderHandle = Handle;

    if (pVertexShader->Flags & VERTEXSHADER_PROGRAM)
    {
        D3DDevice_LoadVertexShader(Handle, 0);
        D3DDevice_SelectVertexShader(Handle, 0);
        return;
    }

    pDevice->m_VertexShaderStart = 0;

    PPUSH pPush = pDevice->StartPush();

    // Default the vertex attributes that the shader does not supply.

    if (!(pVertexShader->Flags & VERTEXSHADER_HASDIFFUSE))
    {
        pPush[0] = 0x4194c;
        pPush[1] = 0xffffffff;
        pPush += 2;
    }
    if (!(pVertexShader->Flags & VERTEXSHADER_HASSPECULAR))
    {
        pPush[0] = 0x41950;
        pPush[1] = 0;
        pPush += 2;
    }
    if (!(pVertexShader->Flags & VERTEXSHADER_HASBACKDIFFUSE))
    {
        pPush[0] = 0x4195c;
        pPush[1] = 0xffffffff;
        pPush += 2;
    }
    if (!(pVertexShader->Flags & VERTEXSHADER_HASBACKSPECULAR))
    {
        pPush[0] = 0x41960;
        pPush[1] = 0;
        pPush += 2;
    }

    if (pVertexShader->Flags & VERTEXSHADER_PASSTHROUGH)
    {
        Push1(pPush, NV097_SET_TRANSFORM_PROGRAM_START, 0);
        Push2(pPush + 2, NV097_SET_TRANSFORM_EXECUTION_MODE, 6, 0);
        pPush = CommonSetViewport(pDevice, pPush + 5);
        pDevice->EndPush(pPush);
        CommonSetPassthroughProgram(pDevice);
    }
    else
    {
        Push1(pPush, NV097_SET_TRANSFORM_EXECUTION_MODE, 4);
        pPush = CommonSetViewport(pDevice, pPush + 2);
        pDevice->EndPush(pPush);
    }
}

// D3DDevice_SetVertexShaderConstant
// Address: 0x001905F0
// Status: matching
extern "C"
void WINAPI D3DDevice_SetVertexShaderConstant(
    INT Register,
    const void *pConstantData,
    DWORD ConstantCount)
{
    CDevice *pDevice = g_pDevice;

    // Hardware registers 0..95 belong to the fixed function pipeline.

    Register += 96;

    DWORD totalCount = 4 * ConstantCount;

    if (!(pDevice->m_StateFlags & STATE_PUREDEVICE))
    {
        memcpy(&pDevice->m_VertexShaderConstants[Register][0],
               pConstantData,
               totalCount * sizeof(float));
    }

    // 192 slots in batches of 8 (one dword of overhead each) plus 2 for the
    // start address.
    PPUSH pPush = XMETAL_StartPushCount(pDevice, totalCount + 26);

    Push1(pPush, NV097_SET_TRANSFORM_CONSTANT_LOAD, Register);

    // Assembly: rep movsd advances esi and
    // edi, which C does not know after a memcpy.
    _asm {
        mov edi, pPush;
        mov esi, pConstantData
        mov eax, totalCount;
        add edi, 12;
        cmp eax, 32;
        jle last_chunk;

    main_loop:
        mov ecx, 32;
        mov dword ptr [edi - 4], 0x800b80;
        rep movsd;
        add edi, 4;
        sub eax, 32;
        cmp eax, 32;
        jg main_loop;

    last_chunk:
        mov ecx, eax;
        shl eax, 18;
        or eax, 0xb80;
        mov dword ptr [edi - 4], eax;
        rep movsd;
        mov pPush, edi;
    }

    pDevice->EndPush(pPush);
}
}
