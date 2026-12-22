/* identical to func_8008239C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 g_svmMaxVoice;
void spuSetTransferBusy(s32 arg0);
void spuInitMalloc(s32 arg0, s32 *arg1);
void svmKeyOffVoice(s32 arg0);
void svmUpdateVoices(void);

typedef struct S_Tmp8239C {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ u16 unk_0C;
    /* 0x0E */ u16 unk_0E;
    /* 0x10 */ u8 pad10[4];
    /* 0x14 */ u16 unk_14;
    /* 0x16 */ u16 unk_16;
    /* 0x18 */ u16 unk_18;
    /* 0x1A */ u8 pad1A[2];
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ u16 unk_30;
    /* 0x32 */ u16 unk_32;
    /* 0x34 */ u16 unk_34;
    /* 0x36 */ u16 unk_36;
    /* 0x38 */ u16 unk_38;
    /* 0x3A */ u16 unk_3A;
    /* 0x3C */ s16 unk_3C;
    /* 0x3E */ u8 pad3E[2];
} S_Tmp8239C;

void SetSpuVoiceAttr(S_Tmp8239C *arg0, s32 arg1);

typedef struct S_G8239C {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ u8 unk_0A;
    /* 0x0B */ u8 pad0B;
    /* 0x0C */ s16 unk_0C;
    /* 0x0E */ u8 pad0E[2];
    /* 0x10 */ s16 unk_10;
    /* 0x12 */ s16 unk_12;
    /* 0x14 */ s16 unk_14;
    /* 0x16 */ s16 unk_16;
    /* 0x18 */ u8 pad18[5];
    /* 0x1D */ u8 unk_1D;
    /* 0x1E */ s16 unk_1E;
    /* 0x20 */ s16 unk_20;
    /* 0x22 */ s16 unk_22;
    /* 0x24 */ s16 unk_24;
    /* 0x26 */ s16 unk_26;
    /* 0x28 */ u8 pad28[2];
    /* 0x2A */ s16 unk_2A;
    /* 0x2C */ s16 unk_2C;
    /* 0x2E */ s16 unk_2E;
    /* 0x30 */ s16 unk_30;
    /* 0x32 */ s16 unk_32;
    /* 0x34 */ u8 pad34[2];
} S_G8239C;

extern s32 gSpuMallocTable;
extern s16 gSpuKeyOnMaskLo;
extern s16 gSpuKeyOnMaskHi;
extern s16 gSvmReverbMaskLo;
extern s16 gSpuReverbMaskHi;
extern S_G8239C gSvmVoice[24];
extern s32 gSpuReverbAttrScratch;
extern s32 gSpuReverbMode;
extern s16 gSpuReverbMixL;
extern s16 gSpuReverbMixR;
extern u8 g_svmVoiceRegDirty[0x18];
extern s16 g_svmAdsr2Bias;
extern s16 g_svmStereoSense;
extern s16 g_svmMaxPrograms;
extern s16 gSvmVoiceNo;
extern u8 gVabLoadState[0x10];
extern s16 g_svmVoiceRegBuf[0xC0];
extern s8 gSvmAutoKeyOffMode;
extern s16 gLoadedVabCount;
extern s16 gSvmKeyOffMaskLo;

/**
 * Initializes the SPU voice manager: clears the SREG shadow and dirty tables, clamps the voice count,
 * resets every voice's SPU attributes, clears the SVM mix globals, then updates the voices.
 */
void initSpuVoices(u8 arg0) {
    S_Tmp8239C tmp;
    u16 i;
    u32 n;

    spuSetTransferBusy(0);
    g_svmAdsr2Bias = 0;
    spuInitMalloc(0x20, &gSpuMallocTable);
    for (i = 0; i < 0xC0; i++) {
        g_svmVoiceRegBuf[i] = 0;
    }
    for (i = 0; i < 0x18; i++) {
        g_svmVoiceRegDirty[i] = 0;
    }
    gLoadedVabCount = 0;
    for (i = 0; i < 0x10; i++) {
        gVabLoadState[i] = 0;
    }
    n = arg0 & 0xFF;
    if (n >= 0x18) {
        g_svmMaxVoice = 0x18;
    } else {
        g_svmMaxVoice = n;
    }
    tmp.unk_04 = 0x60093;
    tmp.unk_14 = 0x1000;
    tmp.unk_1C = 0x1000;
    tmp.unk_3A = 0x80FF;
    tmp.unk_08 = 0;
    tmp.unk_0A = 0;
    tmp.unk_3C = 0x4000;
    i = 0;
    if (g_svmMaxVoice != 0) {
        do {
            gSvmVoice[i].unk_02 = 0x18;
            gSvmVoice[i].unk_10 = -1;
            gSvmVoice[i].unk_00 = 0xFF;
            gSvmVoice[i].unk_1D = 0;
            gSvmVoice[i].unk_04 = 0;
            gSvmVoice[i].unk_06 = 0;
            gSvmVoice[i].unk_12 = 0;
            gSvmVoice[i].unk_14 = 0;
            gSvmVoice[i].unk_16 = 0xFF;
            gSvmVoice[i].unk_08 = 0;
            gSvmVoice[i].unk_0C = 0;
            gSvmVoice[i].unk_0A = 0x40;
            gSvmVoice[i].unk_1E = 0;
            gSvmVoice[i].unk_20 = 0;
            gSvmVoice[i].unk_22 = 0;
            gSvmVoice[i].unk_24 = 0;
            gSvmVoice[i].unk_2A = 0;
            gSvmVoice[i].unk_2C = 0;
            gSvmVoice[i].unk_2E = 0;
            gSvmVoice[i].unk_30 = 0;
            gSvmVoice[i].unk_32 = 0;
            gSvmVoice[i].unk_26 = 0;
            tmp.unk_00 = 1 << i;
            SetSpuVoiceAttr(&tmp, i);
            gSvmVoiceNo = i;
            svmKeyOffVoice(1);
            i++;
        } while (i < g_svmMaxVoice);
    }
    gSpuReverbMixL = 0x3FFF;
    gSpuReverbMixR = 0x3FFF;
    gSpuKeyOnMaskLo = 0;
    gSpuKeyOnMaskHi = 0;
    gSvmKeyOffMaskLo = 0;
    gSvmReverbMaskLo = 0;
    gSpuReverbMaskHi = 0;
    gSpuReverbAttrScratch = 0;
    gSpuReverbMode = 0;
    gSvmAutoKeyOffMode = 0;
    g_svmStereoSense = 0;
    g_svmMaxPrograms = 0x80;
    svmUpdateVoices();
}
