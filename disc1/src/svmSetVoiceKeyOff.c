extern u8 gSpuVoices[];
extern u8 D_800CBCD4[];
extern u8 D_800CBCED[];
extern u16 gSvKeyOnMask0;
extern u16 gSvKeyOnMask1;
extern u16 gSvCurVoice;
extern u16 gSvKeyOffMask0;
extern u16 gSvKeyOffMask1;

void svmSetVoiceKeyOff(s32 arg0) {
    s32 bit_a2;
    s32 bit_a1;
    u16 v;
    u32 voice;
    s32 offset;
    u16 ea0;
    u16 ea2;

    voice = gSvCurVoice;
    v = voice;
    if (v < 0x10U) {
        bit_a2 = 1 << v;
        bit_a1 = 0;
    } else {
        bit_a2 = 0;
        bit_a1 = 1 << (v - 0x10);
        v = voice;
    }
    offset = v * 0x36;
    *(u8 *)(D_800CBCED + offset) = 0;
    ea0 = gSvKeyOffMask0;
    ea2 = gSvKeyOffMask1;
    *(s16 *)(D_800CBCD4 + offset) = 0;
    *(s16 *)(gSpuVoices + offset) = 0;
    gSvKeyOffMask0 = ea0 | bit_a2;
    gSvKeyOffMask1 = ea2 | bit_a1;
    gSvKeyOnMask0 &= ~gSvKeyOffMask0;
    gSvKeyOnMask1 &= ~gSvKeyOffMask1;
}
