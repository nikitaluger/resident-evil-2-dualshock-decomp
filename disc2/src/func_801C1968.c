/* adapted from similar verified C in func_801C1968 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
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

typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;

void func_8008D3DC(s32, s32 *);              /* extern */
extern u8 D_801C4320[];
extern u8 func_801C382C[];
extern u8 D_801C394C[];

void func_801C1968(s32 arg0, s32 arg1, u8 *arg2) {
    s32 sp10[3];
    s32 temp_s0;
    u8 *temp_s0_2;
    u8 *temp_s1;
    u8 *temp_s2;

    temp_s1 = (arg0 * 0x10) + D_801C4320;
    temp_s0 = arg0 << 5;
    temp_s2 = temp_s0 + &func_801C382C[0xFC];
    temp_s0_2 = temp_s0 + &D_801C394C[0x5C];
    func_8008D3DC(arg1, sp10);
    *(s16 *)(temp_s2 + 0) = (s16)(sp10[0] * -(s32)temp_s1[4]);
    *(s16 *)(temp_s2 + 2) = (s16)(sp10[1] * -(s32)temp_s1[4]);
    *(s16 *)(temp_s2 + 4) = (s16)(sp10[2] * -(s32)temp_s1[4]);
    *(s16 *)(temp_s0_2 + 0) = (s16)(arg2[0] * 0x10);
    *(s16 *)(temp_s0_2 + 6) = (s16)(arg2[1] * 0x10);
    *(s16 *)(temp_s0_2 + 0xC) = (s16)(arg2[2] * 0x10);
}
