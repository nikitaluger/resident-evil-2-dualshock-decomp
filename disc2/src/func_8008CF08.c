/* identical to func_8008CF50 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

M2C_UNK func_8008D3DC(s32 *, s32 *);                /* extern */
M2C_UNK func_8008DF30(s32 *, s32 *, s32 *);         /* extern */

void func_8008CF08(void *arg0, void *arg1) {
    s32 sp10[3];
    s32 sp20[3];
    s32 sp30[3];

    sp20[0] = (s32) M2C_FIELD(arg0, s16 *, 6);
    sp20[1] = (s32) M2C_FIELD(arg0, s16 *, 8);
    sp20[2] = (s32) M2C_FIELD(arg0, s16 *, 0xA);
    sp30[0] = (s32) M2C_FIELD(arg0, s16 *, 0xC);
    sp30[1] = (s32) M2C_FIELD(arg0, s16 *, 0xE);
    sp30[2] = (s32) M2C_FIELD(arg0, s16 *, 0x10);
    func_8008DF30(sp20, sp30, sp10);
    func_8008DF30(sp10, sp20, sp30);
    func_8008D3DC(sp10, sp10);
    func_8008D3DC(sp20, sp20);
    func_8008D3DC(sp30, sp30);
    M2C_FIELD(arg1, s16 *, 0) = (s16) sp10[0];
    M2C_FIELD(arg1, s16 *, 2) = (s16) sp10[1];
    M2C_FIELD(arg1, s16 *, 4) = (s16) sp10[2];
    M2C_FIELD(arg1, s16 *, 6) = (s16) sp20[0];
    M2C_FIELD(arg1, s16 *, 8) = (s16) sp20[1];
    M2C_FIELD(arg1, s16 *, 0xA) = (s16) sp20[2];
    M2C_FIELD(arg1, s16 *, 0xC) = (s16) sp30[0];
    M2C_FIELD(arg1, s16 *, 0xE) = (s16) sp30[1];
    M2C_FIELD(arg1, s16 *, 0x10) = (s16) sp30[2];
}
