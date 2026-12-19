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

s32 func_8008F7E0();
extern u8 D_800AAE5C;
extern u8 D_800AAE5D;
extern char D_800AAE5E[];
extern char D_800AAE5F[];
extern u8 D_800AAE60;
extern s8 D_800AAE61;
extern u8 D_800AAE64;
extern s8 D_800AAE65;
extern char D_800AAE90[];
extern char D_800AAE91[];
extern char D_800AAE92[];
extern char D_800AAE93[];
extern u8 D_800CFBB8;

void func_80073838(void) {
    s16 temp_t0;
    s32 var_a0;
    s32 var_a0_2;
    s32 var_a1;
    s32 var_a1_2;
    s32 var_s0;
    s32 var_s0_2;
    u8 var_v0;
    void *var_v1;
    void *var_v1_2;

    var_s0 = 0x80198700;
    temp_t0 = func_8008F7E0(0, 0x1E4) & 0xFFFF;
    if (D_800CFBB8 == 0xD) {
        D_800AAE5C = 0x2A;
        D_800AAE64 = 0;
        D_800AAE60 = 0;
        D_800AAE65 = 0xB4;
        D_800AAE61 = 0xB4;
        D_800AAE5D = 0xB4;
    } else {
        if ((u8) D_800CFBB8 >= 0xEU) {
            var_v0 = 0x2C;
            goto block_5;
        }
        var_v0 = 0x58;
        if (D_800CFBB8 == 0xC) {
block_5:
            D_800AAE64 = var_v0;
            D_800AAE60 = var_v0;
            D_800AAE5C = var_v0;
        } else {
            D_800AAE64 = 0;
            D_800AAE60 = 0;
            D_800AAE5C = 0;
        }
        D_800AAE5D = 0xC8;
        D_800AAE61 = 0xD6;
        D_800AAE65 = 0xEB;
    }
    var_a0 = (0xD * 4) - 4;
    do {
        var_a1 = 2;
        var_v1 = var_s0 + 0xE;
loop_10:
        M2C_FIELD(var_v1, s8 *, -0xB) = 4;
        M2C_FIELD(var_v1, s8 *, -7) = 0x64;
        M2C_FIELD(var_v1, s8 *, -0xA) = 0x80;
        M2C_FIELD(var_v1, s8 *, -9) = 0x80;
        M2C_FIELD(var_v1, s8 *, -8) = 0x80;
        M2C_FIELD(var_v1, u8 *, -2) = (u8) (&D_800AAE5C)[var_a0];
        M2C_FIELD(var_v1, u8 *, -1) = (u8) (&D_800AAE5D)[var_a0];
        var_s0 += 0x14;
        M2C_FIELD(var_v1, s16 *, 2) = (s16) *(D_800AAE5E + var_a0);
        var_a1 -= 1;
        M2C_FIELD(var_v1, s16 *, 0) = temp_t0;
        M2C_FIELD(var_v1, s16 *, 4) = (s16) *(D_800AAE5F + var_a0);
        var_v1 += 0x14;
        if (var_a1 != 0) {
            goto loop_10;
        }
        var_a0 -= 4;
    } while (var_a0 != 0);
    var_s0_2 = 0x80198A00;
    var_a0_2 = 0x24;
    do {
        var_a1_2 = 2;
        var_v1_2 = var_s0_2 + 0xE;
loop_14:
        M2C_FIELD(var_v1_2, s8 *, -0xB) = 4;
        M2C_FIELD(var_v1_2, s8 *, -7) = 0x64;
        M2C_FIELD(var_v1_2, s8 *, -0xA) = 0x80;
        M2C_FIELD(var_v1_2, s8 *, -9) = 0x80;
        M2C_FIELD(var_v1_2, s8 *, -8) = 0x80;
        M2C_FIELD(var_v1_2, u8 *, -2) = (u8) *(D_800AAE90 + var_a0_2);
        M2C_FIELD(var_v1_2, u8 *, -1) = (u8) *(D_800AAE91 + var_a0_2);
        var_s0_2 += 0x14;
        M2C_FIELD(var_v1_2, s16 *, 2) = (s16) *(D_800AAE92 + var_a0_2);
        var_a1_2 -= 1;
        M2C_FIELD(var_v1_2, s16 *, 0) = temp_t0;
        M2C_FIELD(var_v1_2, s16 *, 4) = (s16) *(D_800AAE93 + var_a0_2);
        var_v1_2 += 0x14;
        if (var_a1_2 != 0) {
            goto loop_14;
        }
        var_a0_2 -= 4;
    } while (var_a0_2 != 0);
}
