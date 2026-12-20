extern s32 *gSeqChannels[];
void svmSetVoiceVolPan(s16 arg0, u8 arg1, u8 arg2, u16 arg3, u32 arg4);
s32 readSeqDeltaTime(s16 arg0, s16 arg1);

void seqHandlePanpot(s16 arg0, s16 arg1, s8 arg2) {
    u8 *temp_s0;
    u8 *temp_s3;
    u8 temp_v0;

    temp_s0 = (u8 *)((u32)gSeqChannels[arg0] + arg1 * 0xB0);
    temp_v0 = temp_s0[0x17];
    temp_s3 = temp_s0 + temp_v0;
    svmSetVoiceVolPan((s16)(arg0 | (arg1 << 8)), temp_s0[0x26], temp_s3[0x37], *(u16 *)(temp_s0 + temp_v0 * 2 + 0x60), (u8) arg2);
    temp_s3[0x27] = arg2;
    *(s32 *)(temp_s0 + 0x90) = readSeqDeltaTime(arg0, arg1);
}
