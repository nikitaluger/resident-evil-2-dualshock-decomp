/* identical to func_8002BDA8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

extern char D_800DFA98[];

void func_8002BDA8(u32 arg0, u32 arg1) {
    s8 *pMain = (s8 *)D_800DFA98;
    u32 i;

    M2C_FIELD(pMain, u8 *, 0x274) = (u8)arg0;
    if (arg0 == 2) {
        for (i = 0; i < 2; i++) {
            M2C_FIELD(pMain, s32 *, (i * 0x98) + 0x8C) = arg1;
            M2C_FIELD(pMain, s32 *, (i * 0x98) + 0x90) = 0;
            M2C_FIELD(pMain, s32 *, (i * 0x98) + 0x94) = 0xF00140;
        }
    }
}
