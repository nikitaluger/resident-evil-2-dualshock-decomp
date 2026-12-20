s32 readSeqDeltaTime(s32, s16);
void resetSvDamper(void);
void func_80081F0C(void);
extern s32 gSeqChannels[];

void seqHandleDamper(s16 arg0, s16 arg1, s32 arg2) {
    s32 temp_s0;

    temp_s0 = gSeqChannels[arg0] + arg1 * 0xB0;
    if (((u32)arg2 & 0xFF) < 0x40) {
        resetSvDamper();
    } else {
        func_80081F0C();
    }
    *(s32 *)(temp_s0 + 0x90) = readSeqDeltaTime(arg0, arg1);
}
