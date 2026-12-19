/* identical to func_8005E41C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

extern M2C_UNK *D_800CFF14;
extern M2C_UNK *D_800CFF18;
extern M2C_UNK *D_800CFF1C;
extern M2C_UNK *D_800CFF20;
extern M2C_UNK *D_800CFF24;
extern M2C_UNK *D_800CFF28;
extern M2C_UNK *D_800CFF2C;
extern M2C_UNK *D_800CFF30;
extern M2C_UNK *D_800CFF34;
extern M2C_UNK *D_800CFF38;
extern M2C_UNK *D_800CFF3C;
extern M2C_UNK *D_800CFF40;
extern M2C_UNK *D_800CFF44;
extern M2C_UNK *D_800CFF48;
extern M2C_UNK *D_800CFF4C;
extern M2C_UNK *D_800CFF50;
extern M2C_UNK *D_800CFF54;
extern M2C_UNK *D_800CFF58;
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
extern M2C_UNK func_8005CFA0;

void func_8005E3F4(void) {
    D_800CFF14 = &func_8005CFA0;
    D_800CFF18 = &func_8005CFA0;
    D_800CFF1C = &func_8005CFA0;
    D_800CFF20 = &func_8005CFA0;
    D_800CFF24 = &func_8005CFA0;
    D_800CFF28 = &func_8005CFA0;
    D_800CFF2C = &func_8005CFA0;
    D_800CFF30 = &func_8005CFA0;
    D_800CFF34 = &func_8005CFA0;
    D_800CFF38 = &func_8005CFA0;
    D_800CFF3C = &func_8005CFA0;
    D_800CFF40 = &func_8005CFA0;
    D_800CFF44 = &func_8005CFA0;
    D_800CFF48 = &func_8005CFA0;
    D_800CFF4C = &func_8005CFA0;
    D_800CFF50 = &func_8005CFA0;
    D_800CFF54 = &func_8005CFA0;
    D_800CFF58 = &func_8005CFA0;
    D_800CFF5C = &func_8005CFA0;
    D_800CFF60 = &func_8005CFA0;
    D_800CFF64 = &func_8005CFA0;
    D_800CFF68 = &func_8005CFA0;
    D_800CFF6C = &func_8005CFA0;
    D_800CFF70 = &func_8005CFA0;
    D_800CFF74 = &func_8005CFA0;
    D_800CFF78 = &func_8005CFA0;
    D_800CFF7C = &func_8005CFA0;
    D_800CFF80 = &func_8005CFA0;
}
