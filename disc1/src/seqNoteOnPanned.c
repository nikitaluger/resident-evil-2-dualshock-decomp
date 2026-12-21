s32 seqNoteOn(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);

/**
 * Plays a sequence note (seq_sep 0x21) with stereo pan derived from left/right volume levels: equal
 * levels center the pan, otherwise the louder side sets volume and the ratio sets pan.
 */
void seqNoteOnPanned(s16 vabId, s16 prog, u16 note, s32 unused, u16 volL, u16 volR) {
    u16 pan;
    u16 vol;
    u32 left;
    u32 right;

    left = volL & 0xFFFF;
    right = volR & 0xFFFF;
    if (left == right) {
        pan = 0x40;
        vol = volL;
    } else if (right < left) {
        vol = volL;
        pan = (s32)(right << 6) / (s32)left;
    } else {
        vol = volR;
        pan = 0x7F - ((s32)(left << 6) / (s32)right);
    }
    seqNoteOn(0x21, vabId, prog, note & 0xFFFF, vol & 0xFFFF, pan & 0xFFFF);
}
