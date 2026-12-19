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

s32 func_8008D2AC();
extern u8 func_801938A4;
extern s32 D_800CE2EC;
extern s32 D_800CFB2C;
extern s32 D_800CFBB0;
extern s32 D_800CFBE8;
extern s32 D_800CFBF0;
extern s32 *D_800CFD64;
extern void *D_800CFDD0;

void func_80190AA4(void) {
    s32 *temp_v1_3;
    s32 *temp_v1_4;
    char *var_s1;
    s32 temp_lo;
    s32 temp_s0;
    s32 temp_s0_2;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v0_4;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 var_v0;

    var_s1 = D_800CFB2C + 0x2A4;
    if (D_800CFB2C & 4) {
        if (D_800CE2EC != var_s1) {
            do {
                temp_s0 = *(s32 *)var_s1;
                temp_v1 = *(s32 *)temp_s0;
                if (temp_v1 & 1) {
                    *(s32 *)temp_s0 = (s32) (temp_v1 | 0x80000);
                }
                var_s1 += 4;
            } while (var_s1 != *(&D_800CFB2C - 0x1840));
        }
        D_800CFBB0 |= 0x80000;
        return;
    }
    if (D_800CE2EC != var_s1) {
        do {
            temp_s0_2 = *(s32 *)var_s1;
            temp_v1_2 = M2C_FIELD(temp_s0_2, s32 *, 0);
            if (temp_v1_2 & 1) {
                var_v0 = temp_v1_2 | 0x80000;
                if (!(M2C_FIELD(temp_s0_2, u16 *, 0x10E) & 0xC400)) {
                    if (!(func_801938A4 & 1)) {
                        temp_v0 = D_800CFBE8 - M2C_FIELD(temp_s0_2, s32 *, 0x38);
                        temp_v0_2 = D_800CFBF0 - M2C_FIELD(temp_s0_2, s32 *, 0x40);
                        if (func_8008D2AC((temp_v0 * temp_v0) + (temp_v0_2 * temp_v0_2)) >= 0x1C21) {
                            if (M2C_FIELD(temp_s0_2, u8 *, 8) != 0x29) {
                                var_v0 = M2C_FIELD(temp_s0_2, s32 *, 0) | 0x80000;
                                goto block_19;
                            }
                        } else {
                            goto block_18;
                        }
                    } else {
                        temp_v0_3 = M2C_FIELD(D_800CFDD0, s32 *, 0x38) - M2C_FIELD(temp_s0_2, s32 *, 0x38);
                        temp_lo = temp_v0_3 * temp_v0_3;
                        temp_v0_4 = M2C_FIELD(D_800CFDD0, s32 *, 0x40) - M2C_FIELD(temp_s0_2, s32 *, 0x40);
                        if (func_8008D2AC(temp_lo + (temp_v0_4 * temp_v0_4), temp_lo) >= 0x1C21) {
                            if (M2C_FIELD(temp_s0_2, u8 *, 8) != 0x29) {
                                var_v0 = M2C_FIELD(temp_s0_2, s32 *, 0) | 0x80000;
                                goto block_19;
                            }
                        } else {
block_18:
                            var_v0 = M2C_FIELD(temp_s0_2, s32 *, 0) | 8;
                            goto block_19;
                        }
                    }
                } else {
block_19:
                    M2C_FIELD(temp_s0_2, s32 *, 0) = var_v0;
                }
            }
            var_s1 += 4;
        } while (var_s1 != D_800CE2EC);
    }
    if (!(func_801938A4 & 1)) {
        *D_800CFD64 &= 0xFFF7FFFF;
        *D_800CFD64 |= 8;
        return;
    }
    temp_v1_3 = M2C_FIELD(D_800CFDD0, s32 **, 0x1B4);
    *temp_v1_3 &= 0xFFF7FFFF;
    temp_v1_4 = M2C_FIELD(D_800CFDD0, s32 **, 0x1B4);
    *temp_v1_4 |= 8;
    D_800CFBB0 |= 0x80000;
    M2C_FIELD(D_800CFDD0, s32 *, 0) &= 0xFFF7FFFF;
}
