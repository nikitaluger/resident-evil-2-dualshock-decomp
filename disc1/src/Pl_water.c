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
extern char gIdentityMatrix[];

/**
 * Spawns four water-splash effects around an actor standing in water: builds a position vector from
 * the model work (at actor+0x198) and the actor's floor height, then calls espCall with jittered
 * effect ids and angles relative to the actor's facing.
 */
void Pl_water(void *pActor) {
    s16 pos[3];
    s32 temp_s0_2;
    s32 temp_s0_3;
    s32 temp_s0_4;
    s32 temp_s0_5;
    s32 temp_v0_3;
    s32 temp_v0_4;
    s32 temp_v0_5;
    void *pModel;

    pModel = M2C_FIELD(pActor, s32 **, 0x198);
    CompM(pActor + 0x24, pModel + 0x18, pModel + 0x48);
    pos[0] = (s16) M2C_FIELD(pModel, s32 *, 0x5C);
    pos[1] = M2C_FIELD(pActor, u16 *, 0x10C);
    pos[2] = (s16) M2C_FIELD(pModel, s32 *, 0x64);
    temp_s0_2 = ((Rnd() * 4) + 0x818) | 0x1A000000;
    espCall(temp_s0_2, (s16) (M2C_FIELD(pActor, u16 *, 0x76) - (Rnd() * 4)), gIdentityMatrix, pos);
    temp_s0_3 = ((Rnd() * 4) + 0x818) | 0x1A000000;
    temp_v0_3 = (Rnd() * 4) - 0x400;
    espCall(temp_s0_3, (s16) (M2C_FIELD(pActor, u16 *, 0x76) - temp_v0_3), gIdentityMatrix, pos);
    temp_s0_4 = ((Rnd() * 4) + 0xC00) | 0x1A000000;
    temp_v0_4 = (Rnd() * 4) - 0x800;
    espCall(temp_s0_4, (s16) (M2C_FIELD(pActor, u16 *, 0x76) - temp_v0_4), gIdentityMatrix, pos);
    temp_s0_5 = ((Rnd() * 4) + 0xC00) | 0x1A000000;
    temp_v0_5 = (Rnd() * 4) - 0xC00;
    espCall(temp_s0_5, (s16) (M2C_FIELD(pActor, u16 *, 0x76) - temp_v0_5), gIdentityMatrix, pos);
}
