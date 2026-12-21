s32 updateMotionSequence(void *, s32, s32, s32);

/* Per-frame callback for an actor's motion sequence: on the first call (work[7]==0) sets the flag at +7 and writes 0x70010 to +0x14C, then advances the current motion via updateMotionSequence(work, kanTable, seqTable, 0x200) and sets the motion flag at +6 when it returns nonzero. */ void updateActorMotionSeq(void *work, s32 kanTable, s32 seqTable) {
    if (*(u8 *)((u8 *)work + 7) == 0) {
        *(u8 *)((u8 *)work + 7) = 1;
        *(s32 *)((u8 *)work + 0x14C) = 0x70010;
    }
    if (updateMotionSequence(work, kanTable, seqTable, 0x200) != 0) {
        *(s16 *)((u8 *)work + 6) = 1;
    }
}
