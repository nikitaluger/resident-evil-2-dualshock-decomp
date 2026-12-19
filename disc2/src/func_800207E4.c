/* identical to func_800207E4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

s32 func_80015FE8();                                /* extern */
M2C_UNK func_8001CBE8(s32, s16, s32, void *);       /* extern */
extern void *D_800DCB88;

void func_800207E4(void) {
    func_8001CBE8((M2C_FIELD(D_800DCB88, u8 *, 2) << 0x10) | 0x09000800, (s16) (func_80015FE8() * 0x10), M2C_FIELD(D_800DCB88, s32 *, 0x6C), D_800DCB88 + 0x2C);
    func_8001CBE8(((M2C_FIELD(D_800DCB88, u8 *, 2) + 1) << 0x10) | 0x09001000, (s16) (func_80015FE8() * 0x10), M2C_FIELD(D_800DCB88, s32 *, 0x6C), D_800DCB88 + 0x2C);
    func_8001CBE8(((M2C_FIELD(D_800DCB88, u8 *, 2) + 2) << 0x10) | 0x09000C00, (s16) (func_80015FE8() * 0x10), M2C_FIELD(D_800DCB88, s32 *, 0x6C), D_800DCB88 + 0x2C);
    M2C_FIELD(D_800DCB88, s8 *, 0) = 0x2A;
}
