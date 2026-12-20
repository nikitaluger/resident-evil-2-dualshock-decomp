/**
 * Adds a signed u/v delta to every vertex of a list of GT4 textured quads and rewrites their
 * texture-page and CLUT fields, walking the packet's polygon index list.
 */
void Texture_Move_GT4(u8 *pMw, u16 tex_page, u32 mvmu, s16 clut_plus, u8 *pPoly_no) {
    s8 du;
    s8 dv;
    u32 polyCount;
    u32 prevCount;
    u8 *gt4;
    u8 *packet;

    polyCount = *pPoly_no;
    packet = *(u8 **)(pMw + 0x10);
    if (polyCount != 0) {
        pPoly_no++;
        polyCount--;
        do {
            gt4 = packet + (u32)*pPoly_no * 0x68;
            pPoly_no++;
            prevCount = polyCount;
            polyCount--;
            du = mvmu;
            dv = mvmu >> 0x10;
            *(s8 *)(gt4 + 0x0C) += du;
            *(s8 *)(gt4 + 0x0D) += dv;
            *(s8 *)(gt4 + 0x18) += du;
            *(s8 *)(gt4 + 0x19) += dv;
            *(s8 *)(gt4 + 0x24) += du;
            *(s8 *)(gt4 + 0x25) += dv;
            *(s8 *)(gt4 + 0x30) += du;
            *(s8 *)(gt4 + 0x31) += dv;
            *(u16 *)(gt4 + 0x1A) = (*(u16 *)(gt4 + 0x1A) & 0xFFE0) | (tex_page & 0x1F);
            *(u16 *)(gt4 + 0x0E) = (*(u16 *)(gt4 + 0x0E) & 0x803F) | (clut_plus << 6);
            gt4 += 0x34;
            *(s8 *)(gt4 + 0x0C) += du;
            *(s8 *)(gt4 + 0x0D) += dv;
            *(s8 *)(gt4 + 0x18) += du;
            *(s8 *)(gt4 + 0x19) += dv;
            *(s8 *)(gt4 + 0x24) += du;
            *(s8 *)(gt4 + 0x25) += dv;
            *(s8 *)(gt4 + 0x30) += du;
            *(s8 *)(gt4 + 0x31) += dv;
            *(u16 *)(gt4 + 0x1A) = (*(u16 *)(gt4 + 0x1A) & 0xFFE0) | (tex_page & 0x1F);
            *(u16 *)(gt4 + 0x0E) = (*(u16 *)(gt4 + 0x0E) & 0x803F) | (clut_plus << 6);
        } while (prevCount != 0);
    }
}
