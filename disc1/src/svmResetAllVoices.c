void spuSetVoiceAttr(s32 *arg0, s32 arg1);
void svmSetVoiceKeyOff(s32 arg0);
extern char D_800CBCD2[];
extern char gSpuVoiceUnk6[];
extern char gSvmVoiceSeqSepNo[];
extern char gSvmVoiceToneBank[];
extern char gSvmVoiceProg[];
extern char gSvmVoiceTone[];
extern s16 gCurrentSvmVoice;
extern u8 gSvMaxVoice;

/**
 * Resets every voice: fills the per-voice 0x36-byte sound table entries with their defaults, programs
 * the SPU voice attributes with zero volume, keys each voice off and records it as the current voice.
 * Called when the sound system is reset or reinitialized.
 */
void svmResetAllVoices(s32 arg0) {
    struct {
        s32 sp10;
        s32 sp14;
        s16 sp18;
        s16 sp1A;
        char pad0[8];
        s16 sp24;
        char pad1[6];
        s32 sp2C;
        char pad2[0x1A];
        u16 sp4A;
        s16 sp4C;
    } sp;
    s16 voice;
    s32 voiceOffset;

    sp.sp14 = 0x60093;
    voice = 0;
    sp.sp24 = 0x1000;
    sp.sp2C = 0x1000;
    sp.sp4A = 0x80FF;
    sp.sp18 = 0;
    sp.sp1A = 0;
    sp.sp4C = 0x4000;
    if (gSvMaxVoice != 0) {
        do {
            voiceOffset = voice * 0x36;
            *(s16 *)(D_800CBCD2 + voiceOffset) = 0x18;
            *(s16 *)(gSpuVoiceUnk6 + voiceOffset) = 0;
            *(s16 *)(gSvmVoiceSeqSepNo + voiceOffset) = 0xFF;
            *(s16 *)(gSvmVoiceToneBank + voiceOffset) = 0;
            *(s16 *)(gSvmVoiceProg + voiceOffset) = 0;
            *(s16 *)(gSvmVoiceTone + voiceOffset) = 0xFF;
            sp.sp10 = 1 << voice;
            spuSetVoiceAttr(&sp.sp10, voice);
            gCurrentSvmVoice = voice;
            svmSetVoiceKeyOff(1);
            voice++;
        } while (voice < (s32)gSvMaxVoice);
    }
}
