/* identical to func_8003A5A4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

void func_800769B8(u8 *, u8 *, s32); /* matched callee */
extern void *D_800EA1F4;

void func_8003A5C0(void) {
    s32 var_s2;
    s32 var_s3;
    s32 var_s4;
    s32 var_s5;
    u32 var_s0;
    void *temp_s1;
    void *var_v0;

    temp_s1 = D_800EA1F4;
    var_s0 = 0;
    var_s5 = 0x18A;
    var_s4 = 0x16C;
    var_s3 = 0x22;
    var_s2 = 4;
    do {
        func_800769B8(temp_s1 + var_s2, temp_s1 + var_s3, 0x1E);
        func_800769B8(temp_s1 + var_s4, temp_s1 + var_s5, 0x1E);
        var_s5 += 0x1E;
        var_s4 += 0x1E;
        var_s3 += 0x1E;
        var_s0 += 1;
        var_s2 += 0x1E;
    } while (var_s0 < 0xBU);
    var_s0 = 0;
    do {
        M2C_FIELD(temp_s1 + var_s0, s8 *, 0x14E) = 0x20;
        M2C_FIELD(temp_s1 + var_s0, s8 *, 0x2B6) = 0;
        var_s0 += 1;
    } while (var_s0 < 0x1EU);
}




