/* identical to func_8003E31C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u16 gActorClimbFlag[];
typedef struct Vec4S16_8003E31C { s16 x; s16 y; s16 z; s16 pad; } Vec4S16_8003E31C;
extern Vec4S16_8003E31C D_80010F14;
extern s32 gGameStatusFlag[];
extern s32 gTurnStepWorldPos;
extern s32 D_800A4074;
extern s32 D_800A4078;
void moveActorByVelocity(void *, s32);
void applyActorMotionStep(void *, s32, s32);
void stepTurnTowardAngle(u8 *, s16, s16);
s32 getTurnStepTowardAngle(void *, s32, s32);
void evalActorMotion(u8 *, u8 *, u8 *, u32);
u32 advanceAnimationFrame(u8 *, u32, u32, u32);
void playFootstepSound(s32, s32, void *);
void *ApplyMatrix(void *, void *, void *);

/* pEm is the player work block; off accesses a field at a byte offset. */
#define FIELD(p, t, off) (*(t)((u8 *)(p) + (off)))
/* Rotate the local turn offset turnVec into world space and store it, plus the
 * character's world position, in the globals the effects/sound code reads. */
#define APPLY_POS_GLOBALS(p, vec) { \
    u8 *pParts; \
    ApplyMatrix((u8 *)(p) + 0x24, &(vec), &(vec)); \
    pParts = FIELD(p, u8 **, 0x198); \
    gTurnStepWorldPos = (vec).x + FIELD(pParts, s32 *, 0x5C); \
    D_800A4074 = (vec).y + FIELD(pParts, s32 *, 0x60); \
    D_800A4078 = (vec).z + FIELD(pParts, s32 *, 0x64); \
}

/**
 * Turn-in-place player action. Runs the 8-state machine in pEm->6 that animates the character pivoting
 * on the spot: it starts the turn animation, drives the turn angle and body offset toward the target,
 * plays footstep sounds, and clears the turn state when the animation ends. Returns the pad bit that
 * triggered a footstep.
 */
s32 plTurnStepAction(void *arg0) {
    u8 *pEm = (u8 *)arg0;
    /* Animation ids by turn direction (left/right). */
    u8 animIdTable[2] = { 0, 3 };
    /* Turn offset applied to the character position for this step. */
    Vec4S16_8003E31C turnVec;
    s32 padState;
    u16 padMask;

    do { } while (0);
    turnVec = D_80010F14;

    switch (FIELD(pEm, u8 *, 6)) {
    case 0:
        FIELD(pEm, s32 *, 0x14C) = 0x70000;
        FIELD(pEm, u8 *, 6) = 1;
        gGameStatusFlag[0] |= 0x40;
        FIELD(pEm, u8 *, 0x1D3) |= 0x80;
        FIELD(pEm, s32 *, 0) |= 4;
        /* fallthrough */
    case 1:
        stepTurnTowardAngle(pEm, FIELD(pEm, s16 *, 0x158), 0x50);
        if (getTurnStepTowardAngle(pEm, FIELD(pEm, s16 *, 0x158), 0x28) == 0) {
            FIELD(pEm, u8 *, 6) = 2;
            stepTurnTowardAngle(pEm, FIELD(pEm, s16 *, 0x158), 0x50);
        }
        advanceAnimationFrame(pEm, FIELD(pEm, u32 *, 0x180), FIELD(pEm, u32 *, 0x184), 0x200);
        break;
    case 2:
        FIELD(pEm, s32 *, 0x14C) = animIdTable[FIELD(pEm, s8 *, 0x16A)] + 0x30000;
        FIELD(pEm, u8 *, 6) = 3;
        FIELD(pEm, u8 *, 0x106) += FIELD(pEm, u8 *, 0x15A);
        if (FIELD(pEm, s8 *, 0x16A) != 0) {
            FIELD(pEm, u8 *, 0x106) -= FIELD(pEm, u8 *, 0x15A) * 2;
        }
        FIELD(FIELD(pEm, u8 **, 0x16C), s32 *, 0x14) = (s32)&gTurnStepWorldPos;
        FIELD(pEm, s16 *, 0x158) = 0;
        /* fallthrough */
    case 3:
        {
            evalActorMotion(pEm, (u8 *)FIELD(pEm, s32 *, 0x190), (u8 *)FIELD(pEm, s32 *, 0x194), 0);
            if (advanceAnimationFrame(pEm, FIELD(pEm, u32 *, 0x190), FIELD(pEm, u32 *, 0x194), 0x400) != 0) {
                FIELD(pEm, u8 *, 6) = 4;
                FIELD(pEm, s32 *, 0x14C) = animIdTable[FIELD(pEm, s8 *, 0x16A)] + 1;
                FIELD(pEm, u16 *, 0x15A)--;
                if (FIELD(pEm, s16 *, 0x15A) == 0) {
                    FIELD(pEm, u8 *, 6) = 5;
                    FIELD(pEm, s32 *, 0x14C) = animIdTable[FIELD(pEm, s8 *, 0x16A)] + 2;
                }
            }
            applyActorMotionStep(pEm, 0, 0);
            if (FIELD(pEm, s8 *, 0x16A) == 0) {
                FIELD(pEm, u16 *, 0x158) -= 0x14;
                FIELD(pEm, u16 *, 0x212) += 0x14;
                if (FIELD(pEm, s16 *, 0x158) < -200) {
                    FIELD(pEm, s16 *, 0x158) = -200;
                    FIELD(pEm, u16 *, 0x212) = 200;
                }
                turnVec.x = FIELD(pEm, u16 *, 0x158);
            } else {
                FIELD(pEm, u16 *, 0x158) += 0x14;
                FIELD(pEm, u16 *, 0x212) += 0x14;
                if (FIELD(pEm, s16 *, 0x158) > 200) {
                    FIELD(pEm, s16 *, 0x158) = 200;
                    FIELD(pEm, u16 *, 0x212) = 200;
                }
                turnVec.x = FIELD(pEm, u16 *, 0x158);
            }
            do { APPLY_POS_GLOBALS(pEm, turnVec); } while (0);
        }
        break;
    case 4:
        {
            evalActorMotion(pEm, (u8 *)FIELD(pEm, s32 *, 0x190), (u8 *)FIELD(pEm, s32 *, 0x194), 0);
            if (advanceAnimationFrame(pEm, FIELD(pEm, u32 *, 0x190), FIELD(pEm, u32 *, 0x194), 0x200) != 0) {
                FIELD(pEm, u16 *, 0x15A)--;
                if (FIELD(pEm, s16 *, 0x15A) == 0) {
                    FIELD(pEm, u8 *, 6) = 5;
                    FIELD(pEm, s32 *, 0x14C) = animIdTable[FIELD(pEm, s8 *, 0x16A)] + 2;
                }
            }
            applyActorMotionStep(pEm, 0, 0);
            turnVec.x = 200;
            if (FIELD(pEm, s8 *, 0x16A) == 0) { turnVec.x = -200; }
            do { APPLY_POS_GLOBALS(pEm, turnVec); } while (0);
        }
        break;
    case 5:
        {
            evalActorMotion(pEm, (u8 *)FIELD(pEm, s32 *, 0x190), (u8 *)FIELD(pEm, s32 *, 0x194), 0);
            if (advanceAnimationFrame(pEm, FIELD(pEm, u32 *, 0x190), FIELD(pEm, u32 *, 0x194), 0x200) != 0) {
                FIELD(pEm, u8 *, 6) = 6;
            }
            applyActorMotionStep(pEm, 0, 0);
            turnVec.x = 200;
            if (FIELD(pEm, s8 *, 0x16A) == 0) { turnVec.x = -200; }
            APPLY_POS_GLOBALS(pEm, turnVec);
        }
        break;
    case 6:
        FIELD(pEm, s32 *, 0x14C) = 0x70000;
        FIELD(pEm, u8 *, 6) = 7;
        FIELD(pEm, s16 *, 0x158) = 200;
        if (FIELD(pEm, s8 *, 0x16A) == 0) { FIELD(pEm, s16 *, 0x158) = -200; }
        /* fallthrough */
    case 7:
        {
            if (FIELD(pEm, s8 *, 0x16A) != 0) {
                FIELD(pEm, u16 *, 0x158) -= 50;
                FIELD(pEm, u16 *, 0x212) -= 50;
                if (FIELD(pEm, s16 *, 0x158) < 0) {
                    FIELD(pEm, s16 *, 0x158) = 0;
                    FIELD(pEm, u16 *, 0x212) = 0;
                }
            } else {
                FIELD(pEm, u16 *, 0x158) += 50;
                FIELD(pEm, u16 *, 0x212) -= 50;
                if (FIELD(pEm, s16 *, 0x158) > 0) {
                    FIELD(pEm, s16 *, 0x158) = 0;
                    FIELD(pEm, u16 *, 0x212) = 0;
                }
            }
            turnVec.x = FIELD(pEm, u16 *, 0x158);
            APPLY_POS_GLOBALS(pEm, turnVec);
            evalActorMotion(pEm, (u8 *)FIELD(pEm, s32 *, 0x180), (u8 *)FIELD(pEm, s32 *, 0x184), 0);
            advanceAnimationFrame(pEm, FIELD(pEm, u32 *, 0x180), FIELD(pEm, u32 *, 0x184), 0x200);
            moveActorByVelocity(pEm, 0);
            if (FIELD(pEm, u8 *, 0x14D) >= 10) {
                FIELD(pEm, s32 *, 4) = 1;
                FIELD(pEm, s32 *, 0) &= ~8;
                gGameStatusFlag[0] &= ~0x40;
                FIELD(pEm, u8 *, 0x1D3) &= 0x7F;
                FIELD(pEm, s32 *, 0) &= ~4;
                FIELD(FIELD(pEm, u8 **, 0x16C), s32 *, 0x14) = (s32)((u8 *)FIELD(pEm, u8 **, 0x198) + 0x5C);
            }
        }
        break;
    }

    padState = *FIELD(pEm, s32 **, 0x178);
    padMask = padState & 0x4000;
    if (padMask != 0) {
        playFootstepSound(0, (((u32)(padState & 0x2000) >> 13) * 3) + 4, pEm);
        padMask = gActorClimbFlag[0] | 4;
        gActorClimbFlag[0] = padMask;
    }
    return padMask;
}
