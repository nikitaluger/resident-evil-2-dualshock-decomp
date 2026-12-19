/* identical to func_8005478C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

void func_8005485C(u16 arg0);
extern s32 D_800CFB90[];
extern u8 D_800DFBD3;

s32 func_80054764(void *pSce) {
    u32 D0;
    s32 *pStatus_flg;

    pStatus_flg = D_800CFB90;
    *pStatus_flg |= 0x100;
    D0 = M2C_FIELD(M2C_FIELD(pSce, u8 **, 0x1C), u8 *, 1);
    func_8005485C(D0 & 0x7F);
    *pStatus_flg |= 0x100000;
    if ((D0 & 0x80) != 0) {
        D_800DFBD3 = 0;
    }
    M2C_FIELD(pSce, u8 **, 0x1C) = M2C_FIELD(pSce, u8 **, 0x1C) + 2;
    return 1;
}
