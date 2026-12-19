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

void func_80079368(s32); /* matched callee */
s32 func_800956E4(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_80095724(s32);                         /* extern */
M2C_UNK func_800957A4();                            /* extern */
M2C_UNK func_800957B4();                            /* extern */
extern s32 D_800AB280;
extern s32 D_800AB6E8;
extern M2C_UNK func_80078AC0;

void func_800792EC(void) {
    s32 temp_v0;

    if (D_800AB6E8 == 0) {
        D_800AB6E8 = 1;
        func_800957A4();
        func_80079368((s32) &func_80078AC0);
        temp_v0 = func_800956E4(0xF0000009, 0x20, 0x2000, 0);
        D_800AB280 = temp_v0;
        func_80095724(temp_v0);
        func_800957B4();
    }
}
