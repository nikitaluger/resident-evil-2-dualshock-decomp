/* identical to func_8001745C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void func_8001745C(u8 *pMw, u32 Late, u32 Ouv, u8 *pPoly_no) {
    u32 Ov;
    u32 Ovm;
    u32 Ou;
    u32 Oum;
    u32 Du;
    u32 Dv;
    u32 Poly_cnt;
    u32 Poly_n;
    u32 Prev_cnt;
    u8 *gt4;
    u8 *pPkt;

    Ov = Ouv >> 16;
    Ovm = (Ov << 12) / Late;
    Ou = Ouv & 0xFFFF;
    Oum = (Ou << 12) / Late;
    Poly_cnt = *pPoly_no++;
    pPkt = *(u8 **)(pMw + 0x10);
    Dv = Ovm >> 12;
    Dv = Ov - Dv;
    Du = Oum >> 12;
    Du = Ou - Du;
    Poly_n = Poly_cnt;
    Poly_cnt--;
    if (Poly_n != 0) {
        do {
            gt4 = pPkt + (u32)*pPoly_no * 0x68;
            pPoly_no++;
            gt4[0x0C] = ((gt4[0x0C] << 12) / Late >> 12) + Du;
            gt4[0x0D] = ((gt4[0x0D] << 12) / Late >> 12) + Dv;
            gt4[0x18] = ((gt4[0x18] << 12) / Late >> 12) + Du;
            gt4[0x19] = ((gt4[0x19] << 12) / Late >> 12) + Dv;
            gt4[0x24] = ((gt4[0x24] << 12) / Late >> 12) + Du;
            gt4[0x25] = ((gt4[0x25] << 12) / Late >> 12) + Dv;
            gt4[0x30] = ((gt4[0x30] << 12) / Late >> 12) + Du;
            gt4[0x31] = ((gt4[0x31] << 12) / Late >> 12) + Dv;
            gt4 += 0x34;
            gt4[0x0C] = ((gt4[0x0C] << 12) / Late >> 12) + Du;
            gt4[0x0D] = ((gt4[0x0D] << 12) / Late >> 12) + Dv;
            gt4[0x18] = ((gt4[0x18] << 12) / Late >> 12) + Du;
            gt4[0x19] = ((gt4[0x19] << 12) / Late >> 12) + Dv;
            gt4[0x24] = ((gt4[0x24] << 12) / Late >> 12) + Du;
            gt4[0x25] = ((gt4[0x25] << 12) / Late >> 12) + Dv;
            gt4[0x30] = ((gt4[0x30] << 12) / Late >> 12) + Du;
            gt4[0x31] = ((gt4[0x31] << 12) / Late >> 12) + Dv;
            Prev_cnt = Poly_cnt;
            Poly_cnt--;
        } while (Prev_cnt != 0);
    }
}
