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

extern M2C_UNK *D_800CFF5C;
extern M2C_UNK *D_800CFF60;
extern M2C_UNK *D_800CFF64;
extern M2C_UNK *D_800CFF68;
extern M2C_UNK *D_800CFF6C;
extern M2C_UNK *D_800CFF70;
extern M2C_UNK *D_800CFF74;
extern M2C_UNK *D_800CFF78;
extern M2C_UNK *D_800CFF7C;
extern M2C_UNK *D_800CFF80;
extern M2C_UNK *D_800CFF84;
extern M2C_UNK *D_800CFF88;
extern M2C_UNK *D_800CFF8C;
extern M2C_UNK *D_800CFF90;
extern M2C_UNK *D_800CFF94;
extern M2C_UNK *D_800CFF98;
extern M2C_UNK *D_800CFF9C;
extern M2C_UNK *D_800CFFA0;
extern M2C_UNK *D_800CFFA4;
extern M2C_UNK *D_800CFFA8;
extern M2C_UNK *D_800CFFAC;
extern M2C_UNK *D_800CFFB0;
extern M2C_UNK *D_800CFFB4;
extern M2C_UNK *D_800CFFB8;
extern M2C_UNK *D_800CFFBC;
extern M2C_UNK *D_800CFFC0;
extern M2C_UNK *D_800CFFC4;
extern M2C_UNK *D_800CFFC8;
extern M2C_UNK func_8005CFC8;

void func_8005E41C(void) {
    D_800CFF5C = &func_8005CFC8;
    D_800CFF60 = &func_8005CFC8;
    D_800CFF64 = &func_8005CFC8;
    D_800CFF68 = &func_8005CFC8;
    D_800CFF6C = &func_8005CFC8;
    D_800CFF70 = &func_8005CFC8;
    D_800CFF74 = &func_8005CFC8;
    D_800CFF78 = &func_8005CFC8;
    D_800CFF7C = &func_8005CFC8;
    D_800CFF80 = &func_8005CFC8;
    D_800CFF84 = &func_8005CFC8;
    D_800CFF88 = &func_8005CFC8;
    D_800CFF8C = &func_8005CFC8;
    D_800CFF90 = &func_8005CFC8;
    D_800CFF94 = &func_8005CFC8;
    D_800CFF98 = &func_8005CFC8;
    D_800CFF9C = &func_8005CFC8;
    D_800CFFA0 = &func_8005CFC8;
    D_800CFFA4 = &func_8005CFC8;
    D_800CFFA8 = &func_8005CFC8;
    D_800CFFAC = &func_8005CFC8;
    D_800CFFB0 = &func_8005CFC8;
    D_800CFFB4 = &func_8005CFC8;
    D_800CFFB8 = &func_8005CFC8;
    D_800CFFBC = &func_8005CFC8;
    D_800CFFC0 = &func_8005CFC8;
    D_800CFFC4 = &func_8005CFC8;
    D_800CFFC8 = &func_8005CFC8;
}
