/* identical to func_800153F4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

M2C_UNK func_8002CEB0(s32, M2C_UNK *, M2C_UNK *);   /* extern */
M2C_UNK func_8008DB5C(M2C_UNK *, void *, s16 *);    /* extern */
M2C_UNK func_8008E1AC(s16 *, M2C_UNK *);            /* extern */

void func_800153F4(void *arg0, s32 arg1, s32 arg2) {
    s16 sp10[4];
    s16 sp18[16];
    s16 sp38[16];

    sp10[0] = 0;
    sp10[1] = M2C_FIELD(arg0, u16 *, 0x76) + arg1;
    sp10[2] = M2C_FIELD(arg0, u16 *, 0x78) + arg2;
    func_8008E1AC(sp10, &sp18);
    func_8002CEB0(M2C_FIELD(arg0, s32 *, 0x80), &sp18, &sp38);
    func_8008DB5C(&sp38, arg0 + 0x144, sp10);
    M2C_FIELD(arg0, s32 *, 0x38) = (s32) (M2C_FIELD(arg0, s32 *, 0x38) + sp10[0]);
    M2C_FIELD(arg0, s32 *, 0x3C) = (s32) (M2C_FIELD(arg0, s32 *, 0x3C) + sp10[1]);
    M2C_FIELD(arg0, s32 *, 0x40) = (s32) (M2C_FIELD(arg0, s32 *, 0x40) + sp10[2]);
}


