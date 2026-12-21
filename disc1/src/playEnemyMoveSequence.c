s32 updateMotionSequence(void *, s32, s32, s32);

/* Starts an enemy motion sequence if not already playing, then advances it by one frame: sets the move number and flags the sequence as active. */ void playEnemyMoveSequence(void *pWork, s32 kanTable, s32 seqTable) {
    if (*(u8 *)((s8 *)pWork + 7) == 0) {
        *(u8 *)((s8 *)pWork + 7) = 1;
        *(s32 *)((s8 *)pWork + 0x14C) = 0xF0109;
    }
    if (updateMotionSequence(pWork, kanTable, seqTable, 0x10100) != 0) {
        *(s32 *)((s8 *)pWork + 4) = 1;
        *(s8 *)((s8 *)pWork + 0x22A) = 0x1E;
        *(u8 *)((s8 *)pWork + 0x1C0) &= 0xED;
    }
}
