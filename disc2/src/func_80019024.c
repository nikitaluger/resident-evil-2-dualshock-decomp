/* identical to func_80019024 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

s32 func_80019628(); /* extern */
extern M2C_UNK D_8009A8A4;
extern M2C_UNK D_8009A938;
extern M2C_UNK D_8009A9CC;
extern M2C_UNK D_8009AA94;
extern M2C_UNK D_8009AB14;

void func_80019024(M2C_UNK *arg0, M2C_UNK *arg1) {
    M2C_UNK var;

    var = func_80019628(arg0, M2C_FIELD(arg0, M2C_UNK **, 0x198), &D_8009A8A4, arg1);
    var = func_80019628(arg0, M2C_FIELD(arg0, M2C_UNK **, 0x198), &D_8009A938, var);
    var = func_80019628(arg0, M2C_FIELD(arg0, M2C_UNK **, 0x198), &D_8009A9CC, var);
    var = func_80019628(arg0, M2C_FIELD(arg0, M2C_UNK **, 0x198), &D_8009AA94, var);
    var = func_80019628(arg0, M2C_FIELD(arg0, M2C_UNK **, 0x198), &D_8009AB14, var);
}
