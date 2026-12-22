void spuSetInTransfer(s32 arg0);
void SpuInitMalloc(s32 arg0, s32 *arg1);
void svmSetVoiceKeyOff(s32 arg0);
void updateSpuVoices(void);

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

void spuSetVoiceAttr(S_Tmp8239C *arg0, s32 arg1);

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

extern s32 gSpuMemListArea;
extern s16 gSvKeyOnMask0;
extern s16 gSvKeyOnMask1;
extern s16 gSvReverbMask0;
extern s16 gSvReverbMask1;
extern S_G8239C gSvmVoices[24];
extern s32 gReverbAttrMask;
extern s32 gSpuReverbMode;
extern s16 gReverbDepthLeft;
extern s16 gReverbDepthRight;
extern u8 gSvSregDirty[0x18];
extern s16 svDamper;
extern s16 svStereoMono;
extern s16 gSvMaxPrograms;
extern s16 gCurrentSvmVoice;
extern u8 gSvVabUsed[0x10];
extern s16 gSregBuffer[0xC0];
extern s8 gSvmAutoKeyOffMode;
extern s16 gSvVabCount;
extern s16 gSvKeyOffMask0;

/**
 * Initializes SPU voice state: clears SPU register buffers, clamps the requested voice count, sets
 * default per-voice attributes, and resets global SPU/reverb state.
 */
void initSpuVoices(u8 arg0) {
    S_Tmp8239C voiceAttr;
    u16 i;
    u32 numVoices;

    spuSetInTransfer(0);
    svDamper = 0;
    SpuInitMalloc(0x20, &gSpuMemListArea);
    for (i = 0; i < 0xC0; i++) {
        gSregBuffer[i] = 0;
    }
    for (i = 0; i < 0x18; i++) {
        gSvSregDirty[i] = 0;
    }
    gSvVabCount = 0;
    for (i = 0; i < 0x10; i++) {
        gSvVabUsed[i] = 0;
    }
    numVoices = arg0 & 0xFF;
    if (numVoices >= 0x18) {
        gSvMaxVoice = 0x18;
    } else {
        gSvMaxVoice = numVoices;
    }
    voiceAttr.unk_04 = 0x60093;
    voiceAttr.unk_14 = 0x1000;
    voiceAttr.unk_1C = 0x1000;
    voiceAttr.unk_3A = 0x80FF;
    voiceAttr.unk_08 = 0;
    voiceAttr.unk_0A = 0;
    voiceAttr.unk_3C = 0x4000;
    i = 0;
    if (gSvMaxVoice != 0) {
        do {
            gSvmVoices[i].unk_02 = 0x18;
            gSvmVoices[i].unk_10 = -1;
            gSvmVoices[i].unk_00 = 0xFF;
            gSvmVoices[i].unk_1D = 0;
            gSvmVoices[i].unk_04 = 0;
            gSvmVoices[i].unk_06 = 0;
            gSvmVoices[i].unk_12 = 0;
            gSvmVoices[i].unk_14 = 0;
            gSvmVoices[i].unk_16 = 0xFF;
            gSvmVoices[i].unk_08 = 0;
            gSvmVoices[i].unk_0C = 0;
            gSvmVoices[i].unk_0A = 0x40;
            gSvmVoices[i].unk_1E = 0;
            gSvmVoices[i].unk_20 = 0;
            gSvmVoices[i].unk_22 = 0;
            gSvmVoices[i].unk_24 = 0;
            gSvmVoices[i].unk_2A = 0;
            gSvmVoices[i].unk_2C = 0;
            gSvmVoices[i].unk_2E = 0;
            gSvmVoices[i].unk_30 = 0;
            gSvmVoices[i].unk_32 = 0;
            gSvmVoices[i].unk_26 = 0;
            voiceAttr.unk_00 = 1 << i;
            spuSetVoiceAttr(&voiceAttr, i);
            gCurrentSvmVoice = i;
            svmSetVoiceKeyOff(1);
            i++;
        } while (i < gSvMaxVoice);
    }
    gReverbDepthLeft = 0x3FFF;
    gReverbDepthRight = 0x3FFF;
    gSvKeyOnMask0 = 0;
    gSvKeyOnMask1 = 0;
    gSvKeyOffMask0 = 0;
    gSvReverbMask0 = 0;
    gSvReverbMask1 = 0;
    gReverbAttrMask = 0;
    gSpuReverbMode = 0;
    gSvmAutoKeyOffMode = 0;
    svStereoMono = 0;
    gSvMaxPrograms = 0x80;
    updateSpuVoices();
}
