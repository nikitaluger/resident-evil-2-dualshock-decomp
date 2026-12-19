/* identical to func_800171D0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void func_800171D0(u8 *pMw, u16 tex_page, u32 mvmu, s16 clut_plus, u8 *pPoly_no) {
    u8 *gt3;
    u8 *pPkt;
    u32 Poly_cnt;
    u32 Prev_cnt;
    u32 Poly_n;

    pPkt = *(u8 **)(pMw + 8);
    Poly_cnt = *pPoly_no++;
    Poly_n = Poly_cnt;
    Poly_cnt--;
    if (Poly_n != 0) {
        do {
            gt3 = pPkt + (u32)*pPoly_no * 0x50;
            pPoly_no++;
            gt3[0x0C] += mvmu;
            gt3[0x0D] += mvmu >> 16;
            gt3[0x18] += mvmu;
            gt3[0x19] += mvmu >> 16;
            gt3[0x24] += mvmu;
            gt3[0x25] += mvmu >> 16;
            *(u16 *)(gt3 + 0x1A) = (*(u16 *)(gt3 + 0x1A) & 0xFFE0) | (tex_page & 0x1F);
            *(u16 *)(gt3 + 0x0E) = (*(u16 *)(gt3 + 0x0E) & 0x803F) | (clut_plus << 6);
            gt3 += 0x28;
            gt3[0x0C] += mvmu;
            gt3[0x0D] += mvmu >> 16;
            gt3[0x18] += mvmu;
            gt3[0x19] += mvmu >> 16;
            gt3[0x24] += mvmu;
            gt3[0x25] += mvmu >> 16;
            *(u16 *)(gt3 + 0x1A) = (*(u16 *)(gt3 + 0x1A) & 0xFFE0) | (tex_page & 0x1F);
            *(u16 *)(gt3 + 0x0E) = (*(u16 *)(gt3 + 0x0E) & 0x803F) | (clut_plus << 6);
            Prev_cnt = Poly_cnt;
            Poly_cnt--;
        } while (Prev_cnt != 0);
    }
}
