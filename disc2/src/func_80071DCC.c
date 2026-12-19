/* identical to func_80071E14 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

s32 func_80069538();                                /* extern */
M2C_UNK func_80072C24();                            /* extern */
M2C_UNK func_80073A68();                            /* extern */
M2C_UNK func_80073E88();                            /* extern */
M2C_UNK func_80074118(M2C_UNK);                     /* extern */
M2C_UNK func_800743B0();                            /* extern */
M2C_UNK func_80074B68();                            /* extern */
M2C_UNK func_80074F04();                            /* extern */
M2C_UNK func_80075464(s32);                         /* extern */
M2C_UNK func_80075BE0(M2C_UNK);                     /* extern */
extern M2C_UNK D_800A9C58;
extern u8 D_800D5BA9;
extern u8 D_800D5BC1;

void func_80071DCC(void) {
    ((void (*)()) *(&D_800A9C58 + D_800D5BA9))();
    if (D_800D5BC1 == 0) {
        func_80075BE0(1);
        func_80074B68();
        func_80072C24();
        func_80074F04();
        func_80075464(func_80069538());
        func_80073A68();
        func_80073E88();
        func_80074118(0);
        func_800743B0();
    }
}
