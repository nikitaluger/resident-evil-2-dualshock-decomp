/* identical to Pl_neck in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

s32 func_80015614(void *, s32, s32, s16);           /* extern */
s32 func_80050830(s32, s32, M2C_UNK, M2C_UNK);      /* extern */
extern u8 D_800A3FC0;
extern s32 D_800CE2EC;
extern s32 D_800CFB90;
extern u8 D_800CFBAB;
extern void *D_800CFDD0;

void func_8003DB54(void *arg0, u32 arg1, s16 arg2) {
    u32 temp_s1;
    u32 var_s4;
    u32 var_s5;
    u8 temp_v1;
    void **var_s2;
    void *temp_s0;
    void *var_s6;
    void *var_s7;

    var_s7 = NULL;
    var_s5 = 0x7FFFFFFF;
    var_s6 = NULL;
    if (!(M2C_FIELD(arg0, u8 *, 0x1C0) & 1) && (temp_v1 = D_800A3FC0, D_800A3FC0 = temp_v1 + 0xFF, (temp_v1 == 0))) {
        D_800A3FC0 = 0x2D;
        var_s4 = arg1;
        if ((D_800CFBAB != 0) || (D_800CFB90 & 0x10000000)) {
            var_s2 = &D_800CFDD0;
            do {
                temp_s0 = *var_s2;
                if ((M2C_FIELD(temp_s0, s32 *, 0) & 1) && !(M2C_FIELD(temp_s0, u16 *, 0x10E) & 0xC000)) {
                    temp_s1 = M2C_FIELD(temp_s0, u32 *, 0x1F0);
                    if ((func_80050830(M2C_FIELD(arg0, s32 *, 0x198) + (M2C_FIELD(arg0, u8 *, 0x1C1) * 0xAC) + 0x5C, M2C_FIELD(temp_s0, s32 *, 0x198) + (M2C_FIELD(temp_s0, u8 *, 0x1C1) * 0xAC) + 0x5C, 0x2080, 1) == 0) && (func_80015614(arg0, M2C_FIELD(temp_s0, s32 *, 0x38), M2C_FIELD(temp_s0, s32 *, 0x40), arg2) == 0)) {
                        if (!(M2C_FIELD(temp_s0, u16 *, 0x10E) & 0x2000)) {
                            if (temp_s1 < var_s4) {
                                var_s4 = temp_s1;
                                var_s7 = temp_s0;
                            }
                        } else if (temp_s1 < var_s5) {
                            var_s5 = temp_s1;
                            var_s6 = temp_s0;
                        }
                    }
                }
                { void **old, **sum; s32 add; do { do { do { do { old = var_s2; } while (0); } while (0); } while (0); } while (0);add = 1;sum = old + add;do { do { var_s2 = sum; } while (0); } while (0); }
            } while (var_s2 != D_800CE2EC);
            if (var_s7 != NULL) {
                M2C_FIELD(arg0, M2C_UNK **, 0x1B8) = var_s7;
                return;
            }
            if (var_s6 != NULL) {
                M2C_FIELD(arg0, M2C_UNK **, 0x1B8) = var_s6;
                return;
            }
            goto block_19;
        }
block_19:
        M2C_FIELD(arg0, M2C_UNK **, 0x1B8) = arg0;
    }
}
