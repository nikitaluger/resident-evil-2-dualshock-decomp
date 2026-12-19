/* identical to func_8003B9E0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

void func_80090358(s32 arg0);
void func_800769F8(void *arg0);
void func_80076B18(s32 arg0, void *arg1, s32 arg2, s32 arg3);
s32 func_80028324(void *arg0, s32 arg1);
s32 func_80028368(void *arg0, s32 arg1, void *arg2, s32 arg3);
extern u8 D_800CFBA8;
extern u8 D_800CFBA9;

u32 func_8003B9FC(s8 *pEm, u32 pData, u8 Tpage, u8 Clut) {
    s32 *pOfs;
    s32 *pTmd_top;
    u32 Mem;

    pOfs = (s32 *)(pData + *(s32 *)pData);
    M2C_FIELD(pEm, s32 **, 0x17C) = (s32 *)(pData + pOfs[0]);
    M2C_FIELD(pEm, s32 **, 0x108) = (s32 *)(pData + pOfs[1]);
    M2C_FIELD(pEm, u8 *, 0x105) = Clut;
    M2C_FIELD(pEm, u8 *, 0x104) = Tpage;
    M2C_FIELD(pEm, s32 **, 0x14) = (s32 *)(pData + pOfs[2]);
    D_800CFBA9 = Clut;
    D_800CFBA8 = Tpage;
    do { func_800769F8((void *)(pData + pOfs[3])); } while (0);
    func_80090358(0);
    func_80076B18(1, M2C_FIELD(pEm, s32 **, 0x14), Tpage, Clut);
    pTmd_top = M2C_FIELD(pEm, s32 **, 0x14);
    M2C_FIELD(pEm, s32 **, 0x14) = pTmd_top + 3;
    M2C_FIELD(pEm, s32 **, 0x1C) = pTmd_top + 10;
    Mem = pData + pOfs[3];
    pData = -(-(Mem + 4) + 4);
    func_80028368(pEm, func_80028324(pEm, Mem), M2C_FIELD(pEm, s32 **, 0x108), 1);
    M2C_FIELD(pEm, s16 *, 0x1DE) = 0x1000;
    return pData;
}
