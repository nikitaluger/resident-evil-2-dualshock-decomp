/* identical to func_8002CAC4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

void func_80032000(void); /* matched callee */
M2C_UNK func_80012FB8(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK *); /* extern */
M2C_UNK func_8002BDA8(M2C_UNK, M2C_UNK);            /* extern */
M2C_UNK func_8002C1A0(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
s32 func_8002C350(M2C_UNK);                         /* extern */
M2C_UNK func_80031FB0(M2C_UNK);                     /* extern */
extern M2C_UNK D_80010A14;
extern s8 D_800DFD0F;
extern u8 D_800DFD11;

void func_8002CAE0(void) {
    D_800DFD0F = 1;
    func_8002BDA8(0, 0);
    func_80012FB8(0xA7, 0x80198000, 0, &D_80010A14);
    func_8002C1A0(0x200, -0x400, 7, 0);
loop_1:
    if (func_8002C350(0) == 0) {
        func_80031FB0(1);
        goto loop_1;
    }
    D_800DFD11 = 1;
    do {
        func_80031FB0(1);
    } while (D_800DFD11 != 2);
    func_8002C1A0(0x200, 0x400, 7, 0);
loop_6:
    if (func_8002C350(0) == 0) {
        func_80031FB0(1);
        goto loop_6;
    }
    D_800DFD0F = 0;
    func_8002BDA8(2, 0);
    D_800DFD11 = 0;
    func_80032000();
}
