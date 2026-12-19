/* identical to func_80056DC0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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
#define M2C_PTR_FROM_F32(type, expr) ((type)(m2c_fbits = (expr), *(u32 *)&m2c_fbits)
extern f32 m2c_fbits;
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

s32 func_80056D98(void *pSce) {
    u8 *pData;
    void *pEm;
    u32 Rout;

    pEm = M2C_FIELD(pSce, void **, 0x154);
    pData = M2C_FIELD(pSce, u8 **, 0x1C);
    Rout = ((u32) pData[1] << 8) | 4;
    M2C_FIELD(pEm, u16 *, 0x1D4) = 0;
    M2C_FIELD(pEm, u16 *, 0x1D6) = 0;
    *(u32 *) ((s8 *) pEm + 4) = Rout;
    M2C_FIELD(pSce, u8 **, 0x1C) += 2;
    return 1;
}
