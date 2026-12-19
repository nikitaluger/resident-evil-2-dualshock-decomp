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

void DrawSync(s32);
s32 OpenTIM(s32);
s32 ReadTIM(s32);
M2C_UNK LoadImage(void *, s32);
extern u8 D_800CFBF0[];
extern u8 D_800CFBF1;

void func_801C0520(s32 arg0) {
    u8 sp10[0x18];
    s16 *temp_a1;
    s16 temp_v0;
    s16 temp_v0_2;
    s16 var_v0;
    s32 var_v1;
    void *temp_s0;
    void *temp_v1;
    s32 temp_a1_2;

    OpenTIM(arg0);
    temp_s0 = ReadTIM((s32) sp10);
    temp_a1 = M2C_FIELD(temp_s0, s16 **, 0xC);
    temp_v0 = D_800CFBF0[0] << 6;
    if ((u8) D_800CFBF0[0] >= 0x10U) {
        var_v0 = temp_v0 - 0x400;
    } else {
        var_v0 = temp_v0;
    }
    M2C_FIELD(temp_a1, s16 *, 0) = var_v0;
    M2C_FIELD(M2C_FIELD(temp_s0, M2C_UNK **, 0xC), s16 *, 2) = (s16) (((u8) D_800CFBF0[0] >= 0x10U) << 8);
    LoadImage(M2C_FIELD(temp_s0, M2C_UNK **, 0xC), M2C_FIELD(temp_s0, s32 *, 0x10));
    temp_v0_2 = M2C_FIELD(M2C_FIELD(temp_s0, M2C_UNK **, 0xC), s16 *, 4);
    var_v1 = temp_v0_2 + 0x3F;
    if (var_v1 < 0) {
        var_v1 = temp_v0_2 + 0x7E;
    }
    D_800CFBF0[0] += var_v1 >> 6;
    if (M2C_FIELD(temp_s0, s32 *, 8) != 0) {
        M2C_FIELD(M2C_FIELD(temp_s0, M2C_UNK **, 4), s16 *, 2) = (s16) (D_800CFBF1 + 0x1E0);
        LoadImage(M2C_FIELD(temp_s0, M2C_UNK **, 4), M2C_FIELD(temp_s0, s32 *, 8));
        D_800CFBF1 += M2C_FIELD(M2C_FIELD(temp_s0, M2C_UNK **, 4), u8 *, 6);
    }
    temp_v1 = M2C_FIELD(temp_s0, M2C_UNK **, 4);
    M2C_FIELD(temp_v1, u16 *, 2) = (u16) (M2C_FIELD(temp_v1, u16 *, 2) + 1);
    temp_a1_2 = arg0 + 0x10220;
    M2C_FIELD(temp_s0, s32 *, 8) = temp_a1_2;
    LoadImage(M2C_FIELD(temp_s0, M2C_UNK **, 4), temp_a1_2);
    DrawSync(0);
}
