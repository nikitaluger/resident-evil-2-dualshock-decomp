/* identical to func_80062954 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
struct SVECTOR {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
    s16 extra;
};
extern struct SVECTOR D_80011974;
void advanceAnimationFrame(void *arg0, s32 arg1, s32 arg2, s32 arg3);

/**
 * Initializes an enemy move step from a motion table entry, advances its animation for 0x1E frames,
 * then transitions the move state to 3.
 */
void updateEnemyMoveAdvanceState(u8 *pEm, s32 kan, s32 seq) {
    struct SVECTOR motionTable;
    u16 timer;
    u16 motionIdx;

    motionTable = D_80011974;
    motionIdx = *(u16 *)(pEm + 0x154) >> 0xD;
    if (pEm[7] == 0) {
        s16 *pMotion;

        pEm[7] = 1;
        pMotion = (s16 *)&motionTable;
        *(s32 *)(pEm + 0x14C) = pMotion[motionIdx] + 0x70000;
        *(u16 *)(pEm + 0x158) = 0x1E;
    }
    advanceAnimationFrame(pEm, kan, seq, 0x200);
    timer = *(u16 *)(pEm + 0x158) - 1;
    *(u16 *)(pEm + 0x158) = timer;
    if ((timer << 0x10) == 0) {
        *(s16 *)(pEm + 6) = 3;
    }
}
