/* identical to func_8005DA94 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

s32 func_80077318();
s32 func_80019024();
extern s32 D_800CE2E4;
extern s32 D_800CFB90;
extern char D_800D47EC[];
extern u16 D_800D4B3C;
extern s32 func_800652D4;
extern s32 func_800652F4;

void func_8005DA6C(void *arg0) {
    s32 temp_a1;
    s32 temp_a2;
    s32 temp_a3;
    s32 temp_t0;
    s32 temp_a0;
    u16 temp_v1;
    u16 temp_v1_2;
    void *temp_s0;
    void *temp_v0;
    void *temp_v1_3;

    temp_v1 = M2C_FIELD(arg0, u16 *, 0x10E);
    if (temp_v1 & 0x400) {
        M2C_FIELD(arg0, u16 *, 0x10E) = (u16) (temp_v1 | 0x800);
    }
    M2C_FIELD(M2C_FIELD(arg0, s32 **, 0x198), s32 *, 0xA14) = 0;
    temp_v1_2 = M2C_FIELD(arg0, u16 *, 0x10E);
    if (temp_v1_2 & 0x800) {
        temp_v0 = M2C_FIELD(arg0, s32 **, 0x198);
        M2C_FIELD(arg0, u16 *, 0x10E) = (u16) (temp_v1_2 & 0xF7FF);
        temp_t0 = M2C_FIELD(temp_v0, s32 *, 0x76C);
        temp_a3 = M2C_FIELD(temp_v0, s32 *, 0xA1C);
        temp_a2 = M2C_FIELD(temp_v0, s32 *, 0xA24);
        temp_a1 = M2C_FIELD(temp_v0, s32 *, 0xA20);
        temp_a0 = M2C_FIELD(temp_v0, s32 *, 0xA28);
        M2C_FIELD(temp_v0, s32 *, 0xA1C) = temp_t0;
        temp_t0 = M2C_FIELD(temp_v0, s32 *, 0x774);
        M2C_FIELD(temp_v0, s32 *, 0xA24) = temp_t0;
        temp_t0 = M2C_FIELD(temp_v0, s32 *, 0x770);
        M2C_FIELD(temp_v0, s32 *, 0xA20) = temp_t0;
        temp_t0 = M2C_FIELD(temp_v0, s32 *, 0x778);
        M2C_FIELD(temp_v0, s32 *, 0x764) = 1;
        M2C_FIELD(temp_v0, s32 *, 0xA14) = 0;
        M2C_FIELD(temp_v0, s32 *, 0x76C) = temp_a3;
        M2C_FIELD(temp_v0, s32 *, 0x774) = temp_a2;
        M2C_FIELD(temp_v0, s32 *, 0x770) = temp_a1;
        M2C_FIELD(temp_v0, s32 *, 0x778) = temp_a0;
        M2C_FIELD(temp_v0, s32 *, 0xA28) = temp_t0;
    }
    temp_s0 = M2C_FIELD(arg0, s32 **, 0x198);
    M2C_FIELD(temp_s0, s32 **, 0xB34) = (void *) (temp_s0 + 0x48);
    M2C_FIELD(temp_s0, s32 *, 0xAEC) = 0x42;
    M2C_FIELD(temp_s0, s32 *, 0xAC0) = 0;
    M2C_FIELD(temp_s0, s32 **, 0xB54) = temp_s0;
    M2C_FIELD(temp_s0, s32 *, 0xAF0) = -0x28E;
    M2C_FIELD(temp_s0, s32 *, 0xAF4) = 0;
    M2C_FIELD(temp_s0, s16 *, 0xB28) = 0;
    M2C_FIELD(temp_s0, s16 *, 0xB2A) = 0;
    M2C_FIELD(temp_s0, s16 *, 0xB2C) = 0;
    M2C_FIELD(temp_s0, s16 *, 0xB58) = 0;
    M2C_FIELD(temp_s0, s16 *, 0xB5A) = 0;
    if (func_80077318((s32) &D_800D47EC, 0x50U) != 0) {
        M2C_FIELD(temp_s0, s32 *, 0xAC0) = 1;
    }
    temp_v1_3 = M2C_FIELD(arg0, s32 **, 0x198);
    M2C_FIELD(temp_v1_3, s32 *, 0) |= 0x4000;
    M2C_FIELD(arg0, s32 **, 0x204) = &func_800652D4;
    M2C_FIELD(arg0, s32 **, 0x208) = &func_800652F4;
    if (!(M2C_FIELD(arg0, u16 *, 0x10E) & 0x80)) {
        D_800CE2E4 = func_80019024(arg0, D_800CE2E4);
    }
    M2C_FIELD(arg0, u16 *, 0x10E) |= 0x80;
    if (D_800CFB90 & 0x10000000) {
        M2C_FIELD(arg0, s32 **, 0x1B8) = (void *) (D_800D47EC - 0x4C3C);
        M2C_FIELD(arg0, s8 *, 0x1C0) = 0;
        M2C_FIELD(arg0, s8 *, 4) = 1;
        M2C_FIELD(arg0, s8 *, 5) = 0;
        temp_v1 = D_800D4B3C;
        M2C_FIELD(arg0, s16 *, 0x162) = 0xC8;
        M2C_FIELD(arg0, u16 *, 0x156) = temp_v1;
    }
    M2C_FIELD(arg0, s16 *, 0x21C) = 0;
    M2C_FIELD(arg0, s16 *, 0x224) = 0;
    M2C_FIELD(arg0, s16 *, 0x220) = 0;
    M2C_FIELD(arg0, s8 *, 0x223) = 0;
    M2C_FIELD(arg0, s8 *, 0x22A) = 0;
    M2C_FIELD(arg0, s8 *, 0x151) = 0;
}
