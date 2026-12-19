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

void func_800769E0();
extern char D_800CC1A0[];
extern s32 D_800CE26C;
extern s32 D_800CE290;
extern s32 D_800CFB2C;
extern u8 D_800D466A;
extern s16 D_800D47DA;
extern s16 D_800D47DC;
extern s16 D_800DFBD4;
extern s16 D_800DFC20;
extern s16 D_800DFC6C;
extern s16 D_800DFCB8;
extern u8 D_800DFD0E;
extern s8 D_800E86F4;

void func_8002C610(void) {
    func_800769E0(D_800CC1A0 + 0x39F0, 0x1419);
    D_800DFBD4 = -1;
    D_800DFC20 = -1;
    D_800DFC6C = -1;
    D_800DFCB8 = -1;
    D_800D47DC = -1;
    D_800D47DA = -1;
    D_800CE26C = 0xFFFF0000;
    D_800CE290 = 0xFFFF0000;
    D_800E86F4 = 0;
    D_800CFB2C &= 0x010008D9;
    D_800D466A = D_800DFD0E;
    M2C_FIELD(D_800CC1A0, s32 *, 0x39F0) |= 0x80000000;
}
