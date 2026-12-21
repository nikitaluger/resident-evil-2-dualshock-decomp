typedef struct MotionSeqWork {
    u8 pad00[0x14C];
    u8 moveNo;    /* move number, indexes the motion's Seq table */
    u8 moveCnt;   /* frame within the move */
    u8 pad14E[0x2A];
    u32 *pNowSeq; /* current frame word in the Seq data */
} MotionSeqWork;

s32 updateJointSequence();

/**
 * Sets up a joint-animated actor move (move number, frame counter, parameter),
 * then advances the joint motion sequence by one frame. Returns 1 when the
 * move has played all its frames.
 */
s32 setMoveJointMotion(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    MotionSeqWork *pWork;

    pWork = (MotionSeqWork *)arg0;
    if (pWork->moveNo != arg1) {
        pWork->moveNo = (u8)arg1;
        pWork->moveCnt = 0;
        *(u8 *)((u8 *)arg0 + 0x14E) = (u8)arg2;
    }
    return updateJointSequence(arg0, *(s32 *)((u8 *)arg0 + 0x108), *(s32 *)((u8 *)arg0 + 0x17C), (0x1000U / (u32)(arg2 + 1)) | (arg3 << 0x10)) != 0;
}
