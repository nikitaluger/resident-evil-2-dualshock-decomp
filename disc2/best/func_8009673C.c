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

s32 func_80096C10();                                /* extern */
M2C_UNK func_8009870C(M2C_UNK);                     /* extern */
extern M2C_UNK (*D_800C3958)(s32);
extern s32 D_800C399C;
extern M2C_UNK D_800C39DC;

void func_8009673C(void) {
    s32 (*temp_v0)(s32 *);
    s32 temp_v0_2;

    temp_v0 = *(&D_800C39DC + D_800C399C);
    D_800C399C += 1;
    temp_v0_2 = temp_v0(&D_800C399C);
    if (temp_v0_2 >= 0) {
        if (D_800C399C != 0) {
            func_8009870C(0x3C);
            if (func_80096C10() == 0) {
                D_800C3958(-3);
            }
        }
        if (D_800C399C >= 5) {
            D_800C399C -= 1;
        }
    } else {
        D_800C3958(temp_v0_2);
    }
}
