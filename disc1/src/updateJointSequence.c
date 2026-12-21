u32 JointMove(u32 arg0, u32 arg1, u32 *arg2, u32 arg3);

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
 * Joint-work counterpart of updateMotionSequence: advances the current move by
 * one frame by indexing the move's Seq table entry (frame count in the low half,
 * frame-data byte offset in the high half), selecting the forward or reversed
 * frame word, storing it as the work's current sequence frame and applying the
 * KAN keyframe through JointMove. Returns 1 when the move has played all frames.
 */
u32 updateJointSequence(MotionSeqWork *pWork, u32 kanTable, u32 seqTable, u32 lateFlg) {
    u32 *pSeqEntry;
    u32 frameCount;

    pSeqEntry = (u32 *)seqTable + pWork->moveNo;
    frameCount = *pSeqEntry & 0xFFFF;
    if ((lateFlg & 0xFFFF0000) != 0) {
        pWork->pNowSeq = pSeqEntry = (u32 *)(seqTable + (*pSeqEntry >> 16)) + (s32)(frameCount - pWork->moveCnt - 1);
    } else {
        pWork->pNowSeq = pSeqEntry = (u32 *)(seqTable + (*pSeqEntry >> 16)) + pWork->moveCnt;
    }
    return JointMove(kanTable, seqTable, pSeqEntry, lateFlg);
}
