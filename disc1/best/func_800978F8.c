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

s32 func_8009684C(void *, s32);                     /* extern */
s32 func_80096A24(void *, s32);                     /* extern */
s32 func_80096C58();                                /* extern */
M2C_UNK func_80096CE8();                            /* extern */
M2C_UNK func_80098754(M2C_UNK);                     /* extern */
extern M2C_UNK (*D_800C399C)(M2C_UNK);
extern s32 (*D_800C39A4)(void *, s32);
extern s32 (*D_800C39A8)(s32);
extern M2C_UNK (*D_800C39BC)(s32);
extern M2C_UNK (*D_800C39C0)(s32);
extern s32 D_800C39D0;
extern s32 D_800C39DC;
extern s32 D_800C39E8;
extern M2C_UNK D_800C39F4;
extern s32 D_800C3A14;
extern u8 *D_800C3A18;

s32 func_800978F8(void *arg0) {
    s32 *temp_s0;
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_s2;
    s32 temp_v0_2;
    s32 temp_v0;
    s32 temp_v0_3;
    s32 temp_v1;
    s32 var_s0;
    s32 var_s2;
    s32 var_s3;
    s32 var_s4;
    s32 var_v0;
    s32 var_v0_2;
    s32 const3;
    u8 temp_v1_2;

    D_800C39A8((s32)arg0);
    var_s4 = 0;
    if (D_800C39E8 != 0) {
        s32 mode;
        mode = *M2C_FIELD(arg0, u8 **, 0x3C);
        if ((mode >> 4) == 8) {
            var_s4 = M2C_FIELD(arg0, u8 *, 0x36) == 0;
        }
    }
    if (var_s4 != 0) {
        var_s0 = -1;
        var_s2 = -0xF0;
loop_5:
        temp_v0 = D_800C3A14 - 1;
        D_800C3A14 = temp_v0;
        if (temp_v0 > 0) {
            s32 var_v0_a1;
            if (var_s0 >= 0) {
                D_800C39A8(M2C_FIELD(arg0, s32 *, 0xC) + var_s2);
            }
            var_v0_a1 = func_80096A24(arg0, D_800C39A4(arg0, 1) & 0xFF);
            if (var_v0_a1 >= 0) {
                func_80098754(0x3C);
                if (func_80096C58() != 0) {
                    var_s0 += 1;
                    var_s2 += 0xF0;
                    if (var_s0 >= 4) {
                        goto block_11;
                    }
                    goto loop_5;
                }
                goto block_28;
            }
            return var_v0_a1;
        }
        goto block_11;
    }
block_11:
    temp_a0 = D_800C39DC == 0;
    if (D_800C3A14 >= 2) {
        temp_s0 = (temp_a0 * 4) + &D_800C39F4;
        temp_s2 = temp_a0 * 0xF0;
        const3 = 3;
loop_13:
        temp_a0_2 = *temp_s0;
        if (temp_a0_2 >= 0) {
            if (temp_a0_2 > 0) {
                var_s3 = (M2C_FIELD((temp_s2 + D_800C39D0), s32 *, 0xC) + (temp_a0_2 * 0xF0)) - 0xF0;
                D_800C39BC(var_s3);
            }
            temp_v1 = *temp_s0;
            if (temp_v1 != const3) {
                if (!(temp_v1 < 4)) {
if (temp_v1 == 4) {
                    *temp_s0 = const3;
                }
} else {
                    if (temp_v1 < 2) {
                        if (temp_v1 >= 0) {
                            D_800C39BC(var_s3);
                            var_s3 = D_800C39D0 + temp_s2;
                            D_800C39C0(var_s3);
                            goto block_25_tail;
                        }
                    }
                }
            } else {
                D_800C39BC(var_s3 - 0xF0);
                var_v0_2 = 1;
goto block_25;
block_25_tail:
                            var_v0_2 = -1;
block_25:
                *temp_s0 = var_v0_2;
            }
            temp_v0 = func_8009684C(arg0, D_800C39A4(arg0, var_s4) & 0xFF);
            if (temp_v0 >= 0) {
                func_80098754(0x3C);
                if (func_80096C58() == 0) {
block_28:
                    return -3;
                }
                temp_v0_2 = D_800C3A14 - 1;
                D_800C3A14 = temp_v0_2;
                if (temp_v0_2 < 2) {
                    goto loop_33;
                }
                goto loop_13;
            }
            return temp_v0;
        }
        goto loop_33;
    }
loop_33:
    temp_v0_3 = D_800C3A14 - 1;
    D_800C3A14 = temp_v0_3;
    if (temp_v0_3 > 0) {
        var_v0 = func_8009684C(arg0, D_800C39A4(arg0, var_s4) & 0xFF);
        if (var_v0 >= 0) {
            func_80098754(0x3C);
            if (func_80096C58() != 0) {
                goto loop_33;
            }
            var_v0 = -3;
        }
    } else {
        func_80096CE8();
        temp_v1_2 = M2C_FIELD(arg0, u8 *, 0x44);
        M2C_FIELD(arg0, u8 *, 0x44) = (u8) (temp_v1_2 + 1);
        *(s8 *)(temp_v1_2 + M2C_FIELD(arg0, u8 **, 0x3C)) = *D_800C3A18;
        var_v0 = 0;
        D_800C399C(0);
    }
    return var_v0;
}
