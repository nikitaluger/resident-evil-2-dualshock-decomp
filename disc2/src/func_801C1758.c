/* identical to func_801C1754 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

M2C_UNK func_8002C1A0(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_8002C2B0(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_8002C324(M2C_UNK);                     /* extern */
s32 func_8002C350(M2C_UNK);                         /* extern */
M2C_UNK func_80031FB0(M2C_UNK);                     /* extern */
extern s32 D_800CFB2C;
extern s8 D_800DFBD2;
extern s8 D_800DFBD3;

void func_801C1758(s32 arg0) {
    func_8002C324(1);
    func_8002C324(2);
    func_8002C324(3);
    func_8002C1A0(0x200, 0x1800, 7, 1);
loop_1:
    if (func_8002C350(0) == 0) {
        func_80031FB0(1);
        goto loop_1;
    }
    func_8002C1A0(0x200, 0, 7, 1);
    func_8002C2B0(0, 0x7FFF, 0xFFFFFF, 0);
    func_80031FB0(1);
    if ((arg0 == 0) && !(D_800CFB2C & 0x200000)) {
        D_800DFBD2 = 2;
        D_800DFBD3 = 2;
    }
}
