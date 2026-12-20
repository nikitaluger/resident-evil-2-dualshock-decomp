s32 updateMotionSequence(void *, s32, s32, s32);

/**
 * Advances a scripted enemy move: the first call enters the motion (state 1) and sets the
 * interpolation frame count, then every frame plays the KAN frame through updateMotionSequence and
 * turns the enemy's heading (Cdir_y) by the script's per-frame step (Sce_free0) and end-of-move step
 * (Sce_free1). Sce_flg bits choose reverse playback, interpolation off, and whether a finished move
 * repeats or a second sequence is tried.
 */
void updateScriptedMotion(void *work, s32 kanTable, s32 seqTable) {
    s32 flags;
    s32 flags80;
    s32 reverseFlag;
s32 __repair_phase_temp_a3;
    s32 motionState;

    motionState = *(u8 *)((s8 *)work + 6);
    if (motionState != 1) {
        if ((motionState < 2) && (motionState == 0)) {
            *(u8 *)((s8 *)work + 6) = 1U;
            *(s8 *)((s8 *)work + 0x14E) = 7;
            if (*(u16 *)((s8 *)work + 0x1CC) & 0x40) {
                *(s8 *)((s8 *)work + 0x14E) = 0;
            }
            goto block_5;
        }
    } else {
block_5:
        __repair_phase_temp_a3 = ((*(u16 *)((s8 *)work + 0x1CC) & 0x80) != 0) << 0x10;
        if (updateMotionSequence(work, kanTable, seqTable, __repair_phase_temp_a3 | 0x200) != 0) {
            *(u8 *)((s8 *)work + 6) = 2U;
            if (*(u16 *)((s8 *)work + 0x1CC) & 4) {
                *(u8 *)((s8 *)work + 6) = 1U;
            }
            *(u16 *)((s8 *)work + 0x76) = (u16)(*(u16 *)((s8 *)work + 0x76) + *(u16 *)((s8 *)work + 0x1D6));
        } else {
            flags = *(u16 *)((s8 *)work + 0x1CC);
            if (flags & 8) {
                flags80 = 0x80 & flags; flags = flags80;
                reverseFlag = flags != 0;
                reverseFlag <<= 0x10;
                if (updateMotionSequence(work, kanTable, seqTable, reverseFlag | 0x200) != 0) {
                    *(u8 *)((s8 *)work + 6) = 2U;
                    if (*(u16 *)((s8 *)work + 0x1CC) & 4) {
                        *(u8 *)((s8 *)work + 6) = 1U;
                    }
                    *(u16 *)((s8 *)work + 0x76) = (u16)(*(u16 *)((s8 *)work + 0x76) + *(u16 *)((s8 *)work + 0x1D6));
                }
            }
            *(u16 *)((s8 *)work + 0x76) = (u16)(*(u16 *)((s8 *)work + 0x76) + *(u16 *)((s8 *)work + 0x1D4));
        }
    }
}
