struct SVECTOR {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
    s16 extra;
};
extern struct SVECTOR D_80011974;
void updateMotionSequence(void *arg0, s32 arg1, s32 arg2, s32 arg3);

/**
 * Runs one step of a motion sequence: on the first call it picks a sequence index from the top bits of
 * the actor's status word, stores the resulting frame base and arms a 30-frame timer. It then advances
 * the sequence through updateMotionSequence and, when the timer runs out, switches the actor's routine
 * to 3.
 */
void updateMotionRoutine(u8 *arg0, s32 arg1, s32 arg2) {
    struct SVECTOR seqIndexData;
    u16 remainingFrames;
    u16 seqIndex;

    seqIndexData = D_80011974;
    seqIndex = *(u16 *)(arg0 + 0x154) >> 0xD;
    if (arg0[7] == 0) {
        s16 *seqIndexTable;

        arg0[7] = 1;
        seqIndexTable = (s16 *)&seqIndexData;
        *(s32 *)(arg0 + 0x14C) = seqIndexTable[seqIndex] + 0x70000;
        *(u16 *)(arg0 + 0x158) = 0x1E;
    }
    updateMotionSequence(arg0, arg1, arg2, 0x200);
    remainingFrames = *(u16 *)(arg0 + 0x158) - 1;
    *(u16 *)(arg0 + 0x158) = remainingFrames;
    if ((remainingFrames << 0x10) == 0) {
        *(s16 *)(arg0 + 6) = 3;
    }
}
