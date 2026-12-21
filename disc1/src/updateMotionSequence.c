u32 applyKanFrame(u32 arg0, u32 arg1, u32 *arg2, u32 arg3);

/* Joint-motion fields of an actor work block used here (player and enemy work
 * share this layout): the current move number, the frame within it, and the
 * current sequence frame word. */
typedef struct MotionSeqWork {
    /* 0x000 */ u8 pad00[0x14C];
    /* 0x14C */ u8 moveNo;    /* move number, indexes the motion's Seq table */
    /* 0x14D */ u8 moveCnt;   /* frame within the move */
    /* 0x14E */ u8 pad14E[0x2A];
    /* 0x178 */ u32 *pNowSeq; /* current frame word in the Seq data */
} MotionSeqWork;

/**
 * Advances the current move of a joint-animated actor by one frame: the move
 * number indexes the Seq table entry, whose low half is the move's frame count
 * and whose high half is the byte offset of its frame data. Picks the forward
 * frame, or the reversed one when the late flag's high half is set, stores it
 * as the work's current sequence frame and applies the KAN keyframe. Returns 1
 * when the move has played all its frames.
 */
u32 updateMotionSequence(MotionSeqWork *pWork, u32 kanTable, u32 seqTable, u32 lateFlg) {
    u32 *pSeqEntry;
    u32 frameCount;

    pSeqEntry = (u32 *)seqTable + pWork->moveNo;
    frameCount = *pSeqEntry & 0xFFFF;
    if ((lateFlg & 0xFFFF0000) != 0) {
        pWork->pNowSeq = pSeqEntry = (u32 *)(seqTable + (*pSeqEntry >> 16)) + (s32)(frameCount - pWork->moveCnt - 1);
    } else {
        pWork->pNowSeq = pSeqEntry = (u32 *)(seqTable + (*pSeqEntry >> 16)) + pWork->moveCnt;
    }
    return applyKanFrame(kanTable, seqTable, pSeqEntry, lateFlg);
}
