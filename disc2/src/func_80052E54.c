/* identical to func_80052E7C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 D_800CFBBA[];
extern u8 *D_800CE2DC;
extern u8 D_800D02DC[];

void func_80052E54(void) {
    s8 *pEw;
    s32 **ppEm;
    s8 *pOm;
    s8 *pOm2;

    *(u16 *)D_800CFBBA = 0xFFFF;
    for (ppEm = (s32 **)(D_800CFBBA + 0x21A); ppEm != *(s32 **)(D_800CFBBA - 0x18CE); ppEm++) {
        pEw = *(s8 **)ppEm;
        if ((*(s32 *)pEw & 1) != 0) {
            *(u16 *)(pEw + 0xA) = 0xFFFF;
        }
    }
    pOm = D_800D02DC;
    pOm2 = pOm + *(u8 *)(D_800CE2DC + 2) * 0x1F8;
    for (; pOm < pOm2; pOm += 0x1F8) {
        if ((*(s32 *)pOm & 1) != 0) {
            *(u16 *)(pOm + 0xA) = 0xFFFF;
        }
    }
}
