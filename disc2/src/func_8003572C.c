/* identical to func_80035710 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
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

s32 func_8002CBE0();
s32 func_8002CD40();
s32 func_80076B18();
extern s32 D_800CE2E4;
extern s32 D_800CE504;
extern char D_800D02DC[];

void func_8003572C(s32 arg0, s32 arg1) {
    s32 temp_v0;
    void *temp_s0;
    void *temp_s1;

    temp_s1 = (arg0 * 0x1F8) + D_800D02DC;
    if (D_800CE504 != arg1) {
        D_800CE504 = arg1;
        func_80076B18(1, arg1, M2C_FIELD(temp_s1, u8 *, 0x104), M2C_FIELD(temp_s1, u8 *, 0x105));
    }
    temp_s0 = temp_s1 + 0x10;
    M2C_FIELD(temp_s1, s32 *, 0x14) = (s32) (arg1 + 0xC);
    M2C_FIELD(temp_s1, s32 *, 4) = 0;
    M2C_FIELD(temp_s1, s32 *, 0x1C) = (s32) (arg1 + 0x28);
    M2C_FIELD(temp_s1, s32 *, 0x7C) = 0x808080;
    temp_v0 = func_8002CBE0(temp_s0, D_800CE2E4, 0);
    D_800CE2E4 = temp_v0;
    D_800CE2E4 = func_8002CD40(temp_s0, temp_v0, 0);
}


