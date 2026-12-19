/* identical to func_801C348C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

M2C_UNK func_80059964(u8);                          /* extern */
extern u8 D_800CE599;
extern s32 D_800CFB2C;
extern s32 D_800CFB90;
extern s8 D_800CFBAA;
extern u16 D_800CFD06;
extern u16 D_800CFDC8;
extern u8 D_800CFDCA;
extern u8 D_800D4665;
extern M2C_UNK D_800D4667;
extern u8 D_800D4669;
extern u8 D_800D466A;
extern M2C_UNK D_800D466B;
extern u8 D_800D4675;
extern u16 D_800D4676;
extern u16 D_800D47D8;
extern u8 D_800D5BB0;
extern u8 D_800D5BB2;
extern u8 D_800DFD0E;
extern u8 D_800E8720;
extern u8 D_800EADF4;

void func_801C3490(void) {
    D_800CFB90 = M2C_FIELD(&D_800D466B, s32 *, 5);
    if (M2C_FIELD(&D_800D466B, s32 *, 5) & 0x04000000) {
        D_800CFB2C |= 0x20;
    }
    if (M2C_FIELD(&D_800D466B, s32 *, 5) & 0x20000000) {
        D_800CFB2C |= 0x80000;
    }
    if (M2C_FIELD(&D_800D466B, s32 *, 5) & 2) {
        D_800CFB2C |= 0x40;
    }
    D_800CFBAA = (s8) D_800D47D8;
    func_80059964(D_800D4665);
    D_800D5BB2 = M2C_FIELD(&D_800D466B, u8 *, 9);
    D_800D5BB0 = D_800D4675;
    D_800CFD06 = D_800D4676;
    D_800CFDCA = M2C_FIELD(&D_800D466B, u8 *, 0);
    D_800CFDC8 = M2C_FIELD(&D_800D466B, u16 *, 1);
    D_800E8720 = M2C_FIELD(&D_800D4667, u8 *, 1);
    D_800EADF4 = D_800D4669;
    D_800CE599 = D_800D4665;
    D_800DFD0E = D_800D466A;
}
