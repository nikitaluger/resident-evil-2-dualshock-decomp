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

extern u16 gActorClimbFlag[];
s32 playFootstepSound(s32 arg0, s32 arg1, void *arg2);
void soundEffect(s32 arg0, void *arg1);
u32 advanceAnimationFrame(u8 *arg0, u32 arg1, u32 arg2, u32 arg3);
void moveActorByVelocity(void *arg0, s32 arg1);
void updatePlayerFootMatrix(u8 *arg0, u32 arg1, u32 arg2);
void padVibSet1(s32 arg0, s32 arg1, s32 arg2);
void padVibFadeSet(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern u8 gWalkSpeedTable;

typedef struct {
    s16 v[3];
} LifeSeqTable;

typedef struct {
    u8 pad00[4];
    s32 unk_04;
    u8 unk_08;
    u8 pad09[0x6D];
    s16 angle;        /* 0x76: turn angle */
    u8 pad78[0xCC];
    s16 unk_144;
    u8 pad146[2];
    s16 unk_148;
    u8 pad14A[2];
    s32 seqOffset;    /* 0x14C: offset into the animation sequence data */
    u8 pad150;
    s8 lifeState;     /* 0x151: 0 normal, 1 caution, 2 danger */
    u8 pad152[0x26];
    s32 *pSeqFrame;   /* 0x178: current frame entry in the sequence */
    u8 pad17C[4];
    u32 kan;          /* 0x180: animation data */
    u32 seq;          /* 0x184: animation sequence */
} PlayerMove;

/**
 * Runs the player's walk/turn move state machine: sets the animation sequence
 * offset for the current life tier, plays footsteps, turns the character toward
 * the target angle, and advances the animation until the move finishes.
 */
void plMoveTurnAlign(PlayerMove *pEm, u32 kan, u32 seq) {
    LifeSeqTable seqTable;
    s32 frameFlags;

    seqTable = *(LifeSeqTable *)&gWalkSpeedTable;
    switch (((u8 *)pEm)[6]) {
    case 0:
        ((u8 *)pEm)[6] = 1;
        pEm->seqOffset = seqTable.v[pEm->lifeState] + 0x70000;
        /* fallthrough */
    case 1:
        frameFlags = *pEm->pSeqFrame;
        if (frameFlags & 0x4000) {
            playFootstepSound(1, (((u32)(frameFlags & 0x2000) >> 0xD) * 3) + 4, pEm);
            *gActorClimbFlag |= 4;
        }
        advanceAnimationFrame((u8 *)pEm, pEm->kan, pEm->seq, 0x200);
        if (pEm->angle & 0x200) {
            pEm->angle += (pEm->angle >> 2) & 0xFF;
        } else {
            pEm->angle -= (pEm->angle >> 2) & 0xFF;
        }
        if ((pEm->angle & 0x3E0) == 0) {
            pEm->angle &= 0xFF00;
            ((u8 *)pEm)[6] = 2;
        }
        break;
    case 2:
        ((u8 *)pEm)[6] = 3;
        pEm->seqOffset = 0x70007;
        /* fallthrough */
    case 3:
        ((u8 *)pEm)[6] += advanceAnimationFrame((u8 *)pEm, kan, seq, 0x200);
        break;
    case 4:
        ((u8 *)pEm)[6] = 5;
        pEm->seqOffset = 0x70008;
        /* fallthrough */
    case 5:
        if (((u8 *)pEm)[0x14D] == 1) {
            soundEffect(0x2040001, (u8 *)pEm + 0x38);
            padVibSet0(2, 0);
            padVibSet1(3, 0x96, 0);
            padVibFadeSet(0x14, 0x96, 0, 3);
        }
        advanceAnimationFrame((u8 *)pEm, kan, seq, 0x200);
        if (pEm->unk_08 == 15) {
            pEm->unk_144 = 5;
        }
        if (*pEm->pSeqFrame & 0x2000) {
            if (pEm->unk_08 != 15) {
                updatePlayerFootMatrix((u8 *)pEm, 1, 0);
            } else {
                updatePlayerFootMatrix((u8 *)pEm, 1, 1);
            }
        }
        pEm->unk_148 = 0;
        moveActorByVelocity(pEm, 0);
        break;
    case 6:
        ((u8 *)pEm)[6] += advanceAnimationFrame((u8 *)pEm, kan, seq, 0x10200);
        break;
    case 7:
        pEm->unk_04 = 1;
        break;
    }
}
