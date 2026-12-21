extern u8 g_svmMaxVoice;
void SetSpuVoiceAttr(s32 *attr, s32 voice);
void svmKeyOffVoice(s32 keyOff);
extern char gSvmVoiceAge[];
extern char g_svmVoiceEnv[];
extern char gSvmVoiceSep[];
extern char gSvmVoiceFakeProgram[];
extern char gSvmVoiceProg[];
extern char gSvmVoiceParamArg3[];
extern s16 gSvmVoiceNo;

/* SpuVoiceAttr mask bits (Psy-Q libspu). */
#define SPU_VOICE_VOLL 0x0001
#define SPU_VOICE_VOLR 0x0002
#define SPU_VOICE_PITCH 0x0010
#define SPU_VOICE_WDSA 0x0080
#define SPU_VOICE_ADSR_ADSR1 0x20000
#define SPU_VOICE_ADSR_ADSR2 0x40000

/**
 * Silences and resets every allocated SPU voice. For each voice it reinitialises the software voice
 * record (age, envelope, sequence separator, fake program, program, tone), programs the hardware
 * voice with zero volume, unity pitch and a fixed attack/release envelope, then keys the voice off.
 * Called when all sequences are stopped or the BGM is faded out.
 */
void resetAllSpuVoices(s32 unused) {
    struct {
        s32 voice;        /* 0x00: bitmask of voices to update */
        s32 mask;         /* 0x04: attribute fields that are valid */
        s16 volumeLeft;   /* 0x08 */
        s16 volumeRight;  /* 0x0A */
        char pad0[8];     /* 0x0C: volmode left/right, 0x10: pad */
        s16 pitch;        /* 0x14 */
        char pad1[6];     /* 0x16: note, 0x18: sample note, 0x1A: pad */
        s32 addr;         /* 0x1C */
        char pad2[0x1A];  /* 0x20: loop addr .. 0x38: sustain level */
        u16 adsr1;        /* 0x3A */
        s16 adsr2;        /* 0x3C */
    } sp;
    s16 voiceIndex;
    s32 voiceOffset;

    sp.mask = SPU_VOICE_VOLL | SPU_VOICE_VOLR | SPU_VOICE_PITCH | SPU_VOICE_WDSA |
              SPU_VOICE_ADSR_ADSR1 | SPU_VOICE_ADSR_ADSR2;
    voiceIndex = 0;
    sp.pitch = 0x1000;
    sp.addr = 0x1000;
    sp.adsr1 = 0x80FF;
    sp.volumeLeft = 0;
    sp.volumeRight = 0;
    sp.adsr2 = 0x4000;
    if (g_svmMaxVoice != 0) {
        do {
            voiceOffset = voiceIndex * 0x36;
            *(s16 *)(gSvmVoiceAge + voiceOffset) = 0x18;
            *(s16 *)(g_svmVoiceEnv + voiceOffset) = 0;
            *(s16 *)(gSvmVoiceSep + voiceOffset) = 0xFF;
            *(s16 *)(gSvmVoiceFakeProgram + voiceOffset) = 0;
            *(s16 *)(gSvmVoiceProg + voiceOffset) = 0;
            *(s16 *)(gSvmVoiceParamArg3 + voiceOffset) = 0xFF;
            sp.voice = 1 << voiceIndex;
            SetSpuVoiceAttr(&sp.voice, voiceIndex);
            gSvmVoiceNo = voiceIndex;
            svmKeyOffVoice(1);
            voiceIndex++;
        } while (voiceIndex < (s32)g_svmMaxVoice);
    }
}
