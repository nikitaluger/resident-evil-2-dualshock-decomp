/* identical to func_8005ECFC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_BITS_F32(expr) (m2c_bits = (u32)(expr), *(f32 *)&m2c_bits)
extern u32 m2c_bits;
#define M2C_PTR_FROM_F32(type, expr) ((type)(m2c_fbits = (expr), *(u32 *)&m2c_fbits))
extern f32 m2c_fbits;
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

M2C_UNK textureMoveAll(void *, s32, M2C_UNK, s32);
M2C_UNK textureMoveGt3(void *, s32, M2C_UNK, s32, s8 *);
M2C_UNK textureMoveGt4(void *, s32, M2C_UNK, s32, M2C_UNK *);

/**
 * When the model's texture-reset flag is set, clears it and restores mouth/neck texture regions
 * and related part texture state for the entity's model parts.
 */
void setupMouthNeckTextures(register void *entity) {
    s8 *parts;
    s32 *savedTmd2;
    s32 *savedPacket;
    s32 *savedPacket2;
    s32 *savedTmd;
    u8 mouthGt3Indices[] = {
        0x20, 0x01, 0x08, 0x09, 0x0A, 0x0C, 0x0D, 0x15, 0x16, 0x1A, 0x1B, 0x1C, 0x1D, 0x1E, 0x1F, 0x20,
        0x21, 0x22, 0x23, 0x25, 0x26, 0x27, 0x28, 0x29, 0x2A, 0x2B, 0x2C, 0x2D, 0x2E, 0x2F, 0x30, 0x31, 0x43
    };
    u8 mouthGt4Indices[] = {
        0x0B, 0x08, 0x0A, 0x0E, 0x10, 0x11, 0x12, 0x13, 0x15, 0x16, 0x1E, 0x25
    };
    u8 neckGt3Indices[] = {
        0x0B, 0x0B, 0x0E, 0x0F, 0x10, 0x17, 0x18, 0x24, 0x36, 0x37, 0x3D, 0x3E
    };
    u8 neckGt4Indices[] = {
        0x04, 0x03, 0x05, 0x0F, 0x23
    };

    if ((M2C_FIELD(entity, u16 *, 0x10E) & 0x100) != 0) {
        s8 *temp;
        temp = M2C_FIELD(entity, s8 **, 0x198);
        parts = temp;
        M2C_FIELD(entity, u16 *, 0x10E) &= 0xFEFF;
        savedTmd = M2C_FIELD(parts, s32 **, 0xAC8);
        savedTmd2 = M2C_FIELD(parts, s32 **, 0xAD0);
        savedPacket = M2C_FIELD(parts, s32 **, 0xACC);
        savedPacket2 = M2C_FIELD(parts, s32 **, 0xAD4);
        M2C_FIELD(parts, s32 *, 0xAC0) = 0;
        M2C_FIELD(parts, s32 **, 0xB4) = savedTmd;
        M2C_FIELD(parts, s32 **, 0xBC) = savedTmd2;
        M2C_FIELD(parts, s32 **, 0xB8) = savedPacket;
        M2C_FIELD(parts, s32 **, 0xC0) = savedPacket2;
        M2C_FIELD(M2C_FIELD(entity, s8 **, 0x198), s32 *, 0x158) = 0;
        M2C_FIELD(M2C_FIELD(entity, s8 **, 0x198), s32 *, 0x204) = 0;
        M2C_FIELD(M2C_FIELD(entity, s8 **, 0x198), s32 *, 0x2B0) = 0;
        M2C_FIELD(M2C_FIELD(entity, s8 **, 0x198), s32 *, 0x35C) = 0;
        M2C_FIELD(M2C_FIELD(entity, s8 **, 0x198), s32 *, 0x408) = 0;
        M2C_FIELD(M2C_FIELD(entity, s8 **, 0x198), s32 *, 0x4B4) = 0;
        parts = M2C_FIELD(entity, s8 **, 0x198) + 0x564;
        textureMoveGt3(parts, M2C_FIELD(entity, u8 *, 0x104) + 2, 0xC0FFFA, M2C_FIELD(entity, u8 *, 0x105) + 0x1E2, mouthGt3Indices);
        textureMoveGt4(parts, M2C_FIELD(entity, u8 *, 0x104) + 2, 0xC0FFFA, M2C_FIELD(entity, u8 *, 0x105) + 0x1E2, mouthGt4Indices);
        textureMoveGt3(parts, M2C_FIELD(entity, u8 *, 0x104) + 2, 0xAD0034, M2C_FIELD(entity, u8 *, 0x105) + 0x1E2, neckGt3Indices);
        textureMoveGt4(parts, M2C_FIELD(entity, u8 *, 0x104) + 2, 0xAD0034, M2C_FIELD(entity, u8 *, 0x105) + 0x1E2, neckGt4Indices);
        { { textureMoveAll(M2C_FIELD(entity, s8 **, 0x198) + 4, M2C_FIELD(entity, u8 *, 0x104) + 2, 0, M2C_FIELD(entity, u8 *, 0x105) + 0x1E2); } }
        { { textureMoveAll(M2C_FIELD(entity, s8 **, 0x198) + 0x610, M2C_FIELD(entity, u8 *, 0x104) + 2, 0, M2C_FIELD(entity, u8 *, 0x105) + 0x1E2); } }
        { { textureMoveAll(M2C_FIELD(entity, s8 **, 0x198) + 0x6BC, M2C_FIELD(entity, u8 *, 0x104) + 2, 0, M2C_FIELD(entity, u8 *, 0x105) + 0x1E2); } }
        { { textureMoveAll(M2C_FIELD(entity, s8 **, 0x198) + 0x814, M2C_FIELD(entity, u8 *, 0x104) + 2, 0, M2C_FIELD(entity, u8 *, 0x105) + 0x1E2); } }
        { { textureMoveAll(M2C_FIELD(entity, s8 **, 0x198) + 0x8C0, M2C_FIELD(entity, u8 *, 0x104) + 2, 0, M2C_FIELD(entity, u8 *, 0x105) + 0x1E2); } }
    }
}
