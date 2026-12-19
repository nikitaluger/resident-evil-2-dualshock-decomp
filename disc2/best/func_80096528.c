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

M2C_UNK func_80096CA0();                            /* extern */
M2C_UNK func_8009870C(M2C_UNK);                     /* extern */
extern M2C_UNK (*D_800C3978)(void *, s32 *);
extern M2C_UNK (*D_800C397C)(void *);
extern s32 D_800C3998;
extern M2C_UNK D_800C39B0;
extern s32 *D_800C39B8;
extern void *D_800C39BC;

s32 func_80096528(void *arg0) {
    M2C_UNK var_a0;
    s32 *temp_a1;
    s32 *temp_v1;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 var_v0;
    u16 var_v1;

    M2C_FIELD(D_800C39BC, u16 *, 0xA) = 0x40U;
    M2C_FIELD(D_800C39BC, u16 *, 0xA) = 0U;
    M2C_FIELD(D_800C39BC, s16 *, 8) = 0xD;
    M2C_FIELD(D_800C39BC, s16 *, 0xE) = 0x88;
    var_a0 = 0x91;
    if (M2C_FIELD(arg0, u8 *, 0xE8) == 8) {
        var_a0 = 0x50;
    }
    func_8009870C(var_a0);
    var_v1 = 0x1003;
    if (D_800C3998 != 0) {
        var_v1 = 0x3003;
    }
    M2C_FIELD(D_800C39BC, u16 *, 0xA) = var_v1;
    temp_v0 = *(&D_800C39B0 + (D_800C3998 * 4));
    if (temp_v0 >= 0) {
        if (temp_v0 > 0) {
            do {
                temp_v1 = (D_800C3998 * 4) + &D_800C39B0;
                temp_v0_2 = *temp_v1 - 1;
                *temp_v1 = temp_v0_2;
                ((s32 (*)())D_800C3978)(M2C_FIELD(arg0, s32 *, 0xC) + (temp_v0_2 * 0xF0));
            } while (*(s32 *)((D_800C3998 * 4) + &D_800C39B0) > 0);
        }
        temp_a1 = (D_800C3998 * 4) + &D_800C39B0;
        if (*temp_a1 == 0) {
            *temp_a1 = -1;
            D_800C3978(arg0, temp_a1);
            D_800C397C(arg0);
        }
    }
    if (M2C_FIELD(D_800C39BC, u16 *, 4) & 0x200) {
        M2C_FIELD(D_800C39BC, u16 *, 0xA) = (u16) (M2C_FIELD(D_800C39BC, u16 *, 0xA) | 0x10);
        if (M2C_FIELD(D_800C39BC, u16 *, 4) & 0x200) {
            M2C_FIELD(D_800C39BC, u8 *, 0) = 1U;
            func_80096CA0();
            return 0;
        }
        *D_800C39B8 = -0x81;
        goto block_14;
    }
block_14:
    if ((M2C_FIELD(arg0, u8 *, 0x50) == 0) || (var_v0 = 0, (M2C_FIELD(arg0, u8 *, 0x36) == 0))) {
        var_v0 = 1;
        *M2C_FIELD(arg0, s8 **, 0x3C) = 0;
    }
    return var_v0;
}
