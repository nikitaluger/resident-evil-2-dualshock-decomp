/* identical to func_80057DE4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* identical to func_80057DA8 (matched), with its names changed by decompdecomp */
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

extern u32 keyTrigger;

s32 func_80057DBC(void *pSce) {
    u8 *pData;
    u32 Res;
    u32 Ret;
    u32 Mask;

    pData = M2C_FIELD(pSce, u8 **, 0x1C);
    Res = pData[1];
    Mask = M2C_FIELD(pData, u16 *, 2);
    M2C_FIELD(pSce, u8 **, 0x1C) = pData + 4;
    if ((keyTrigger & Mask) != 0) {
        Ret = Res;
    } else {
        Ret = Res ^ 1;
    }
    return Ret;
}
