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

M2C_UNK SsSeqFadeOutWrapper(s8, M2C_UNK, u8);             /* extern */
extern s32 gSystemFlg;
extern u8 D_800D75C0;
extern s8 D_800D75C2;
extern u8 D_800D75C8;
extern s8 D_800D75CA;
extern u8 D_800D75D0;
extern s8 D_800D75D2;
extern s8 D_800DBB70;
extern s8 D_800DF340;
extern u8 D_800DFADF;

void func_8005B2E4(u8 arg0, s8 arg1) {
    if (!(gSystemFlg & 0x2000)) {
        D_800DBB70 = 1;
        D_800DF340 = arg1;
        D_800DFADF = arg0;
        if (D_800D75C0 == 1) {
            SsSeqFadeOutWrapper(D_800D75C2, 0x7F, arg0 & 0xFF);
        }
        if (D_800D75C8 == 1) {
            SsSeqFadeOutWrapper(D_800D75CA, 0x7F, D_800DFADF);
        }
        if (D_800D75D0 == 1) {
            SsSeqFadeOutWrapper(D_800D75D2, 0x7F, D_800DFADF);
        }
    }
}
