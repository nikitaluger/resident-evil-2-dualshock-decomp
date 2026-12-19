/* identical to func_80017054 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void func_80017054(u8 *pMw, u16 tex_page, u32 mvmu, s16 clut_plus) {
    u8 *pGt3;
    u8 *pGt4;
    u32 Poly_cnt;
    u32 Prev_cnt;
    u32 Poly_n;
    u32 Prev_cnt2;

    pGt3 = *(u8 **)(pMw + 8);
    pGt4 = *(u8 **)(pMw + 0x10);
    Poly_cnt = *(s32 *)(*(u8 **)(pMw + 4) + 0x14) * 2;
    Poly_n = Poly_cnt;
    Poly_cnt--;
    if (Poly_n != 0) {
        do {
            pGt3[0x0C] += mvmu;
            pGt3[0x0D] += mvmu >> 16;
            pGt3[0x18] += mvmu;
            pGt3[0x19] += mvmu >> 16;
            pGt3[0x24] += mvmu;
            pGt3[0x25] += mvmu >> 16;
            *(u16 *)(pGt3 + 0x1A) = (*(u16 *)(pGt3 + 0x1A) & 0xFFE0) | (tex_page & 0x1F);
            *(u16 *)(pGt3 + 0x0E) = (*(u16 *)(pGt3 + 0x0E) & 0x803F) | (clut_plus << 6);
            pGt3 += 0x28;
            Prev_cnt = Poly_cnt;
            Poly_cnt--;
        } while (Prev_cnt != 0);
    }
    Poly_cnt = *(s32 *)(*(u8 **)(pMw + 0x0C) + 0x14) * 2;
    Poly_n = Poly_cnt;
    Poly_cnt--;
    if (Poly_n != 0) {
        do {
            pGt4[0x0C] += mvmu;
            pGt4[0x0D] += mvmu >> 16;
            pGt4[0x18] += mvmu;
            pGt4[0x19] += mvmu >> 16;
            pGt4[0x24] += mvmu;
            pGt4[0x25] += mvmu >> 16;
            pGt4[0x30] += mvmu;
            pGt4[0x31] += mvmu >> 16;
            *(u16 *)(pGt4 + 0x1A) = (*(u16 *)(pGt4 + 0x1A) & 0xFFE0) | (tex_page & 0x1F);
            *(u16 *)(pGt4 + 0x0E) = (*(u16 *)(pGt4 + 0x0E) & 0x803F) | (clut_plus << 6);
            pGt4 += 0x34;
            Prev_cnt2 = Poly_cnt;
            Poly_cnt--;
        } while (Prev_cnt2 != 0);
    }
}
