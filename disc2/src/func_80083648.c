/* identical to func_80083690 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 D_800CBC88[];
extern u8 D_800CBC8C[];
extern u8 D_800CBCA5[];
extern u16 D_800C43C4;
extern u16 D_800C43C6;
extern u16 D_800DCC02;
extern u16 D_800EAE58;
extern u16 D_800EAE5A;

void func_80083648(s32 arg0) {
    s32 bit_a2;
    s32 bit_a1;
    u16 v;
    u32 voice;
    s32 offset;
    u16 ea0;
    u16 ea2;

    voice = D_800DCC02;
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
    *(u8 *)(D_800CBCA5 + offset) = 0;
    ea0 = D_800EAE58;
    ea2 = D_800EAE5A;
    *(s16 *)(D_800CBC8C + offset) = 0;
    *(s16 *)(D_800CBC88 + offset) = 0;
    D_800EAE58 = ea0 | bit_a2;
    D_800EAE5A = ea2 | bit_a1;
    D_800C43C4 &= ~D_800EAE58;
    D_800C43C6 &= ~D_800EAE5A;
}
