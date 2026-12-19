s32 func_8007C638(s32, s16);
void func_80081EFC(void);
void func_80081F0C(void);
extern s32 gSeqChannels[];

void seqHandleDamper(s16 arg0, s16 arg1, s32 arg2) {
    s32 temp_s0;

    temp_s0 = gSeqChannels[arg0] + arg1 * 0xB0;
    if (((u32)arg2 & 0xFF) < 0x40) {
        func_80081EFC();
    } else {
        func_80081F0C();
    }
    *(s32 *)(temp_s0 + 0x90) = func_8007C638(arg0, arg1);
}
