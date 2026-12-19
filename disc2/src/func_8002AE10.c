/* identical to func_8002AE10 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

extern char D_800CC1A0[];
extern u8 D_800CE598;
extern char D_800DFD20[];

void func_8002AE10(u32 Ot_no, u32 Prio) {
    s8 *pG;
    s8 *pLine;
    s32 *pOt;
    s32 *pNull;
    u32 Id;

    pG = (s8 *)D_800CC1A0;
    pLine = (s8 *)D_800DFD20;
    Id = D_800CE598;
    switch (Ot_no) {
    case 0:
        pOt = (s32 *)(pG + (Id << 5) + Prio * 4);
        break;
    case 1:
        pOt = (s32 *)(pG + 0x44 + (Id << 12) + Prio * 4);
        break;
    case 2:
        pOt = (s32 *)(pG + 0x2048 + (Id << 6) + Prio * 4);
        break;
    }
    pNull = (s32 *)(pLine + 0x2D10 + Id * 4);
    *pNull = (*pNull & 0xFF000000) | (*pOt & 0xFFFFFF);
    *pOt = (*pOt & 0xFF000000) | ((s32)pNull & 0xFFFFFF);
    M2C_FIELD(pLine, s32 *, 4) = *pNull;
    M2C_FIELD(pLine, s32 **, 8) = pNull;
    M2C_FIELD(pLine, s32 **, 0xC) = pOt;
}
