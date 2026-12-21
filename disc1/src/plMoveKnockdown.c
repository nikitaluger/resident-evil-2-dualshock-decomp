extern u8 D_800CFD46;
s32 isStruggleInputTriggered(void);
void moveByFacingXZ(void *arg0, s32 arg1);
s32 updateMotionSequence(void *arg0, s32 arg1, s32 arg2, s32 arg3);
void stageSoundEffect(s32 arg0, void *arg1);

/**
 * Handles a player knockdown movement sequence: plays impact sound, advances knockback motion while
 * decelerating, waits based on hit severity, then recovers to a standing state.
 */
void plMoveKnockdown(void *arg0) {
    u8 *pEm;
    s32 rnd;

    pEm = arg0;
    switch (*(u8 *)((s8 *)pEm + 6)) {
    case 0:
        *(s32 *)((s8 *)pEm + 0x14C) = 0x30005;
        *(u8 *)((s8 *)pEm + 6) = 1;
        *(s16 *)((s8 *)pEm + 0x144) = 0x190;
        *(s16 *)((s8 *)pEm + 0x146) = 0;
        *(s16 *)((s8 *)pEm + 0x148) = 0;
        *(u8 *)((s8 *)pEm + 0x1D3) |= 0x80;
        *(u8 *)((s8 *)pEm + 0x1C0) |= 0x12;
        stageSoundEffect(0x4020001, pEm + 0x38);
        *(s32 *)pEm &= -5;
    case 1:
        if (*(u8 *)((s8 *)pEm + 0x14D) == 5 && D_800CFD46 == 3) {
            stageSoundEffect(0x4020001, pEm + 0x38);
        }
        moveByFacingXZ(pEm, 0);
        *(u8 *)((s8 *)pEm + 6) += updateMotionSequence(pEm, *(s32 *)((s8 *)pEm + 0x188), *(s32 *)((s8 *)pEm + 0x18C), 0x400);
        if (*(u8 *)((s8 *)pEm + 0x14E) != 0) {
            *(s16 *)((s8 *)pEm + 0x144) -= 0x14;
        } else {
            *(s16 *)((s8 *)pEm + 0x144) -= 0x32;
        }
        if (*(s16 *)((s8 *)pEm + 0x144) < 0) {
            *(s16 *)((s8 *)pEm + 0x144) = 0;
        }
        break;
    case 2:
        *(s32 *)((s8 *)pEm + 0x14C) = 0x30004;
        *(u8 *)((s8 *)pEm + 6) = 3;
        *(s16 *)((s8 *)pEm + 0x158) = 0x1E;
        if (*(s16 *)((s8 *)pEm + 0x156) < 0x96) {
            *(s16 *)((s8 *)pEm + 0x158) = 0x3C;
        }
        if (*(s16 *)((s8 *)pEm + 0x156) < 0x46) {
            *(s16 *)((s8 *)pEm + 0x158) += 0x32;
        }
        if (*(s16 *)((s8 *)pEm + 0x156) < 0x1E) {
            *(s16 *)((s8 *)pEm + 0x158) += 0x32;
        }
        if (*(s16 *)((s8 *)pEm + 0x156) == 0) {
            *(s16 *)((s8 *)pEm + 0x158) += 0x64;
        }
    case 3:
        updateMotionSequence(pEm, *(s32 *)((s8 *)pEm + 0x188), *(s32 *)((s8 *)pEm + 0x18C), 0x10400);
        rnd = isStruggleInputTriggered();
        *(s16 *)((s8 *)pEm + 0x158) = *(u16 *)((s8 *)pEm + 0x158) - 1 - rnd * 3;
        if (*(s16 *)((s8 *)pEm + 0x158) < 0) {
            *(u8 *)((s8 *)pEm + 6) = 4;
        }
        break;
    case 4:
        *(s32 *)((s8 *)pEm + 0x14C) = 0x30001;
        *(u8 *)((s8 *)pEm + 6) = 5;
        *(u8 *)((s8 *)pEm + 0x1D3) = 0;
    case 5:
        if (updateMotionSequence(pEm, *(s32 *)((s8 *)pEm + 0x188), *(s32 *)((s8 *)pEm + 0x18C), 0x400) != 0) {
            *(u8 *)((s8 *)pEm + 6) = 6;
            *(s32 *)((s8 *)pEm + 0x14C) = 0x30006;
        }
        break;
    case 6:
        if (updateMotionSequence(pEm, *(s32 *)((s8 *)pEm + 0x108), *(s32 *)((s8 *)pEm + 0x17C), 0x10400) != 0) {
            *(s32 *)((s8 *)pEm + 4) = 1;
            *(u8 *)((s8 *)pEm + 0x1D3) = 0;
            *(u8 *)((s8 *)pEm + 0x1C0) &= 0xED;
        }
        break;
    }
}
