/* identical to func_8007B4FC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    u8 pad[1];
    u8 f1;
    u8 pad1[0x24 - 0x2];
    u8 f24;
    u8 pad2[0x28 - 0x25];
} S784;

void svmGetToneAtr(s16, s16, s16, S784 *);
void svmSetToneAtr(s16, s16, s16, S784 *);
void spuSetReverbDisable(void);
void enableSpuReverb(void);

/* SVM tone attribute setter: saves the reverb flag byte from the tone attribute record, fetches and re-applies the attributes via svmGetToneAtr/svmSetToneAtr, then enables or disables SPU reverb based on the saved flag value. */ void setSvmToneAttrReverb(s16 prog, s16 tone, s16 toneOfs, S784 attr) {
    u8 reverbFlag;

    reverbFlag = attr.f24;
    svmGetToneAtr(prog, tone, toneOfs, &attr);
    attr.f1 = reverbFlag;
    svmSetToneAtr(prog, tone, toneOfs, &attr);
    if (reverbFlag == 0) {
        spuSetReverbDisable();
    } else if (reverbFlag == 4) {
        enableSpuReverb();
    }
}
