extern u16 gActorClimbFlag[];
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
extern signed char D_80010EE4[];
s32 moveActorByVelocity();
s32 evalActorMotion();
s32 randByte();
s32 espCall();
s32 advanceAnimationFrame();
s32 playFootstepSound();
extern s32 gGameStatusFlag[];
typedef struct { s8 a; s8 b; s8 c; } Rot3;
typedef struct { u8 pad[0x1E]; u16 f; } SCf;

/**
 * Per-actor update step: on first call it initializes the facing angle and clears
 * status bits, then advances the animation, plays footsteps and spawns blood/impact
 * ESP effects at the model's bone positions when the actor is hit, and finally
 * damps and applies its movement vector.
 */
void updateActorMotion(void *pActor) {
    Rot3 rotOfs;
    s16 vec[3];
    s32 status;
    s32 animFlags;
    u16 dmaFlags;
    u8 state;
    void *pModel0;
    void *pModel1;
    void *pModel2;

    rotOfs = *(Rot3 *)D_80010EE4;
    state = M2C_FIELD(pActor, u8 *, 6);
    if (state != 0) {
        if (state != 1) {

        } else {
            goto block_4;
        }
    } else {
        M2C_FIELD(pActor, s32 *, 0x14C) = (s32) ((u8) ((s8 *)&rotOfs)[M2C_FIELD(pActor, s8 *, 0x151)] + 0x70000);
        M2C_FIELD(pActor, u8 *, 6) = 1U;
        status = gGameStatusFlag[0];
        status &= ~0x80;
        dmaFlags = ((SCf *)gGameStatusFlag)->f;
        status &= ~0x40;
        gGameStatusFlag[0] = status;
        gActorClimbFlag[0] = dmaFlags | 4;
block_4:
        evalActorMotion(pActor, M2C_FIELD(pActor, s32 *, 0x180), M2C_FIELD(pActor, s32 *, 0x184), 0);
        advanceAnimationFrame(pActor, M2C_FIELD(pActor, s32 *, 0x180), M2C_FIELD(pActor, s32 *, 0x184), 0x200);
        animFlags = *M2C_FIELD(pActor, s32 **, 0x178);
        if (animFlags & 0x4000) {
            playFootstepSound(1, (((u32) (animFlags & 0x2000) >> 0xD) * 3) + 4, pActor);
            gActorClimbFlag[0] |= 4;
        }
        if ((M2C_FIELD(pActor, s16 *, 0x10C) != 0) && (M2C_FIELD(pActor, u8 *, 0x14D) & 1)) {
            pModel0 = M2C_FIELD(pActor, s32 **, 0x198);
            vec[0] = 0;
            vec[1] = 0x12C;
            vec[2] = 0;
            if (M2C_FIELD(pActor, s16 *, 0x10C) < (M2C_FIELD(pModel0, s32 *, 0x7C4) + 0x12C)) {
                espCall(((randByte() * 4) + 0x60C) | 0x1A000000, M2C_FIELD(pActor, s16 *, 0x76), pModel0 + 0x7AC, vec);
            }
            pModel1 = M2C_FIELD(pActor, s32 **, 0x198);
            if (M2C_FIELD(pActor, s16 *, 0x10C) < (M2C_FIELD(pModel1, s32 *, 0x9C8) + 0x12C)) {
                espCall(((randByte() * 4) + 0x60C) | 0x1A000000, M2C_FIELD(pActor, s16 *, 0x76), pModel1 + 0x9B0, vec);
            }
        }
        if ((M2C_FIELD(pActor, u8 *, 8) == 0xD) && ((M2C_FIELD(pActor, u8 *, 0x14D) & 7) == 7)) {
            pModel2 = M2C_FIELD(pActor, s32 **, 0x198);
            vec[0] = 0x100 - (randByte() * 2);
            vec[1] = -0x2E8 - (randByte() * 2);
            vec[2] = 0x100 - (randByte() * 2);
            {
                s32 tmp = (randByte() * 2) - 0x900;
                espCall(0x01262000, M2C_FIELD(pActor, s16 *, 0x76) - tmp, pModel2 + 0x48, vec);
            }
        }
    }
    if (M2C_FIELD(pActor, s8 *, 0x151) < 2) {
        M2C_FIELD(pActor, u16 *, 0x144) -= 0x11;
    }
    if (M2C_FIELD(pActor, s16 *, 0x10C) < (M2C_FIELD(pActor, s16 *, 0x1C2) - 0x1F4)) {
        M2C_FIELD(pActor, u16 *, 0x144) -= (s16) M2C_FIELD(pActor, u16 *, 0x144) / 3;
    }
    moveActorByVelocity(pActor, 0);
}
