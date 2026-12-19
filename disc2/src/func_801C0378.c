/* identical to func_801C0378 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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
u32 func_80012FB8(u32 arg0, u32 *arg1, u32 arg2, u8 *arg3);
M2C_UNK func_80019024(void *arg0, void *arg1);
M2C_UNK func_801C026C(void *arg0, s32 arg1);
extern u8 D_800CFBA8;
extern u8 D_800CFBA9;
extern s32 D_800CE2D4;
extern s8 D_801C4314;
extern u8 D_801BFA20[];
extern s32 D_801C3A98;

s32 func_801C0378(s8 *pEm, u32 pData, u8 Tpage, u8 Clut) {
    s32 *pOfs;
    s32 *pTmd_top;
    u32 Mem;
    u32 var_s5;

    func_80012FB8(*(u16 *)((s8 *)&D_801C3A98 + 0x90 + (D_801C4314 * 2)), (u32 *)pData, 0, D_801BFA20);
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
    pData = pData + pOfs[3];
    if (M2C_FIELD(pEm, u8 *, 8) == 0xE) {
        var_s5 = pData;
        pData += 0x2800;
    }
    pData = func_80028324(pEm, pData);
    D_800CE2D4 = pData;
    pData = func_80028368(pEm, pData, M2C_FIELD(pEm, s32 **, 0x108), 1);
    if (M2C_FIELD(pEm, u8 *, 8) == 0xE) {
        func_80019024(pEm, (void *)var_s5);
        *M2C_FIELD(pEm, s32 **, 0x198) |= 0x4000;
    }
    M2C_FIELD(pEm, s16 *, 0x1DE) = 0x1000;
    func_801C026C(pEm, pData);
    return pData;
}
