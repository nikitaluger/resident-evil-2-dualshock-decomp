/* identical to func_8002C2B0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

extern u8 D_800CE598;
extern char D_800DFBD4[];

void func_8002C2B0(u32 arg0, u32 arg1, u32 arg2, void *arg3) {
    u32 Color;
    u8 alpha;
    s8 *pF;

    pF = (s8 *)D_800DFBD4 + arg0 * 0x4C;
    alpha = M2C_FIELD(pF, u8 *, 0x13);
    M2C_FIELD(pF, s16 *, 0) = (s16)arg1;
    Color = arg2 | alpha << 0x18;
    M2C_FIELD(pF, s32 *, (D_800CE598 * 0x10) + 0x10) = Color;
    if (arg3 != NULL) {
        M2C_FIELD(pF, s32 *, 0x44) = M2C_FIELD(arg3, s32 *, 0);
        M2C_FIELD(pF, s32 *, 0x48) = M2C_FIELD(arg3, s32 *, 4);
    } else {
        M2C_FIELD(pF, s32 *, 0x44) = 0;
        M2C_FIELD(pF, s32 *, 0x48) = 0xF00140;
    }
}
