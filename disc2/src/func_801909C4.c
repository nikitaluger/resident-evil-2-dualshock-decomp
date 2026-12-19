/* adapted from similar verified C in func_801909C4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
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

void func_80190E44(void); /* matched callee */
M2C_UNK func_80190AA4();                            /* extern */
M2C_UNK func_80190D7C();                            /* extern */
M2C_UNK func_80191328();                            /* extern */
extern s32 func_8019388C;
extern u16 func_8019389C;
extern u16 D_800CFC26;
extern void *D_800CFD48;
extern M2C_UNK D_801934BC;
extern M2C_UNK D_801936BC;

void func_801909C4(void) {
    M2C_FIELD(&D_801936BC, s32 *, 0x1DC) = 0xBB8;
    M2C_FIELD(&D_801936BC, s16 *, 0x1B4) = 8;
    M2C_FIELD(&D_801936BC, s16 *, 0x1EA) = 1;
    M2C_FIELD(&D_801936BC, s16 *, 0x1E2) = 0x10;
    M2C_FIELD(&D_801936BC, s16 *, 0x1B8) = 0;
    M2C_FIELD(&D_801936BC, s32 *, 0x1E4) = 0;
    M2C_FIELD(&D_801936BC, M2C_UNK **, 0x1F0) = (void *) (&D_801934BC + 0x19);
    func_8019389C = D_800CFC26;
    M2C_FIELD(&D_801936BC, s32 *, 0x1C4) = (s32) (M2C_FIELD(D_800CFD48, s32 *, 0x60) - 0x3E8);
    M2C_FIELD(&D_801936BC, s32 *, 0x1CC) = (s32) M2C_FIELD(D_800CFD48, s32 *, 0x5C);
    M2C_FIELD(&D_801936BC, s32 *, 0x1D4) = (s32) M2C_FIELD(D_800CFD48, s32 *, 0x64);
    func_8019388C = M2C_FIELD(D_800CFD48, s32 *, 0x60) - 0x12C;
    func_80190E44();
    func_80190AA4();
    func_80190D7C();
    func_80191328();
}
