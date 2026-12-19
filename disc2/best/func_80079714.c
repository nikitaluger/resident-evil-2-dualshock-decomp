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

s16 func_80079CC4();
extern s32 D_800AB1D8;
extern s32 D_800AB200;
extern char D_800AB270[];

void func_80079714(void *arg0) {
    s16 temp_v0_2;
    s16 var_a0;
    s16 var_a2;
    s32 temp_s2;
    s32 temp_v1_2;
    s32 temp_v1_3;
    s32 temp_v1_7;
    s32 var_s1;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v0_3;
    s32 var_v0_4;
    s32 var_v1;
    u16 temp_a0;
    u16 temp_a1;
    u16 temp_a1_2;
    u16 temp_a2;
    u16 var_a1;
    u16 var_a3;
    u32 temp_v1_4;
    u32 temp_v1_5;
    void *temp_v0;
    void *temp_v1;
    void *temp_v1_6;

    var_s1 = -1;
    var_v1 = 0;
    var_v0 = 1 << 0;
loop_1:
    if (!(M2C_FIELD(arg0, s32 *, 0) & var_v0)) {
        var_v1 += 1;
        var_v0 = 1 << var_v1;
        if (var_v1 < 0x18) {
            goto loop_1;
        }
    } else {
        var_s1 = var_v1;
    }
    var_a2 = 0;
    if (var_s1 != -1) {
        temp_v1 = (var_s1 * 0x10) + D_800AB1D8;
        var_a1 = M2C_FIELD(temp_v1, u16 *, 0);
        var_a3 = M2C_FIELD(temp_v1, u16 *, 2);
        temp_s2 = var_s1 * 8;
        if (var_a1 & 0x8000) {
            temp_v1_2 = var_a1 & 0xF000;
            if (temp_v1_2 != 0xB000) {
                if (temp_v1_2 <= 0xB000) {
                    if (temp_v1_2 != 0x9000) {
                        if (temp_v1_2 <= 0x9000) {
                            if (temp_v1_2 != 0x8000) {
                                var_a1 &= 0xFFF;
                            } else {
                                var_a2 = 1;
                                goto block_28;
                            }
                        } else if (temp_v1_2 != 0xA000) {
                            var_a1 &= 0xFFF;
                        } else {
                            var_a2 = 3;
                            goto block_28;
                        }
                    } else {
                        var_a2 = 2;
                        goto block_28;
                    }
                } else if (temp_v1_2 != 0xD000) {
                    if (temp_v1_2 <= 0xD000) {
                        if (temp_v1_2 != 0xC000) {
                            var_a1 &= 0xFFF;
                        } else {
                            var_a2 = 5;
                            goto block_28;
                        }
                    } else if ((temp_v1_2 != 0xE000) && (temp_v1_2 != 0xF000)) {
                        var_a1 &= 0xFFF;
                    } else {
                        var_a2 = 7;
                        goto block_28;
                    }
                } else {
                    var_a2 = 6;
                    goto block_28;
                }
            } else {
                var_a2 = 4;
block_28:
                var_a1 &= 0xFFF;
            }
        }
        var_a0 = 0;
        if (var_a3 & 0x8000) {
            temp_v1_3 = var_a3 & 0xF000;
            if (temp_v1_3 != 0xB000) {
                if (temp_v1_3 <= 0xB000) {
                    if (temp_v1_3 != 0x9000) {
                        if (temp_v1_3 <= 0x9000) {
                            if (temp_v1_3 != 0x8000) {
                                var_a3 &= 0xFFF;
                            } else {
                                var_a0 = 1;
                                goto block_52;
                            }
                        } else if (temp_v1_3 != 0xA000) {
                            var_a3 &= 0xFFF;
                        } else {
                            var_a0 = 3;
                            goto block_52;
                        }
                    } else {
                        var_a0 = 2;
                        goto block_52;
                    }
                } else if (temp_v1_3 != 0xD000) {
                    if (temp_v1_3 <= 0xD000) {
                        if (temp_v1_3 != 0xC000) {
                            var_a3 &= 0xFFF;
                        } else {
                            var_a0 = 5;
                            goto block_52;
                        }
                    } else if ((temp_v1_3 != 0xE000) && (temp_v1_3 != 0xF000)) {
                        var_a3 &= 0xFFF;
                    } else {
                        var_a0 = 7;
                        goto block_52;
                    }
                } else {
                    var_a0 = 6;
                    goto block_52;
                }
            } else {
                var_a0 = 4;
block_52:
                var_a3 &= 0xFFF;
            }
        }
        temp_v1_4 = var_a1 & 0xFFFF;
        if (temp_v1_4 >= 0x4000U) {
            M2C_FIELD(arg0, u16 *, 8) = (u16) (temp_v1_4 - 0x8000);
        } else {
            M2C_FIELD(arg0, u16 *, 8) = var_a1;
        }
        temp_v1_5 = var_a3 & 0xFFFF;
        if (temp_v1_5 >= 0x4000U) {
            M2C_FIELD(arg0, u16 *, 0xA) = (u16) (temp_v1_5 - 0x8000);
        } else {
            M2C_FIELD(arg0, u16 *, 0xA) = var_a3;
        }
        M2C_FIELD(arg0, s16 *, 0xE) = var_a0;
        M2C_FIELD(arg0, s16 *, 0xC) = var_a2;
        temp_v0 = (var_s1 * 2 * 2) + D_800AB1D8;
        M2C_FIELD(arg0, u16 *, 0x10) = (u16) M2C_FIELD(temp_v0, u16 *, 0x200);
        M2C_FIELD(arg0, u16 *, 0x12) = (u16) M2C_FIELD(temp_v0, u16 *, 0x202);
        temp_a2 = M2C_FIELD(((temp_s2 * 2) + D_800AB1D8), u16 *, 4);
        M2C_FIELD(arg0, u16 *, 0x14) = temp_a2;
        temp_a1 = *(D_800AB270 + (var_s1 * 2));
        temp_v0_2 = func_80079CC4(temp_a1 >> 8, temp_a1 & 0xFF, temp_a2, var_a3);
        if (temp_v0_2 >= 0) {
            M2C_FIELD(arg0, s16 *, 0x16) = temp_v0_2;
        } else {
            M2C_FIELD(arg0, s16 *, 0x16) = 0;
        }
        M2C_FIELD(arg0, u16 *, 0x18) = (u16) *(D_800AB270 + (var_s1 * 2));
        temp_v1_6 = (temp_s2 * 2) + D_800AB1D8;
        M2C_FIELD(arg0, u16 *, 0x1A) = (u16) M2C_FIELD(temp_v1_6, u16 *, 0xC);
        M2C_FIELD(arg0, s32 *, 0x1C) = (s32) (M2C_FIELD(temp_v1_6, u16 *, 6) << D_800AB200);
        M2C_FIELD(arg0, s32 *, 0x20) = (s32) (M2C_FIELD(temp_v1_6, u16 *, 0xE) << D_800AB200);
        temp_a1_2 = M2C_FIELD(temp_v1_6, u16 *, 8);
        temp_a0 = M2C_FIELD(temp_v1_6, u16 *, 0xA);
        var_v0_2 = 5;
        if (!(temp_a1_2 & 0x8000)) {
            var_v0_2 = 1;
        }
        M2C_FIELD(arg0, s32 *, 0x24) = var_v0_2;
        temp_v1_7 = temp_a0 & 0xE000;
        if (temp_v1_7 == 0xC000) {
            var_v0_3 = 7;
        } else if (temp_v1_7 == 0x8000) {
            var_v0_3 = 5;
        } else {
            var_v0_3 = 1;
            if (temp_v1_7 == 0x4000) {
                var_v0_3 = 3;
            }
        }
        M2C_FIELD(arg0, s32 *, 0x28) = var_v0_3;
        var_v0_4 = 7;
        if (!(temp_a0 & 0x20)) {
            var_v0_4 = 3;
        }
        M2C_FIELD(arg0, s32 *, 0x2C) = var_v0_4;
        M2C_FIELD(arg0, s16 *, 0x30) = (s16) ((temp_a1_2 >> 8) & 0x3F);
        M2C_FIELD(arg0, s16 *, 0x32) = (s16) ((u32) (temp_a1_2 & 0xF0) >> 4);
        M2C_FIELD(arg0, s16 *, 0x34) = (s16) ((temp_a0 >> 6) & 0x7F);
        M2C_FIELD(arg0, s16 *, 0x36) = (s16) (temp_a0 & 0x1F);
        M2C_FIELD(arg0, s16 *, 0x38) = (s16) (temp_a1_2 & 0xF);
        M2C_FIELD(arg0, u16 *, 0x3A) = temp_a1_2;
        M2C_FIELD(arg0, u16 *, 0x3C) = temp_a0;
    }
}
