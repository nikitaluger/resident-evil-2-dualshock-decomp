/* identical to updateMotionSequenceRoutine (matched), with its names changed by decompdecomp */
s32 updateMotionSequence(void *, s32, s32, s32);

/**
 * Runs a small state machine that plays motion sequence 0x70006 twice via updateMotionSequence, then
 * marks the work routine as complete.
 */
void updateSimpleMotionSequenceRoutine(u8 *work, s32 arg1, s32 arg2) {
    switch (work[6]) {
    case 0:
        *(s32 *)(work + 0x14C) = 0x70006;
        work[6] = 1;
        *(s32 *)(work + 0x144) = 0;
    case 1:
        work[6] += updateMotionSequence(work, arg1, arg2, 0x200);
        break;
    case 2:
        work[6] = 4;
        break;
    case 4:
        *(s32 *)(work + 0x14C) = 0x70006;
        work[6] = 5;
    case 5:
        work[6] += updateMotionSequence(work, arg1, arg2, 0x10200);
        break;
    case 6:
        *(s32 *)(work + 4) = 1;
        break;
    }
}
