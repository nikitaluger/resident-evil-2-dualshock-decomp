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

extern void *D_800CE338;
extern s32 gSystemFlg;
extern M2C_UNK dieDemo;

void initDieDemoCameraMatrix(void) {
    s16 temp_v0;
    s16 var_a0;
    s32 temp_v1;
    void *temp_a1;
    void *temp_v1_2;

    temp_a1 = (M2C_UNK *)((s8 *)&dieDemo + 0x1F4);
    if (gSystemFlg & 0x800) {
        M2C_FIELD(&dieDemo, s16 *, 0x1F8) = -1;
        M2C_FIELD(&dieDemo, s16 *, 0x1FA) = 1;
        M2C_FIELD(&dieDemo, s16 *, 0x1FC) = -1;
        M2C_FIELD(&dieDemo, s16 *, 0x1FE) = -1;
        M2C_FIELD(&dieDemo, s16 *, 0x200) = 1;
        M2C_FIELD(&dieDemo, s16 *, 0x202) = 1;
        M2C_FIELD(&dieDemo, s16 *, 0x204) = 1;
        M2C_FIELD(&dieDemo, s16 *, 0x206) = -1;
    } else {
        var_a0 = 0;
        do {
            temp_v1 = var_a0 << 0x10;
            temp_v0 = var_a0 + 1;
            var_a0 = temp_v0;
            temp_v1_2 = temp_a1 + (temp_v1 >> 0xE);
            M2C_FIELD(temp_v1_2, s16 *, 4) = 0;
            M2C_FIELD(temp_v1_2, s16 *, 6) = 0;
        } while (temp_v0 < 4);
    }
    D_800CE338 = temp_a1;
}
