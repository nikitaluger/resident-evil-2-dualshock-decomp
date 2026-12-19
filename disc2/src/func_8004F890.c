/* identical to func_8004F8B8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

s32 func_8004F890(s32 Pos_x, s32 Pos_z, s32 R, s8 *pT_xz) {
    s32 Pos_y;

    switch (((u16)M2C_FIELD(pT_xz, u16 *, 0xA) & 0x30) >> 4) {
    case 0:
        Pos_y = (Pos_x - (M2C_FIELD(pT_xz, s16 *, 0) + M2C_FIELD(pT_xz, u16 *, 4))) * 0x708;
        R = -Pos_y / M2C_FIELD(pT_xz, u16 *, 4);
        break;
    case 1:
        Pos_y = (M2C_FIELD(pT_xz, s16 *, 0) - Pos_x) * 0x708;
        R = -Pos_y / M2C_FIELD(pT_xz, u16 *, 4);
        break;
    case 2:
        Pos_y = (Pos_z - (M2C_FIELD(pT_xz, s16 *, 2) + M2C_FIELD(pT_xz, u16 *, 6))) * 0x708;
        R = -Pos_y / M2C_FIELD(pT_xz, u16 *, 6);
        break;
    case 3:
        Pos_y = (M2C_FIELD(pT_xz, s16 *, 2) - Pos_z) * 0x708;
        R = -Pos_y / M2C_FIELD(pT_xz, u16 *, 6);
        break;
    }
    if (R >= 0x709) {
        R = 0x708;
    }
    if (R < 0) {
        R = 0;
    }
    return R;
}
