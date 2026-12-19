/* identical to func_80022774 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

s32 func_80015FE8(void);                          /* extern */
extern void *D_800DCB88;

void func_80022774(void) {
    s16 temp_v0_2;
    u8 temp_v0;
    s32 temp_anm;

    temp_v0 = M2C_FIELD(D_800DCB88, u8 *, 3);
    if (temp_v0 != 0) {
        M2C_FIELD(D_800DCB88, u8 *, 3) = (u8) (temp_v0 - 1);
        if (M2C_FIELD(D_800DCB88, u8 *, 3) == 0) {
            M2C_FIELD(D_800DCB88, u16 *, 0x18) = (u16) (M2C_FIELD(D_800DCB88, u16 *, 0x18) | 0x2003);
            temp_v0_2 = M2C_FIELD(D_800DCB88, u16 *, 0x3A) - ((func_80015FE8() % 10) * 0xA);
            M2C_FIELD(D_800DCB88, s16 *, 6) = temp_v0_2;
            M2C_FIELD(D_800DCB88, s16 *, 4) = temp_v0_2;
        }
    } else if (M2C_FIELD(D_800DCB88, u8 *, 0x21) == M2C_FIELD(D_800DCB88, u8 *, 2)) {
        M2C_FIELD(D_800DCB88, u8 *, 0x21) = (u8) M2C_FIELD(D_800DCB88, u8 *, 0xB);
        temp_anm = M2C_FIELD(D_800DCB88, s32 *, 0x70) + (M2C_FIELD(D_800DCB88, u8 *, 0x21) * 8);
        M2C_FIELD(D_800DCB88, u8 *, 0x20) = M2C_FIELD(temp_anm, u8 *, 2);
        M2C_FIELD(D_800DCB88, u16 *, 0x18) = (u16) (M2C_FIELD(D_800DCB88, u16 *, 0x18) & 0xDFFC);
        M2C_FIELD(D_800DCB88, u8 *, 3) = (u8) ((func_80015FE8() % 50) + 0x32);
    }
}


