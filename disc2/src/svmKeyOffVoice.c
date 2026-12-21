/* identical to func_80083690 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 gSvmVoice[];
extern u8 D_800CBC8C[];
extern u8 D_800CBCA5[];
extern u16 D_800C43C4;
extern u16 D_800C43C6;
extern u16 gSvmVoiceNo;
extern u16 D_800EAE58;
extern u16 D_800EAE5A;

/**
 * Keys off the current SPU voice by clearing its voice/state fields and updating the key-off and
 * active-voice bitmasks.
 */
void svmKeyOffVoice(s32 voiceNo) {
    s32 maskLo;
    s32 maskHi;
    u16 voice;
    u32 voiceIndex;
    s32 voiceOffset;
    u16 keyOffLo;
    u16 keyOffHi;

    voiceIndex = gSvmVoiceNo;
    voice = voiceIndex;
    if (voice < 0x10U) {
        maskLo = 1 << voice;
        maskHi = 0;
    } else {
        maskLo = 0;
        maskHi = 1 << (voice - 0x10);
        voice = voiceIndex;
    }
    voiceOffset = voice * 0x36;
    *(u8 *)(D_800CBCA5 + voiceOffset) = 0;
    keyOffLo = D_800EAE58;
    keyOffHi = D_800EAE5A;
    *(s16 *)(D_800CBC8C + voiceOffset) = 0;
    *(s16 *)(gSvmVoice + voiceOffset) = 0;
    D_800EAE58 = keyOffLo | maskLo;
    D_800EAE5A = keyOffHi | maskHi;
    D_800C43C4 &= ~D_800EAE58;
    D_800C43C6 &= ~D_800EAE5A;
}
