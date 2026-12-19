extern u8 *gSeqChannels[];
void SsVmSetSeqVol(s32 arg0, u16 arg1, u16 arg2, s32 arg3);

void SsSeqSetVol(s16 arg0, s16 arg1, s16 arg2) {
    u8 *score;

    score = gSeqChannels[arg0];
    if (*(s32 *)(score + 0x98) != 1) {
        *(s16 *)(score + 0x58) = arg1;
        *(s16 *)(score + 0x5A) = arg2;
    } else {
        SsVmSetSeqVol(arg0, arg1, arg2, 1);
    }
}
