typedef struct Vec4S16_8003E31C { s16 x; s16 y; s16 z; s16 pad; } Vec4S16_8003E31C;
extern Vec4S16_8003E31C gZeroVec4;
extern s32 gGameStatusFlags[];
extern s32 gAnchorPosX;
extern s32 gAnchorPosY;
extern s32 gAnchorPosZ;
void moveByFacingXZ(void *, s32);
void moveByFacing3D(void *, s32, s32);
void turnAngleToward(u8 *, s16, s16);
s32 angleRemaining(void *, s32, s32);
void updateMotionVelocity(u8 *, u8 *, u8 *, u32);
u32 updateMotionSequence(u8 *, u32, u32, u32);
void playFootstepSE(s32, s32, void *);
void *ApplyMatrixSV(void *, void *, void *);

#define FLD(p, t, o) (*(t)((u8 *)(p) + (o)))
#define APPLY_ANCHOR_POS(pEm, anchorVec) { \
    u8 *q198; \
    ApplyMatrixSV((u8 *)(pEm) + 0x24, &(anchorVec), &(anchorVec)); \
    q198 = FLD(pEm, u8 **, 0x198); \
    gAnchorPosX = (anchorVec).x + FLD(q198, s32 *, 0x5C); \
    gAnchorPosY = (anchorVec).y + FLD(q198, s32 *, 0x60); \
    gAnchorPosZ = (anchorVec).z + FLD(q198, s32 *, 0x64); \
}

/**
 * Action-routine state machine for a character's turn-and-step move. It turns the body angle toward a
 * target, plays the matching motion steps, translates the character along its facing, and keeps an
 * effect anchor position in sync; on the final frame it clears the action flags and restores the
 * anchor to a body part. Dispatched from the player routine table.
 */
s32 plTurnStepAction(void *pBase) {
    u8 *pEm = (u8 *)pBase;
    u8 motionTbl[2] = { 0, 3 };
    Vec4S16_8003E31C anchorVec;
    s32 seqFlags;
    u16 result;

    do { } while (0);
    anchorVec = gZeroVec4;

    switch (FLD(pEm, u8 *, 6)) {
    case 0:
        FLD(pEm, s32 *, 0x14C) = 0x70000;
        FLD(pEm, u8 *, 6) = 1;
        gGameStatusFlags[0] |= 0x40;
        FLD(pEm, u8 *, 0x1D3) |= 0x80;
        FLD(pEm, s32 *, 0) |= 4;
        /* fallthrough */
    case 1:
        turnAngleToward(pEm, FLD(pEm, s16 *, 0x158), 0x50);
        if (angleRemaining(pEm, FLD(pEm, s16 *, 0x158), 0x28) == 0) {
            FLD(pEm, u8 *, 6) = 2;
            turnAngleToward(pEm, FLD(pEm, s16 *, 0x158), 0x50);
        }
        updateMotionSequence(pEm, FLD(pEm, u32 *, 0x180), FLD(pEm, u32 *, 0x184), 0x200);
        break;
    case 2:
        FLD(pEm, s32 *, 0x14C) = motionTbl[FLD(pEm, s8 *, 0x16A)] + 0x30000;
        FLD(pEm, u8 *, 6) = 3;
        FLD(pEm, u8 *, 0x106) += FLD(pEm, u8 *, 0x15A);
        if (FLD(pEm, s8 *, 0x16A) != 0) {
            FLD(pEm, u8 *, 0x106) -= FLD(pEm, u8 *, 0x15A) * 2;
        }
        FLD(FLD(pEm, u8 **, 0x16C), s32 *, 0x14) = (s32)&gAnchorPosX;
        FLD(pEm, s16 *, 0x158) = 0;
        /* fallthrough */
    case 3:
        {
            updateMotionVelocity(pEm, (u8 *)FLD(pEm, s32 *, 0x190), (u8 *)FLD(pEm, s32 *, 0x194), 0);
            if (updateMotionSequence(pEm, FLD(pEm, u32 *, 0x190), FLD(pEm, u32 *, 0x194), 0x400) != 0) {
                FLD(pEm, u8 *, 6) = 4;
                FLD(pEm, s32 *, 0x14C) = motionTbl[FLD(pEm, s8 *, 0x16A)] + 1;
                FLD(pEm, u16 *, 0x15A)--;
                if (FLD(pEm, s16 *, 0x15A) == 0) {
                    FLD(pEm, u8 *, 6) = 5;
                    FLD(pEm, s32 *, 0x14C) = motionTbl[FLD(pEm, s8 *, 0x16A)] + 2;
                }
            }
            moveByFacing3D(pEm, 0, 0);
            if (FLD(pEm, s8 *, 0x16A) == 0) {
                FLD(pEm, u16 *, 0x158) -= 0x14;
                FLD(pEm, u16 *, 0x212) += 0x14;
                if (FLD(pEm, s16 *, 0x158) < -200) {
                    FLD(pEm, s16 *, 0x158) = -200;
                    FLD(pEm, u16 *, 0x212) = 200;
                }
                anchorVec.x = FLD(pEm, u16 *, 0x158);
            } else {
                FLD(pEm, u16 *, 0x158) += 0x14;
                FLD(pEm, u16 *, 0x212) += 0x14;
                if (FLD(pEm, s16 *, 0x158) > 200) {
                    FLD(pEm, s16 *, 0x158) = 200;
                    FLD(pEm, u16 *, 0x212) = 200;
                }
                anchorVec.x = FLD(pEm, u16 *, 0x158);
            }
            do { APPLY_ANCHOR_POS(pEm, anchorVec); } while (0);
        }
        break;
    case 4:
        {
            updateMotionVelocity(pEm, (u8 *)FLD(pEm, s32 *, 0x190), (u8 *)FLD(pEm, s32 *, 0x194), 0);
            if (updateMotionSequence(pEm, FLD(pEm, u32 *, 0x190), FLD(pEm, u32 *, 0x194), 0x200) != 0) {
                FLD(pEm, u16 *, 0x15A)--;
                if (FLD(pEm, s16 *, 0x15A) == 0) {
                    FLD(pEm, u8 *, 6) = 5;
                    FLD(pEm, s32 *, 0x14C) = motionTbl[FLD(pEm, s8 *, 0x16A)] + 2;
                }
            }
            moveByFacing3D(pEm, 0, 0);
            anchorVec.x = 200;
            if (FLD(pEm, s8 *, 0x16A) == 0) { anchorVec.x = -200; }
            do { APPLY_ANCHOR_POS(pEm, anchorVec); } while (0);
        }
        break;
    case 5:
        {
            updateMotionVelocity(pEm, (u8 *)FLD(pEm, s32 *, 0x190), (u8 *)FLD(pEm, s32 *, 0x194), 0);
            if (updateMotionSequence(pEm, FLD(pEm, u32 *, 0x190), FLD(pEm, u32 *, 0x194), 0x200) != 0) {
                FLD(pEm, u8 *, 6) = 6;
            }
            moveByFacing3D(pEm, 0, 0);
            anchorVec.x = 200;
            if (FLD(pEm, s8 *, 0x16A) == 0) { anchorVec.x = -200; }
            APPLY_ANCHOR_POS(pEm, anchorVec);
        }
        break;
    case 6:
        FLD(pEm, s32 *, 0x14C) = 0x70000;
        FLD(pEm, u8 *, 6) = 7;
        FLD(pEm, s16 *, 0x158) = 200;
        if (FLD(pEm, s8 *, 0x16A) == 0) { FLD(pEm, s16 *, 0x158) = -200; }
        /* fallthrough */
    case 7:
        {
            if (FLD(pEm, s8 *, 0x16A) != 0) {
                FLD(pEm, u16 *, 0x158) -= 50;
                FLD(pEm, u16 *, 0x212) -= 50;
                if (FLD(pEm, s16 *, 0x158) < 0) {
                    FLD(pEm, s16 *, 0x158) = 0;
                    FLD(pEm, u16 *, 0x212) = 0;
                }
            } else {
                FLD(pEm, u16 *, 0x158) += 50;
                FLD(pEm, u16 *, 0x212) -= 50;
                if (FLD(pEm, s16 *, 0x158) > 0) {
                    FLD(pEm, s16 *, 0x158) = 0;
                    FLD(pEm, u16 *, 0x212) = 0;
                }
            }
            anchorVec.x = FLD(pEm, u16 *, 0x158);
            APPLY_ANCHOR_POS(pEm, anchorVec);
            updateMotionVelocity(pEm, (u8 *)FLD(pEm, s32 *, 0x180), (u8 *)FLD(pEm, s32 *, 0x184), 0);
            updateMotionSequence(pEm, FLD(pEm, u32 *, 0x180), FLD(pEm, u32 *, 0x184), 0x200);
            moveByFacingXZ(pEm, 0);
            if (FLD(pEm, u8 *, 0x14D) >= 10) {
                FLD(pEm, s32 *, 4) = 1;
                FLD(pEm, s32 *, 0) &= ~8;
                gGameStatusFlags[0] &= ~0x40;
                FLD(pEm, u8 *, 0x1D3) &= 0x7F;
                FLD(pEm, s32 *, 0) &= ~4;
                FLD(FLD(pEm, u8 **, 0x16C), s32 *, 0x14) = (s32)((u8 *)FLD(pEm, u8 **, 0x198) + 0x5C);
            }
        }
        break;
    }

    seqFlags = *FLD(pEm, s32 **, 0x178);
    result = seqFlags & 0x4000;
    if (result != 0) {
        playFootstepSE(0, (((u32)(seqFlags & 0x2000) >> 13) * 3) + 4, pEm);
        result = Room_player_flg[0] | 4;
        Room_player_flg[0] = result;
    }
    return result;
}
