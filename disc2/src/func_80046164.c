/* identical to func_8004618C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

s32 func_800154AC(s32, s32, s32, s32);
s32 func_80046F1C(s32, s16, s16, s32 *);
u32 func_8008D2AC(s32, s32);
extern void *D_800CC1A0[];
extern void *D_800CE2E8;
extern u8 D_800CFBAB;

void *func_80046164(void *arg0, s16 arg1, u32 arg2, s16 arg3) {
    s32 sp10;
    s32 temp_a0;
    s16 temp_a2;
    s32 temp_lo;
    s32 temp_v0;
    u32 temp_s2;
    u32 var_s4;
    void **var_s1;
    void **var_s6;
    void *temp_s0;
    void *var_s5;

    var_s5 = NULL;
    var_s6 = D_800CC1A0;
    if (D_800CFBAB != 0) {
        var_s4 = arg2;
        var_s1 = var_s6 + 0xF0D;
        do {
            temp_s0 = *var_s1;
            if ((M2C_FIELD(temp_s0, s32 *, 0) & 1) && !(M2C_FIELD(temp_s0, u16 *, 0x10E) & 0xE000)) {
                temp_a0 = M2C_FIELD(arg0, s32 *, 0) - M2C_FIELD(temp_s0, s32 *, 0x38);
                temp_lo = temp_a0 * temp_a0;
                temp_v0 = M2C_FIELD(arg0, s32 *, 8) - M2C_FIELD(temp_s0, s32 *, 0x40);
                sp10 = temp_a0;
                temp_s2 = func_8008D2AC(temp_lo + (temp_v0 * temp_v0), temp_lo);
                temp_a2 = func_800154AC(M2C_FIELD(arg0, s32 *, 0), M2C_FIELD(arg0, s32 *, 8), M2C_FIELD(temp_s0, s32 *, 0x38), M2C_FIELD(temp_s0, s32 *, 0x40));
                if ((M2C_FIELD(temp_s0, s16 *, 0x156) >= 0) && (func_80046F1C(temp_a2, arg1, arg3, &sp10) == 0) && (temp_s2 < var_s4)) {
                    var_s4 = temp_s2;
                    var_s5 = temp_s0;
                }
              var_s1 += 1;
            }
            else
            {
              var_s1 += 1;
            }
        } while (var_s1 != M2C_FIELD(var_s6, void **, 0x214C));
        if (var_s5 != NULL) {
            return var_s5;
        }
    }
    return D_800CE2E8;
}
