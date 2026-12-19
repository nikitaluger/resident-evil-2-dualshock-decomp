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

s32 Rnd();
s32 espCall();
s32 CompM();
extern char GsIDMATRIX[];

void Pl_water(void *arg0) {
    s16 sp10[3];
    s32 temp_s0_2;
    s32 temp_s0_3;
    s32 temp_s0_4;
    s32 temp_s0_5;
    s32 temp_v0_3;
    s32 temp_v0_4;
    s32 temp_v0_5;
    void *temp_s0;

    temp_s0 = M2C_FIELD(arg0, s32 **, 0x198);
    CompM(arg0 + 0x24, temp_s0 + 0x18, temp_s0 + 0x48);
    sp10[0] = (s16) M2C_FIELD(temp_s0, s32 *, 0x5C);
    sp10[1] = M2C_FIELD(arg0, u16 *, 0x10C);
    sp10[2] = (s16) M2C_FIELD(temp_s0, s32 *, 0x64);
    temp_s0_2 = ((Rnd() * 4) + 0x818) | 0x1A000000;
    espCall(temp_s0_2, (s16) (M2C_FIELD(arg0, u16 *, 0x76) - (Rnd() * 4)), GsIDMATRIX, sp10);
    temp_s0_3 = ((Rnd() * 4) + 0x818) | 0x1A000000;
    temp_v0_3 = (Rnd() * 4) - 0x400;
    espCall(temp_s0_3, (s16) (M2C_FIELD(arg0, u16 *, 0x76) - temp_v0_3), GsIDMATRIX, sp10);
    temp_s0_4 = ((Rnd() * 4) + 0xC00) | 0x1A000000;
    temp_v0_4 = (Rnd() * 4) - 0x800;
    espCall(temp_s0_4, (s16) (M2C_FIELD(arg0, u16 *, 0x76) - temp_v0_4), GsIDMATRIX, sp10);
    temp_s0_5 = ((Rnd() * 4) + 0xC00) | 0x1A000000;
    temp_v0_5 = (Rnd() * 4) - 0xC00;
    espCall(temp_s0_5, (s16) (M2C_FIELD(arg0, u16 *, 0x76) - temp_v0_5), GsIDMATRIX, sp10);
}
