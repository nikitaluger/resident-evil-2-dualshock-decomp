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

M2C_UNK func_8009870C(M2C_UNK);                     /* extern */
s32 func_8009872C();                                /* extern */
extern s32 D_800C399C;
extern s32 *D_800C39B8;
extern void *D_800C39BC;
extern u32 D_800CBBE4;
extern u32 D_800E8948;

s8 func_800969DC(void *arg0, u8 arg1) {
    s16 var_s1;
    s8 temp_s2;
    s8 var_v0;
    u32 var_v1;

    var_s1 = 0x88;
    if ((((s32) *M2C_FIELD(arg0, u8 **, 0x3C) >> 4) == 8) && ((u8) M2C_FIELD(arg0, u8 *, 0x44) >= 9U)) {
        var_s1 = 0x22;
    }
    do {

    } while (!(M2C_FIELD(D_800C39BC, u16 *, 4) & 2));
    func_8009870C(0x190);
    temp_s2 = M2C_FIELD(D_800C39BC, u8 *, 0) & 0xFF;
    if ((M2C_FIELD(arg0, u8 *, 0x44) != 0) || ((temp_s2 >> 4) != 8)) {
        M2C_FIELD(D_800C39BC, s16 *, 0xE) = var_s1;
    } else {
        M2C_FIELD(D_800C39BC, s16 *, 0xE) = 0x22;
    }
    if (!(*D_800C39B8 & 0x80)) {
loop_11:
        var_v1 = *(u16 *)0x1F801120 & 0xFFFF;
        if (var_v1 < (u32) D_800CBBE4) {
            if (*(u16 *)0x1F801128 != 0) {
                var_v1 += *(u16 *)0x1F801128;
            } else {
                var_v1 += 0x10000;
            }
        }
        if (!(*(u16 *)0x1F801124 & 0x200) || (var_v0 = -2, (((u32) (var_v1 - D_800CBBE4) < (u32) D_800E8948) != 0))) {
            var_v0 = -2;
            if ((u32) ((u32) (var_v1 - D_800CBBE4) >> 3) < (u32) D_800E8948) {
                if (*D_800C39B8 & 0x80) {
                    goto block_19;
                }
                goto loop_11;
            }
        }
    } else {
block_19:
        if ((M2C_FIELD(arg0, u8 *, 0xE8) != 8) && (D_800C399C == 2)) {
            func_8009870C(0x3C);
            do {

            } while (func_8009872C() == 0);
        }
        M2C_FIELD(D_800C39BC, u8 *, 0) = arg1;
        M2C_FIELD(arg0, u8 *, 0x45) = (u8) (M2C_FIELD(arg0, u8 *, 0x45) + 1);
        if (M2C_FIELD(arg0, u8 *, 0x44) != 0xFF) {
            *(M2C_FIELD(arg0, u8 **, 0x3C) + M2C_FIELD(arg0, u8 *, 0x44)) = temp_s2;
        }
        var_v0 = temp_s2;
        M2C_FIELD(arg0, u8 *, 0x44) = (u8) (M2C_FIELD(arg0, u8 *, 0x44) + 1);
    }
    return var_v0;
}
