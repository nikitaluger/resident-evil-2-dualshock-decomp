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

void func_80053098(void); /* matched callee */
extern M2C_UNK D_800CC1A0;
extern s32 D_800CFB90;
extern s32 D_800CFBB0;
extern u16 D_800CFCBE;
extern s32 D_800CFDD4;
extern s32 D_800D5B08;
extern s8 D_800D74EA;
extern s8 D_800D74EB;
extern M2C_UNK D_800D7820;
extern s32 D_800D8C78;
extern s8 D_800D8C82;
extern s8 D_800D8C83;
extern s8 D_800D8C84;
extern s8 D_800D8C85;
extern s8 D_800D8C86;
extern s8 D_800D8C87;
extern s8 D_800D8C88;
extern s8 D_800D8C89;
extern s8 D_800D8C8A;

void func_80052F14(void) {
    M2C_UNK *var_v1;
    s32 *var_a3;
    s32 var_a2_2;
    u8 var_a2;

    var_a2 = 0;
    var_v1 = &D_800D7820;
    __repair_rows: {
        M2C_FIELD(var_v1, u8 *, -5) = var_a2;
        M2C_FIELD(var_v1, s8 *, -7) = 0;
        M2C_FIELD(var_v1, s8 *, -6) = 0;
        M2C_FIELD(var_v1, s8 *, -4) = -1;
        M2C_FIELD(var_v1, s8 *, 0) = -1;
        var_a2 += 1;
        var_v1 += 0x174;
    }
if (var_a2 < 0xAU) goto __repair_rows;
    func_80053098();
    var_a3 = &D_800CFB90 + 0x4D50;
    var_a2_2 = 0x40;
    M2C_FIELD(&D_800CC1A0, s32 *, 0x868C) = 0;
    D_800D8C85 = 0;
    D_800D8C86 = 0;
    D_800D8C87 = 0;
    M2C_FIELD(&D_800CC1A0, s16 *, 0x8646) = -1;
    M2C_FIELD(&D_800CC1A0, s16 *, 0x8648) = -1;
    M2C_FIELD(&D_800CC1A0, s16 *, 0x3A0C) = 0;
    M2C_FIELD(&D_800CC1A0, s16 *, 0x3A0E) = 0;
    D_800D74EB = 0xFF;
    D_800D8C82 = 0xFF;
    D_800D8C83 = 0xFF;
    D_800D8C84 = 0xFF;
    D_800D8C8A = 0xFF;
    D_800D74EA = 0;
    D_800D8C88 = 0;
    D_800D8C89 = 0;
    D_800D5B08 = 0x78;
    D_800CFB90 = D_800CFB90 & ~0x800 & ~0x400;
    D_800D8C78 = D_800CFDD4;
    do {
        *var_a3 = -1;
        var_a2_2 -= 1;
        var_a3 += 4;
    } while (var_a2_2 != 0);
    if (D_800CFBB0 & 0x400) {
        D_800CFBB0 &= ~0x400;
    }
    D_800CFCBE &= 0xFFF;
}
