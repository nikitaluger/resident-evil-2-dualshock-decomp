/* identical to func_800784C4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

M2C_UNK func_80078BE4();     /* extern */
s32 func_800793C4(s32);                             /* extern */
M2C_UNK func_800956BC(s32);                         /* extern */
extern s32 D_800AB1F4;
extern s32 D_800AB200;
extern volatile s32 D_800AB210;
extern s32 D_800AB23C;
extern M2C_UNK D_800AB2A0;
extern M2C_UNK D_800AB6B4;

s32 func_8007847C(u32 arg0) {
    volatile s32 sp10;
    s32 temp_s4;
    s32 var_s2;
    s32 var_s3;
    s32 var_s5;
    s32 var_v0;
    u32 var_s0;
    u32 var_s1;

    sp10 = 0;
    var_s5 = 0;
    if ((arg0 >= 0xAU) || ((func_800793C4(*(s32 *)((s8 *)&D_800AB6B4 + (arg0 * 4))) != 0))) {
        return -1;
    }
    if (arg0 == 0) {
        var_s1 = 0x10 << D_800AB200;
        var_s2 = 0xFFF0 << D_800AB200;
    } else {
        var_s1 = (0x10000 - *(s32 *)((s8 *)&D_800AB6B4 + (arg0 * 4))) << D_800AB200;
        var_s2 = *(s32 *)((s8 *)&D_800AB6B4 + (arg0 * 4)) << D_800AB200;
    }
    temp_s4 = D_800AB1F4;
    if (temp_s4 == 1) {
        D_800AB1F4 = 0;
        var_s5 = 1;
    }
    var_s3 = 1;
    if (D_800AB210 != 0) {
        sp10 = D_800AB210;
        D_800AB210 = 0;
    }
    var_v0 = var_s1 < 0x401U;
    do {
        var_s0 = var_s1;
        if (var_v0 == 0) {
            var_s0 = 0x400;
        } else {
            var_s3 = 0;
        }
        func_80078BE4(2, (M2C_UNK *) var_s2);
        func_80078BE4(1);
        func_80078BE4(3, &D_800AB2A0, var_s0);
        func_800956BC(D_800AB23C);
        var_s1 -= 0x400;
        var_s2 += 0x400;
        var_v0 = var_s1 < 0x401U;
    } while (var_s3 != 0);
    if (var_s5 != 0) {
        D_800AB1F4 = temp_s4;
    }
    if (sp10 != 0) {
        D_800AB210 = sp10;
    }
    return 0;
}
