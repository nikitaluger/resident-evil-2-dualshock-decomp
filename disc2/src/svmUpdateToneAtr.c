typedef struct {
    u8 pad[0xA];
    u8 fA;
    u8 pad1[0x10 - 0xB];
    s16 f10;
    s16 f12;
    u8 pad2[0x24 - 0x14];
    u8 f24;
    u8 pad3[3];
} ToneAtr;

typedef struct {
    u8 pad[0x10];
    s16 f10;
} VoiceParams;

void svmGetToneAtr(s16 vabId, s16 program, s16 toneOfs, ToneAtr *atr);
void svmPackAdsr(VoiceParams *in, s16 *o1, s16 *o2);
void svmSetToneAtr(s16 vabId, s16 program, s16 toneOfs, ToneAtr *atr);

/**
 * Re-reads a tone's attributes from the loaded VAB, derives the packed voice
 * parameters from the tone's stored flag byte and writes the updated
 * attribute record back. Used when a sequence changes a tone's envelope.
 */
void svmUpdateToneAtr(s16 vabId, s16 program, s16 toneOfs, ToneAtr atr) {
    VoiceParams voice;
    s32 savedFlags;

    savedFlags = atr.f24;
    svmGetToneAtr(vabId, program, toneOfs, &atr);
    if ((savedFlags & 0xFF) != 0 && (u32)(savedFlags & 0xFF) < 0x40) {
        voice.f10 = 0;
    } else if ((u32)(savedFlags - 0x40) < 0x40) {
        voice.f10 = 1;
    }
    svmPackAdsr(&voice, &atr.f10, &atr.f12);
    svmSetToneAtr(vabId, program, toneOfs, &atr);
}
