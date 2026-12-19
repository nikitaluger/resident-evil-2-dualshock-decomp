/* identical to func_801BFAA8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

M2C_UNK func_80031FB0(M2C_UNK);                     /* extern */
M2C_UNK func_801C1AFC();                            /* extern */
M2C_UNK func_801C1BF0();                            /* extern */
M2C_UNK func_801C255C();                            /* extern */
extern M2C_UNK D_801C3A98;
extern M2C_UNK D_801C3B50;

void func_801BFAA8(void) {
    M2C_FIELD(&D_801C3B50, u8 *, 0x40) = 0U;
    M2C_FIELD(&D_801C3B50, s8 *, 0x41) = 0;
    M2C_FIELD(&D_801C3B50, s8 *, 0x42) = 0;
    M2C_FIELD(&D_801C3B50, s8 *, 0x43) = 0;
    while (1) {
        (*(void (**)())((u8 *)&D_801C3A98 + 0xA0 + M2C_FIELD(&D_801C3B50, u8 *, 0x40) * 4))();
        func_801C1BF0();
        func_801C1AFC();
        func_801C255C();
        func_80031FB0(1);
    }
}
