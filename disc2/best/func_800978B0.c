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

s32 func_80096804(void *, s32);                     /* extern */
s32 func_800969DC(void *, s32);                     /* extern */
s32 func_80096C10();                                /* extern */
M2C_UNK func_80096CA0();                            /* extern */
M2C_UNK func_8009870C(M2C_UNK);                     /* extern */
extern M2C_UNK (*D_800C3958)(M2C_UNK);
extern s32 (*D_800C3960)(void *, s32);
extern M2C_UNK (*D_800C3964)();
extern M2C_UNK (*D_800C3978)(s32);
extern M2C_UNK (*D_800C397C)(s32);
extern s32 D_800C398C;
extern s32 D_800C3998;
extern s32 D_800C39A4;
extern M2C_UNK D_800C39B0;
extern s32 D_800C39D0;
extern u8 *D_800C39D4;

s32 func_800978B0(void *arg0) {
    s32 *temp_s0;
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_s2;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v1;
    s32 var_s0;
    s32 var_s2;
    s32 var_s3;
    s32 var_s4;
    s32 var_v0;
    s32 var_v0_2;
    u8 temp_v1_2;

    D_800C3964();
    var_s4 = 0;
    if ((D_800C39A4 != 0) && (((s32) *M2C_FIELD(arg0, u8 **, 0x3C) >> 4) == 8)) {
        var_s4 = M2C_FIELD(arg0, u8 *, 0x36) == 0;
    }
    if (var_s4 != 0) {
        var_s0 = -1;
        var_s2 = -0xF0;
loop_5:
        temp_v0 = D_800C39D0 - 1;
        D_800C39D0 = temp_v0;
        if (temp_v0 > 0) {
            if (var_s0 >= 0) {
                D_800C3964(M2C_FIELD(arg0, s32 *, 0xC) + var_s2);
            }
            var_v0 = func_800969DC(arg0, D_800C3960(arg0, 1) & 0xFF);
            if (var_v0 >= 0) {
                func_8009870C(0x3C);
                var_s0 += 1;
                if (func_80096C10() != 0) {
                    var_s2 += 0xF0;
                    if (var_s0 >= 4) {
                        goto block_11;
                    }
                    goto loop_5;
                }
                goto block_28;
            }
            /* Duplicate return node #35. Try simplifying control flow for better match */
            return var_v0;
        }
        goto block_11;
    }
block_11:
    temp_a0 = D_800C3998 == 0;
    if (D_800C39D0 >= 2) {
        temp_s0 = (temp_a0 * 4) + &D_800C39B0;
        temp_s2 = temp_a0 * 0xF0;
loop_13:
        temp_a0_2 = *temp_s0;
        if (temp_a0_2 >= 0) {
            if (temp_a0_2 > 0) {
                var_s3 = (M2C_FIELD((temp_s2 + D_800C398C), s32 *, 0xC) + (temp_a0_2 * 0xF0)) - 0xF0;
                D_800C3978(var_s3);
            }
            temp_v1 = *temp_s0;
            if (temp_v1 != 3) {
                if (temp_v1 < 4) {
                    if ((temp_v1 < 2) && (temp_v1 >= 0)) {
                        var_s3 = D_800C398C + temp_s2;
                        D_800C3978(var_s3);
                        D_800C397C(var_s3);
                        var_v0_2 = -1;
                        goto block_25;
                    }
                } else if (temp_v1 == 4) {
                    *temp_s0 = 3;
                }
            } else {
                D_800C3978(var_s3 - 0xF0);
                var_v0_2 = 1;
block_25:
                *temp_s0 = var_v0_2;
            }
            var_v0 = func_80096804(arg0, D_800C3960(arg0, var_s4) & 0xFF);
            if (var_v0 >= 0) {
                func_8009870C(0x3C);
                if (func_80096C10() == 0) {
block_28:
                    return -3;
                }
                temp_v0_2 = D_800C39D0 - 1;
                D_800C39D0 = temp_v0_2;
                if (temp_v0_2 < 2) {
                    goto loop_33;
                }
                goto loop_13;
            }
            /* Duplicate return node #35. Try simplifying control flow for better match */
            return var_v0;
        }
        goto loop_33;
    }
loop_33:
    temp_v0_3 = D_800C39D0 - 1;
    D_800C39D0 = temp_v0_3;
    if (temp_v0_3 <= 0) {
        func_80096CA0();
        temp_v1_2 = M2C_FIELD(arg0, u8 *, 0x44);
        M2C_FIELD(arg0, u8 *, 0x44) = (u8) (temp_v1_2 + 1);
        *(s32 *)(temp_v1_2 + M2C_FIELD(arg0, u8 **, 0x3C)) = *D_800C39D4;
        D_800C3958(0);
        var_v0 = 0;
    } else {
        var_v0 = func_80096804(arg0, D_800C3960(arg0, var_s4) & 0xFF);
        if (var_v0 >= 0) {
            func_8009870C(0x3C);
            var_v0 = -3;
            if (func_80096C10() != 0) {
                goto loop_33;
            }
        }
    }
    return var_v0;
}
