/* identical to func_8003F0FC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

M2C_UNK func_800396B0();                            /* extern */
M2C_UNK func_8005BA00(M2C_UNK, void *, void *);     /* extern */
extern s32 D_800CFB90;

void func_8003F118(void *arg0, s32 arg1) {
    if ((!(arg1 & 0x10) || !(D_800CFB90 & 0x2000)) && (M2C_FIELD(arg0, u8 *, 6) == 5)) {
        M2C_FIELD(arg0, u8 *, 6) = 6U;
        M2C_FIELD(arg0, s8 *, 0x14C) = 7;
        M2C_FIELD(arg0, s8 *, 0x14D) = 0;
        M2C_FIELD(arg0, s8 *, 0x14E) = 7;
        func_8005BA00(0x02000001, arg0 + 0x38, arg0);
        func_800396B0();
    }
}
