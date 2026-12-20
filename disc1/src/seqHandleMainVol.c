extern u8 *gSeqChannels[];
s32 readSeqDeltaTime(s16 arg0, s16 arg1);
void svmSetVoiceVolPan(s16 arg0, u8 arg1, u8 arg2, s32 arg3, s32 arg4);

void seqHandleMainVol(s16 arg0, s16 arg1, u8 arg2) {
    u8 *temp_s1;
    s32 temp_s2;
    u8 *temp_v0;

    temp_s1 = gSeqChannels[arg0] + arg1 * 0xB0;
    temp_s2 = *(u8 *)(temp_s1 + 0x17);
    temp_v0 = temp_s1 + temp_s2;
    svmSetVoiceVolPan((s16)(arg0 | (arg1 << 8)), *(u8 *)(temp_s1 + 0x26), *(u8 *)(temp_v0 + 0x37), arg2, *(u8 *)(temp_v0 + 0x27));
    *(s16 *)(temp_s1 + temp_s2 * 2 + 0x60) = arg2;
    *(s32 *)(temp_s1 + 0x90) = readSeqDeltaTime(arg0, arg1);
}
