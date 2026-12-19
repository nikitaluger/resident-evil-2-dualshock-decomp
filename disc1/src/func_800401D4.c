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

extern s32 gSystemFlg[];
extern s16 D_800CFD4E;
extern s16 D_800D482A;
extern u16 D_800CFD4C;
extern u8 D_800CFDCB;

u32 func_800401D4(s32 Down_life, u32 Mode) {
    s8 *pPl;

    pPl = (s8 *)&D_800CFD4C - 0x154;
    if (((gSystemFlg[0] & 0x40) || (D_800CFD4E > 120)) && Down_life < 41) {
        Down_life += Down_life >> 1;
    }
    if (D_800D482A == 3) {
        if (Down_life < 30) {
            Down_life *= 5;
        } else if (Down_life < 60) {
            Down_life <<= 1;
        }
    }
    M2C_FIELD(pPl, u16 *, 0x156) = M2C_FIELD(pPl, u16 *, 0x156) - Down_life;

    if (Mode == 1) {
        if ((s16)M2C_FIELD(pPl, u16 *, 0x156) < 0) {
            M2C_FIELD(pPl, s16 *, 0x156) = 0;
            M2C_FIELD(pPl, u16 *, 0x154) |= 0x1000;
            return 1;
        }
        return 0;
    }

    if (Mode == 0) {
        if ((s16)M2C_FIELD(pPl, u16 *, 0x156) < 0) {
            if (((s16)M2C_FIELD(pPl, u16 *, 0x156) >= -14) && !(M2C_FIELD(pPl, u16 *, 0x154) & 0x1000)) {
                M2C_FIELD(pPl, s16 *, 0x156) = 0;
                M2C_FIELD(pPl, u16 *, 0x154) |= 0x1000;
                return 1;
            }
            M2C_FIELD(pPl, u8 *, 0x1D3) |= 0x80;
            gSystemFlg[0] |= 0x04000000;
            return 2;
        }
        return 0;
    }
}
