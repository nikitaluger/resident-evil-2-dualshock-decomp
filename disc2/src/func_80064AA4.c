/* identical to func_80064ACC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

s16 func_800154AC(s32, s32, s32, s32);
M2C_UNK func_80015558(void *, s32, s32, M2C_UNK);
s32 func_80015614(void *, s32, s32, M2C_UNK);
void func_8001569C(u8 *, s16, s16);
s32 func_80015FE8();
M2C_UNK func_8003795C(void *);
extern void *D_800D7600;
extern u16 D_800DFA90;

void func_80064AA4(void *arg0) {
    s32 var_a3;
    s32 temp_s0;
    s32 temp_s0_2;
    s32 var_a1;
    s32 var_a2;
    u32 temp_s3;
    u16 temp_v0;
    u16 temp_v0_2;
    u16 temp_v1;
    void *temp_s2;

    temp_s2 = D_800D7600;
    temp_s3 = D_800DFA90;
    if (M2C_FIELD(arg0, s32 *, 0x110) & 1) {
        if (!(M2C_FIELD(arg0, u16 *, 0x21C) & 0x1000)) {
            temp_v0 = M2C_FIELD(arg0, u16 *, 0x224) + 1;
            M2C_FIELD(arg0, u16 *, 0x224) = temp_v0;
            if ((s16) temp_v0 >= 0x3D) {
                M2C_FIELD(arg0, u16 *, 0x21C) = (u16) (M2C_FIELD(arg0, u16 *, 0x21C) | 0x1000);
                temp_s0 = func_80015FE8();
                temp_s0_2 = (((temp_s0 >> (func_80015FE8() & 3)) & 1) << 8) - 0x880;
                M2C_FIELD(arg0, u16 *, 0x224) = 0xFU;
                M2C_FIELD(arg0, s16 *, 0x220) = (s16) (M2C_FIELD(arg0, u16 *, 0x76) - temp_s0_2);
                if (temp_s2 != NULL) {
                    if (temp_s3 < 0xBB8U) {
                        M2C_FIELD(arg0, s16 *, 0x220) = func_800154AC(M2C_FIELD(arg0, s32 *, 0x38), M2C_FIELD(arg0, s32 *, 0x40), M2C_FIELD(temp_s2, s32 *, 0x38), M2C_FIELD(temp_s2, s32 *, 0x40));
                        M2C_FIELD(arg0, u16 *, 0x224) = 0x1EU;
                    }
                }
                M2C_FIELD(arg0, s32 *, 4) = 0x201;
                return;
            }
        }
        if (!(M2C_FIELD(arg0, s32 *, 0x110) & 1)) {
            goto block_7;
        }
        goto block_9;
    }
block_7:
    if (!(M2C_FIELD(arg0, u16 *, 0x21C) & 0x1000)) {
        M2C_FIELD(arg0, u16 *, 0x224) = 0U;
    }
block_9:
    if (M2C_FIELD(arg0, u16 *, 0x21C) & 0x1000) {
        if (M2C_FIELD(arg0, s16 *, 0x224) != 0) {
            func_8001569C(arg0, M2C_FIELD(arg0, s16 *, 0x220), 0x50);
            temp_v0_2 = M2C_FIELD(arg0, u16 *, 0x224) - 1;
            M2C_FIELD(arg0, u16 *, 0x224) = temp_v0_2;
            if ((temp_v0_2 << 0x10) == 0) {
                M2C_FIELD(arg0, u16 *, 0x21C) = (u16) (M2C_FIELD(arg0, u16 *, 0x21C) & 0xEFFF);
            }
            return;
        }
    }
    if (M2C_FIELD(arg0, u16 *, 0x21C) & 0x2000) {
        if (temp_s2 != NULL) {
            if (temp_s3 >= 0x1B59U) {
                M2C_FIELD(arg0, s32 *, 4) = 1;
                return;
            }
            func_80015558(arg0, M2C_FIELD(temp_s2, s32 *, 0x38), M2C_FIELD(temp_s2, s32 *, 0x40), -0x38);
        }
        if ((u16) M2C_FIELD(arg0, u16 *, 0x21E) < 0xBB8U) {
            M2C_FIELD(arg0, u16 *, 0x21C) = (u16) (M2C_FIELD(arg0, u16 *, 0x21C) & 0xDFFF);
        }
    } else {
        temp_v1 = M2C_FIELD(arg0, u16 *, 0x21E);
        if (temp_v1 >= 0x1F41U) {
            M2C_FIELD(arg0, s32 *, 4) = 1;
            M2C_FIELD(arg0, u16 *, 0x21C) = (u16) (M2C_FIELD(arg0, u16 *, 0x21C) | 0x2000);
            M2C_FIELD(arg0, s16 *, 0x158) = 0;
            M2C_FIELD(arg0, u16 *, 0x21C) = (u16) (M2C_FIELD(arg0, u16 *, 0x21C) & 0xEFFF);
            return;
        }
        if (temp_v1 < 0x3E8U) {
            M2C_FIELD(arg0, s32 *, 4) = 0x101;
            return;
        }
        if (temp_s2 != NULL) {
            if ((temp_s3 < 0x7D0U) && (func_80015614(arg0, M2C_FIELD(temp_s2, s32 *, 0x38), M2C_FIELD(temp_s2, s32 *, 0x40), 0x400) == 0) && (var_a3 = -0x48, ((M2C_FIELD(arg0, s32 *, 0x110) & 1) == 0))) {
                var_a1 = M2C_FIELD(temp_s2, s32 *, 0x38);
                var_a2 = M2C_FIELD(temp_s2, s32 *, 0x40);
            } else {
                goto block_34;
            }
          func_80015558(arg0, var_a1, var_a2, var_a3);
        } else {
block_34:
            var_a1 = (s32) M2C_FIELD(arg0, s16 *, 0x1C4);
            var_a2 = (s32) M2C_FIELD(arg0, s16 *, 0x1C6);
            var_a3 = 0x48;
          func_80015558(arg0, var_a1, var_a2, var_a3);
        }
        func_8003795C(arg0);
    }
}
