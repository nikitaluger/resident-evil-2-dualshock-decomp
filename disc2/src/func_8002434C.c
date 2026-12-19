/* identical to func_8002434C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

M2C_UNK func_8001CBE8(M2C_UNK, M2C_UNK, void *, s16 *); /* extern */
M2C_UNK func_80039498(M2C_UNK, M2C_UNK);            /* extern */
M2C_UNK func_800395D4(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
void *func_8004763C(s32 *, M2C_UNK, M2C_UNK);       /* extern */
M2C_UNK func_8005BA00(M2C_UNK, s32 *);              /* extern */
extern void *D_800DCB88;

void func_8002434C(void) {
    s32 sp10[3];
    s16 sp20[3];
    s8 temp_v0_2;
    void *temp_v0;
    void *p;

    if (M2C_FIELD(D_800DCB88, s8 *, 0x1B) == 3) {
        M2C_FIELD(D_800DCB88, u16 *, 4) = (u16) ((M2C_FIELD(D_800DCB88, u16 *, 4) * 0x5D) / 100);
        M2C_FIELD(D_800DCB88, u16 *, 6) = (u16) ((M2C_FIELD(D_800DCB88, u16 *, 6) * 0x62) / 100);
        return;
    }
    M2C_FIELD(D_800DCB88, u16 *, 4) = (u16) ((M2C_FIELD(D_800DCB88, u16 *, 4) * 0x67) / 100);
    sp10[0] = (s32) M2C_FIELD(D_800DCB88, s16 *, 0x3C);
    sp10[1] = (s32) M2C_FIELD(D_800DCB88, s16 *, 0x3E);
    sp10[2] = (s32) M2C_FIELD(D_800DCB88, s16 *, 0x40);
    temp_v0 = func_8004763C(sp10, 0x258, 5);
    if (temp_v0 != NULL) {
        temp_v0_2 = M2C_FIELD(D_800DCB88, s8 *, 0x1B);
        if (temp_v0_2 == 0) {
            M2C_FIELD(D_800DCB88, s8 *, 0x1B) = (s8) (temp_v0_2 | 0x80);
            sp10[0] = (s32) M2C_FIELD(D_800DCB88, s16 *, 0x34);
            sp10[1] = (s32) M2C_FIELD(D_800DCB88, s16 *, 0x36);
            sp10[2] = (s32) M2C_FIELD(D_800DCB88, s16 *, 0x38);
            func_8005BA00(0x031D0001, sp10);
            sp20[0] = sp10[0] - M2C_FIELD(temp_v0, s32 *, 0x38);
            sp20[1] = sp10[1] - M2C_FIELD(temp_v0, s32 *, 0x3C);
            sp20[2] = sp10[2] - M2C_FIELD(temp_v0, s32 *, 0x40);
            func_8001CBE8(0x030F1000, 0, temp_v0 + 0x24, sp20);
        }
        p = D_800DCB88;
        M2C_FIELD(p, s8 *, 1) = 0;
        M2C_FIELD(p, s8 *, 0) = 0;
        M2C_FIELD(p, s16 *, 0x18) = 0;
        if ((u8) M2C_FIELD(temp_v0, u8 *, 8) < 0x10U) {
            func_80039498(8, 0);
            func_800395D4(0xE, 0xB4, 0x3C, 0);
        }
    }
}
