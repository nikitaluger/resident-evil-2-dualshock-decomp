/* identical to func_800172F8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void func_800172F8(u8 *pMw, u16 tex_page, u32 mvmu, s16 clut_plus, u8 *pPoly_no) {
    s8 Du;
    s8 Dv;
    u32 Poly_cnt;
    u32 Prev_cnt;
    u8 *pGt4;
    u8 *pPkt;

    Poly_cnt = *pPoly_no;
    pPkt = *(u8 **)(pMw + 0x10);
    if (Poly_cnt != 0) {
        pPoly_no++;
        Poly_cnt--;
        do {
            pGt4 = pPkt + (u32)*pPoly_no * 0x68;
            pPoly_no++;
            Prev_cnt = Poly_cnt;
            Poly_cnt--;
            Du = mvmu;
            Dv = mvmu >> 0x10;
            *(s8 *)(pGt4 + 0x0C) += Du;
            *(s8 *)(pGt4 + 0x0D) += Dv;
            *(s8 *)(pGt4 + 0x18) += Du;
            *(s8 *)(pGt4 + 0x19) += Dv;
            *(s8 *)(pGt4 + 0x24) += Du;
            *(s8 *)(pGt4 + 0x25) += Dv;
            *(s8 *)(pGt4 + 0x30) += Du;
            *(s8 *)(pGt4 + 0x31) += Dv;
            *(u16 *)(pGt4 + 0x1A) = (*(u16 *)(pGt4 + 0x1A) & 0xFFE0) | (tex_page & 0x1F);
            *(u16 *)(pGt4 + 0x0E) = (*(u16 *)(pGt4 + 0x0E) & 0x803F) | (clut_plus << 6);
            pGt4 += 0x34;
            *(s8 *)(pGt4 + 0x0C) += Du;
            *(s8 *)(pGt4 + 0x0D) += Dv;
            *(s8 *)(pGt4 + 0x18) += Du;
            *(s8 *)(pGt4 + 0x19) += Dv;
            *(s8 *)(pGt4 + 0x24) += Du;
            *(s8 *)(pGt4 + 0x25) += Dv;
            *(s8 *)(pGt4 + 0x30) += Du;
            *(s8 *)(pGt4 + 0x31) += Dv;
            *(u16 *)(pGt4 + 0x1A) = (*(u16 *)(pGt4 + 0x1A) & 0xFFE0) | (tex_page & 0x1F);
            *(u16 *)(pGt4 + 0x0E) = (*(u16 *)(pGt4 + 0x0E) & 0x803F) | (clut_plus << 6);
        } while (Prev_cnt != 0);
    }
}
