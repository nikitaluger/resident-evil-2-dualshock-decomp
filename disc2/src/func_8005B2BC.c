/* identical to func_8005B2E4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

M2C_UNK func_8007A0D8(s8, M2C_UNK, u8);             /* extern */
extern s32 D_800CFB2C;
extern u8 D_800D7578;
extern s8 D_800D757A;
extern u8 D_800D7580;
extern s8 D_800D7582;
extern u8 D_800D7588;
extern s8 D_800D758A;
extern s8 D_800DBB28;
extern s8 D_800DF2F8;
extern u8 D_800DFA97;

void func_8005B2BC(u8 arg0, s8 arg1) {
    if (!(D_800CFB2C & 0x2000)) {
        D_800DBB28 = 1;
        D_800DF2F8 = arg1;
        D_800DFA97 = arg0;
        if (D_800D7578 == 1) {
            func_8007A0D8(D_800D757A, 0x7F, arg0 & 0xFF);
        }
        if (D_800D7580 == 1) {
            func_8007A0D8(D_800D7582, 0x7F, D_800DFA97);
        }
        if (D_800D7588 == 1) {
            func_8007A0D8(D_800D758A, 0x7F, D_800DFA97);
        }
    }
}
