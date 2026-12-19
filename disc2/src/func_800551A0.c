/* identical to func_800551C8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

extern s32 *D_800CE510[];
extern void *D_800EAD4C;
extern void (*D_800A7380[])(void *);

s32 func_800551A0(void *pSce) {
    s8 *pArg;
    s8 *pCAot;

    pCAot = (s8 *)D_800CE510[(*(u8 *)((s8 *)(*(u8 **)((s8 *)pSce + 0x1C)) + 1))];
    D_800EAD4C = pCAot;
    pArg = pCAot + 0x14;
    if (((*(u8 *)((s8 *)pCAot + 1)) & 0x80) == 0) {
        pArg = pCAot + 0xC;
    }
    D_800A7380[(*(u8 *)((s8 *)pCAot + 0))](pArg);
    pCAot = (s8 *)(*(u8 **)((s8 *)pSce + 0x1C)); pCAot += 2; (*(u8 **)((s8 *)pSce + 0x1C)) = (u8 *)pCAot;
    return 1;
}
