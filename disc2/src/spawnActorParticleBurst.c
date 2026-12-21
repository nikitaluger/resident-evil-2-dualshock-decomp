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

s32 randByte();
s32 espCall();
s32 ComposeMatrix();
extern char gIdentityMatrix[];

/**
 * Spawns a burst of four ESP particle sprites around an actor: composes the
 * actor's world pose with the local matrix of its attached part, then emits the
 * sprites at that ground position, 90 degrees apart around the facing angle
 * with random jitter and alternating scale. Runs on footsteps, landings and
 * weapon actions.
 */
void spawnActorParticleBurst(ActorEffect *pActor) {
    s16 pos[3];
    s32 effectBit0;
    s32 effectBit1;
    s32 effectBit2;
    s32 effectBit3;
    s32 angleOfs1;
    s32 angleOfs2;
    s32 angleOfs3;
    ActorPart *pPart;

    pPart = M2C_FIELD(pActor, ActorPart **, 0x198);
    ComposeMatrix(&pActor->pose, &pPart->local, &pPart->world);
    pos[0] = (s16) M2C_FIELD(pPart, s32 *, 0x5C);
    pos[1] = M2C_FIELD(pActor, u16 *, 0x10C);
    pos[2] = (s16) M2C_FIELD(pPart, s32 *, 0x64);
    effectBit0 = ((randByte() * 4) + 0x818) | 0x1A000000;
    espCall(effectBit0, (s16) (M2C_FIELD(pActor, u16 *, 0x76) - (randByte() * 4)), gIdentityMatrix, pos);
    effectBit1 = ((randByte() * 4) + 0x818) | 0x1A000000;
    angleOfs1 = (randByte() * 4) - 0x400;
    espCall(effectBit1, (s16) (M2C_FIELD(pActor, u16 *, 0x76) - angleOfs1), gIdentityMatrix, pos);
    effectBit2 = ((randByte() * 4) + 0xC00) | 0x1A000000;
    angleOfs2 = (randByte() * 4) - 0x800;
    espCall(effectBit2, (s16) (M2C_FIELD(pActor, u16 *, 0x76) - angleOfs2), gIdentityMatrix, pos);
    effectBit3 = ((randByte() * 4) + 0xC00) | 0x1A000000;
    angleOfs3 = (randByte() * 4) - 0xC00;
    espCall(effectBit3, (s16) (M2C_FIELD(pActor, u16 *, 0x76) - angleOfs3), gIdentityMatrix, pos);
}
