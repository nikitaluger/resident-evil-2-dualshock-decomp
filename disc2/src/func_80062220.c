/* identical to func_80062248 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

s32 func_80015614(M2C_UNK *, s32, s32, M2C_UNK);    /* extern */
s32 func_80015714(void *, s16, M2C_UNK);            /* extern */
extern M2C_UNK D_800CFBB0;
extern s16 D_800CFC26;

void func_80062220(void *arg0) {
    s32 temp_v0;

    if (M2C_FIELD(arg0, u8 *, 6) == 0) {
        temp_v0 = func_80015614(&D_800CFBB0, M2C_FIELD(arg0, s32 *, 0x38), M2C_FIELD(arg0, s32 *, 0x40), 1);
        M2C_FIELD(arg0, u16 *, 0x15A) = (u16) (temp_v0 * 0x60);
        if ((temp_v0 * 0x600000) == 0) {
            M2C_FIELD(arg0, u16 *, 0x15A) = 0x60U;
        }
        M2C_FIELD(arg0, s8 *, 0x16A) = 0;
    }
    if ((func_80015714(arg0, D_800CFC26, 0x200) == 0) && (M2C_FIELD(arg0, s8 *, 0x16A) >= 6)) {
        M2C_FIELD(arg0, s32 *, 4) = 1;
    }
    if (M2C_FIELD(arg0, s8 *, 0x16A) >= 0x79) {
        M2C_FIELD(arg0, s32 *, 4) = 1;
    }
    M2C_FIELD(arg0, u16 *, 0x76) = (u16) (M2C_FIELD(arg0, u16 *, 0x76) + M2C_FIELD(arg0, u16 *, 0x15A));
}
