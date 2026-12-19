/* identical to func_80045090 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* identical to func_80044F44 (matched), with its names changed by decompdecomp */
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

void func_80042878(void *); /* matched callee */
M2C_UNK func_8001BF10(M2C_UNK, s16, s32, s16 *);    /* extern */
M2C_UNK func_80039498(M2C_UNK, M2C_UNK);            /* extern */
M2C_UNK func_80039530(M2C_UNK, M2C_UNK, M2C_UNK);   /* extern */
M2C_UNK func_8005BA00(s32, void *);                 /* extern */
s32 func_80069F54(s32);                             /* extern */

void func_80044F1C(void *arg0) {
    s16 sp10[3];
    s32 temp_s0;
    s32 temp_v1;
    s32 var_a0;

    if (M2C_FIELD(arg0, u8 *, 0x14D) == 1) {
        temp_s0 = M2C_FIELD(arg0, s32 *, 0x198) + 0x7AC;
        sp10[0] = 0x78;
        sp10[1] = 0x4B0;
        sp10[2] = 0;
        func_8001BF10(0x01002000, 0, temp_s0, sp10);
        func_8001BF10(0x020C1000, M2C_FIELD(arg0, s16 *, 0x76), temp_s0, sp10);
        func_8001BF10(0x03081200, 0, temp_s0, sp10);
    }
    if ((M2C_FIELD(arg0, u8 *, 0x14D) == 8) && (func_80069F54(M2C_FIELD(arg0, u16 *, 0x10E) & 0xFFF) == 0)) {
        M2C_FIELD(arg0, s16 *, 6) = 1;
        M2C_FIELD(arg0, s32 *, 0x144) = 0;
        M2C_FIELD(arg0, s16 *, 0x148) = 0;
    }
    var_a0 = 0xA;
    if (M2C_FIELD(arg0, u8 *, 0x14C) == 0xC) {
        var_a0 = 9;
    }
    if (M2C_FIELD(arg0, u8 *, 0x14D) == var_a0) {
        func_80042878(arg0);
        func_80039498(3, 0);
        func_80039530(5, 0x96, 0x11);
    }
    temp_v1 = *M2C_FIELD(arg0, s32 **, 0x178);
    if (temp_v1 & 0x100000) {
        func_8005BA00((temp_v1 & 0xF0000) | 0x01000001, arg0 + 0x38);
    }
}


