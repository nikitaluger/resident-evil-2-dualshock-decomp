s32 readSeqDeltaTime(s16 arg0, s16 arg1);
void func_80083E2C(s16 arg0, u8 arg1, u8 arg2, u8 arg3);
extern u8 *gSeqChannels[];

void seqHandlePitchBend(s16 arg0, s16 arg1) {
    u8 *temp_a3;
    u8 *temp_s0;

    temp_s0 = gSeqChannels[arg0] + arg1 * 0xB0;
    temp_a3 = *(u8 **)temp_s0;
    *(u8 **)temp_s0 = temp_a3 + 1;
    func_80083E2C((s16)(arg0 | (arg1 << 8)), *(u8 *)(temp_s0 + 0x26), *(u8 *)((u32) * (u8 *)(temp_s0 + 0x17) + (u32)temp_s0 + 0x37), *temp_a3);
    *(s32 *)(temp_s0 + 0x90) = readSeqDeltaTime(arg0, arg1);
}
