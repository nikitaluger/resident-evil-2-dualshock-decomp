/* identical to func_80049644 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 D_800DBB50[];
void func_8008FA60(u8 *arg0);

void func_8004961C(void) {
    u32 i;
    u8 *pEff;

    i = 0x20;
    pEff = D_800DBB50;
    do {
        pEff[0x0A] = 0;
        pEff[0x0B] = 0;
        pEff[0x12] = 0;
        pEff[0x13] = 0;
        *(u32 *)(pEff + 0x14) = 0x808080;
        func_8008FA60(pEff + 0x18);
        func_8008FA60(pEff + 0x4C);
        i--;
    } while (i != 0);
}
