/* identical to func_80045B38 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

M2C_UNK func_80015558(void *, s32, s32, M2C_UNK);   /* extern */
s32 func_80015614(void *, s32, s32, M2C_UNK);       /* extern */
M2C_UNK func_80045BE8(void *);                      /* extern */

void func_80045B10(void *arg0) {
    u8 tmr_old;
    s32 ck_ret;
    void *pTgt;

    switch (M2C_FIELD(arg0, u8 *, 7)) {
    case 0:
        M2C_FIELD(arg0, u8 *, 7) = 1;
        func_80045BE8(arg0);
        pTgt = M2C_FIELD(arg0, void **, 0x1B4);
        if (pTgt == arg0) goto end_state;
        M2C_FIELD(arg0, s32 *, 0x14C) = 0xF0309;
        M2C_FIELD(arg0, u8 *, 0x16B) = 12;
    case 1:
        pTgt = M2C_FIELD(arg0, void **, 0x1B4);
        if (pTgt != arg0) func_80015558(arg0, M2C_FIELD(pTgt, s32 *, 0x38), M2C_FIELD(pTgt, s32 *, 0x40), 0xD8);
        ck_ret = func_80015614(arg0, M2C_FIELD(pTgt, s32 *, 0x38), M2C_FIELD(pTgt, s32 *, 0x40), 0x10);
        if (ck_ret == 0) M2C_FIELD(arg0, s16 *, 6) = 1;
        tmr_old = M2C_FIELD(arg0, u8 *, 0x16B);
        M2C_FIELD(arg0, u8 *, 0x16B) = tmr_old - 1;
        if (tmr_old != 0) return;
    end_state:
        M2C_FIELD(arg0, s16 *, 6) = 1;
    default:
        return;
    }
}
