extern u8 gPolyEff[];
void func_8008FAA8(u8 *arg0);

void func_80049644(void) {
    u32 i;
    u8 *pEff;

    i = 0x20;
    pEff = gPolyEff;
    do {
        pEff[0x0A] = 0;
        pEff[0x0B] = 0;
        pEff[0x12] = 0;
        pEff[0x13] = 0;
        *(u32 *)(pEff + 0x14) = 0x808080;
        func_8008FAA8(pEff + 0x18);
        func_8008FAA8(pEff + 0x4C);
        i--;
    } while (i != 0);
}
