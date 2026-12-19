/* identical to func_8004522C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

M2C_UNK func_8001BF10(M2C_UNK, s16, s32, s16 *);    /* extern */
M2C_UNK func_8001C224(M2C_UNK, M2C_UNK, s32, s16 *, s16 *); /* extern */

void func_80045204(void *arg0) {
    s16 sp18[3];
    s16 sp20[3];
    s32 temp_s0;

    if (M2C_FIELD(arg0, u8 *, 0x14D) == 2) {
        temp_s0 = M2C_FIELD(arg0, s32 *, 0x198) + 0x7AC;
        sp18[0] = 0x82;
        sp18[1] = 0x2DA;
        sp18[2] = 0;
        func_8001BF10(0x01001000, 0, temp_s0, sp18);
        sp18[1] = 0x118;
        func_8001BF10(0x01041000, 0, temp_s0, sp18);
        func_8001BF10(0x01061000, (s16) (M2C_FIELD(arg0, u16 *, 0x76) + 0x800), temp_s0, sp18);
        func_8001BF10(0x030A0C00, 0, temp_s0, sp18);
        sp18[1] = 0x33E;
        func_8001BF10(0x030C1000, 0, temp_s0, sp18);
        sp18[1] = 0x38E;
        sp20[2] = 0x400;
        sp20[0] = 0;
        sp20[1] = 0;
        func_8001C224(0x01073000, 0, temp_s0, sp18, sp20);
    }
}


