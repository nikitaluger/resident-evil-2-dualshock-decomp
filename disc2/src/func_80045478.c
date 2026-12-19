/* identical to func_800454A0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

M2C_UNK func_8001BF10(M2C_UNK, s16, s32, s16 *);    /* extern */
M2C_UNK func_80043D08(void *);                      /* extern */
M2C_UNK func_8005BA00(M2C_UNK, s32);                /* extern */
extern s16 D_800CFC26;
extern s8 D_800DF301;

void func_80045478(void *arg0) {
    s16 sp10[4];
    s8 *temp_parts;

    if (((M2C_FIELD(arg0, u8 *, 0x14D) % 3) & 0xFF) == 1) {
        temp_parts = (s8 *) M2C_FIELD(arg0, s32 *, 0x198);
        sp10[0] = 0x96;
        sp10[1] = 0x4B0;
        sp10[2] = 0;
        func_8001BF10(0x031D1200, D_800CFC26, (s32) (temp_parts + 0x7AC), sp10);
        D_800DF301 = 1;
    }
    if (M2C_FIELD(arg0, u8 *, 0x14D) == 1) {
        func_8005BA00(0x01000001, M2C_FIELD(arg0, s32 *, 0x198) + 0x790);
        func_80043D08(arg0);
    }
    if (M2C_FIELD(arg0, u8 *, 0x14D) == 0xB) {
        func_8005BA00(0x010B0001, M2C_FIELD(arg0, s32 *, 0x198) + 0x790);
    }
}


