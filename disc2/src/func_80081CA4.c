/* identical to func_80081CEC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern char D_800CBC8E[];
extern char D_800DCC6E[];
extern char D_800DCC70[];
extern char D_800DCC72[];
extern u8 D_800D4C38[];
extern s32 D_800EAE10[];
extern s32 *D_800D77F0;
extern s32 *D_800D7804;
extern u16 D_800D5268;
extern u8 D_800DCBEF;
extern u8 D_800DCBF4;
extern u16 D_800DCC00;
extern s16 D_800DCC02;
extern s16 D_800DCC04[];
extern s16 D_800DCC06;

void func_80081CA4(void) {
    s32 *p800D784C;
    u8 __repair_frame[8];
    s32 i;
    s32 *pMask;
    s16 *pVoiceOffset;

    i = 0;
    pVoiceOffset = &D_800DCC04[0]; { }
    *pVoiceOffset = D_800DCC02 * 8;
    D_800DCC06 = D_800DCBF4 + D_800DCBEF * 0x10;
    *(u16 *)(D_800CBC8E + D_800DCC02 * 0x36) = 0x7FFF;
    { for (; i < 16; i++) {
        *(D_800EAE10 + i) &= ~(1 << *((&D_800DCC04[0]) - 1));
    } }
    if ((s16)(D_800DCC00 & 1) > 0) {
        *(u16 *)(D_800DCC6E + D_800DCC04[0] * 2) = *(u16 *)((char *)D_800D77F0 + ((((s16)D_800DCC00 - 1) / 2) * 0x10) + 0xC);
        D_800D4C38[D_800DCC02] |= 8;
    } else {
        *(u16 *)(D_800DCC6E + D_800DCC04[0] * 2) = *(u16 *)((char *)D_800D77F0 + ((((s16)D_800DCC00 - 1) / 2) * 0x10) + 0xE);
        D_800D4C38[D_800DCC02] |= 8;
    }
    p800D784C = D_800D7804;
    *(u16 *)(D_800DCC70 + *(&D_800DCC04[0]) * 2) = *(u16 *)((char *)p800D784C + (((D_800DCBEF * 0x10) + D_800DCBF4) * 32) + 0x10);
    *(u16 *)(D_800DCC72 + *(&D_800DCC04[0]) * 2) = *(u16 *)((char *)p800D784C + (((D_800DCBEF * 0x10) + D_800DCBF4) * 32) + 0x12) + D_800D5268;
    p800D784C = D_800D7804;
    D_800D4C38[D_800DCC02] |= 0x30;
}
