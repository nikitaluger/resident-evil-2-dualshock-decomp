extern u8 gSpuVoices[];
extern u8 D_800CBCD4[];
extern u8 D_800CBCED[];
extern u16 D_800C440C;
extern u16 D_800C440E;
extern u16 gSvCurVoice;
extern u16 D_800EAEA0;
extern u16 D_800EAEA2;

void func_80083690(s32 arg0) {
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
    ea0 = D_800EAEA0;
    ea2 = D_800EAEA2;
    *(s16 *)(D_800CBCD4 + offset) = 0;
    *(s16 *)(gSpuVoices + offset) = 0;
    D_800EAEA0 = ea0 | bit_a2;
    D_800EAEA2 = ea2 | bit_a1;
    D_800C440C &= ~D_800EAEA0;
    D_800C440E &= ~D_800EAEA2;
}
