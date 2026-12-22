typedef struct {
    u16 v[3];
} MotionAnimIds;

extern MotionAnimIds g_motionAnimIds;
extern s32 doorSoundPos;
extern s32 gPlayerPosZ;

s32 getTurnDirection(u8 *pEm, s32 Vec_x, s32 Vec_z, s16 Add_dir);
u32 advanceAnimationFrame(u8 *entity, u32 kan, u32 seq, u32 flags);

/**
 * Shared enemy motion routine: runs the motion state machine stored at +6 of
 * the enemy work block. It picks the motion id from g_motionAnimIds (or a
 * fixed attack/step motion), advances the current animation sequence, and
 * turns toward the target position, updating the motion, status-flag and
 * counter fields of the enemy.
 */
void updateCommonMotionRoutine(u8 *pEm, s32 kan, s32 seq) {
    MotionAnimIds animIds;
    s16 turnDir;

    animIds = g_motionAnimIds;
    switch (pEm[6]) {
    case 0:
        *(s32 *)(pEm + 0x14C) = animIds.v[*(s8 *)(pEm + 0x151)] + 0x70000;
        pEm[6] = 1;
        pEm[0x1C0] &= 0xED;
        if ((*(u16 *)(pEm + 0x21C) & 0x2000) != 0) {
            *(s32 *)(pEm + 0x14C) = 0x70006;
            pEm[6] = 4;
            *(s32 *)(pEm + 0x144) = 0;
            pEm[0x1C0] |= 0x12;
            if (*(s16 *)(pEm + 0x10C) != 0 &&
                *(s16 *)(pEm + 0x10C) < *(s16 *)(pEm + 0x1C2) - 500) {
                *(s32 *)(pEm + 0x14C) = animIds.v[*(s8 *)(pEm + 0x151)] + 0x70000;
                pEm[6] = 1;
            }
            break;
        }
    case 1:
        advanceAnimationFrame(pEm, *(s32 *)(pEm + 0x180), *(s32 *)(pEm + 0x184), 0x200);
        break;
    case 2:
        turnDir = getTurnDirection(pEm, doorSoundPos, gPlayerPosZ, 1);
        *(s32 *)(pEm + 0x14C) = 0x70009;
        if (turnDir < 0) {
            *(s32 *)(pEm + 0x14C) = 0x7000B;
        }
        pEm[6] = 3;
        *(s8 *)(pEm + 0x16B) = 0;
    case 3:
        if (advanceAnimationFrame(pEm, *(s32 *)(pEm + 0x180), *(s32 *)(pEm + 0x184), 0x200) != 0 &&
            *(s8 *)(pEm + 0x16B) == 0) {
            *(s8 *)(pEm + 0x16B) = 1;
            pEm[0x14C]++;
        }
        break;
    case 4:
        pEm[6] += advanceAnimationFrame(pEm, kan, seq, 0x200);
        break;
    case 5:
        pEm[0x1C0] &= 0xED;
        if (*(u16 *)(pEm + 0x21E) >= 0x1771) {
            pEm[0x1C0] |= 0x12;
        }
        *(s32 *)(pEm + 0x14C) = 0x70006;
        break;
    case 6:
        pEm[6] += advanceAnimationFrame(pEm, kan, seq, 0x10200);
        break;
    case 7:
        pEm[6] = 0;
        *(u16 *)(pEm + 0x21C) &= 0xDFFF;
        break;
    }
}
