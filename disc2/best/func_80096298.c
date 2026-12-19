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

s32 func_80096528(s32);                             /* extern */
M2C_UNK func_8009673C(s32);                         /* extern */
extern M2C_UNK (*D_800C3958)(M2C_UNK);
extern s32 D_800C398C;
extern s32 D_800C3990;
extern s32 D_800C3998;
extern s32 D_800C399C;
extern s32 D_800C39A0;
extern s32 D_800C39A8;
extern s32 D_800C39AC;
extern void *D_800C39BC;
extern s32 D_800C39C0;
extern s32 D_800C4070;
extern s32 D_800C4074;

s32 func_80096298(void) {
    s32 temp_v1;

    D_800C39C0 = 1;
    if ((D_800C39A8 != 0) && (D_800C4070 < 0x96)) {
        D_800C4070 += 1;
    }
    if ((D_800C39AC == 0) && (D_800C4074 < 0x96)) {
        D_800C4074 += 1;
    }
    if ((D_800C3990 != 0) && (D_800C39AC >= D_800C39A8)) {
        D_800C399C = 0;
        D_800C3998 = D_800C39A8;
        if (func_80096528(D_800C398C + (D_800C39A8 * 0xF0)) == 0) {
            D_800C3958(0xFFFF);
        }
        temp_v1 = D_800C3998;
        D_800C39A0 = 0;
        if (D_800C39AC >= temp_v1) {
            __repair_rows: {
                func_8009673C(D_800C398C + (temp_v1 * 0xF0));
            }
if (D_800C39AC >= D_800C3998) goto __repair_rows;
        }
        M2C_FIELD(D_800C39BC, s16 *, 0xE) = 0x88;
    }
    return 0;
}
