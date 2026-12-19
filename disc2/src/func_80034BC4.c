/* identical to func_80034BA8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

M2C_UNK func_8002C1A0(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_8002C2B0(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_8008F8D0(s32, void *);                 /* extern */
extern s32 D_800CC1E0;
extern s16 D_800DCC58[];
extern volatile u16 D_800DCC5A;

void func_80034BC4(void *arg0) {
    s16 temp_v0;

    if (D_800DCC58[0] >= 0) {
        temp_v0 = D_800DCC58[0] - 2;
        D_800DCC58[0] = temp_v0;
        D_800DCC5A = (u16) ((s32) (temp_v0 << 0x10) >> 0x12);
        func_8002C1A0(0x200, 0, 6, 1);
        func_8002C2B0(0, 0x400, 0xFFFFFF, 0);
        M2C_FIELD(arg0, s16 *, 8) = (s16) (0x36 - (u16) D_800DCC58[0]);
        M2C_FIELD(arg0, s16 *, 0xA) = (s16) (0x30 - D_800DCC5A);
        M2C_FIELD(arg0, s16 *, 0x10) = (s16) ((u16) D_800DCC58[0] + 0x109);
        M2C_FIELD(arg0, s16 *, 0x12) = (s16) (0x30 - D_800DCC5A);
        M2C_FIELD(arg0, s16 *, 0x18) = (s16) (0x36 - (u16) D_800DCC58[0]);
        M2C_FIELD(arg0, s16 *, 0x1A) = (s16) (D_800DCC5A + 0x57);
        M2C_FIELD(arg0, s16 *, 0x20) = (s16) ((u16) D_800DCC58[0] + 0x109);
        M2C_FIELD(arg0, s16 *, 0x22) = (s16) (D_800DCC5A + 0x57);
    } else {
        func_8002C1A0(0x200, 0, 7, 1);
        func_8002C2B0(0, 0x400, 0xFFFFFF, 0);
        M2C_FIELD(arg0, s32 *, 4) = 0x2C808080;
    }
    func_8008F8D0(D_800CC1E0 + 0x14, arg0);
}
