/* identical to textureMoveGt4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/**
 * Scrolls the UV coordinates of a run of GT4 (four-vertex textured) polygons by mvmu and re-applies
 * the texture page and CLUT offset to each. pPoly_no points at a count followed by the indexes of the
 * polygons to touch in the packet list at pMw+0x10.
 */
void textureMoveGt4(u8 *pMw, u16 tex_page, u32 mvmu, s16 clut_plus, u8 *pPolyNo) {
    s8 du;
    s8 dv;
    u32 polyCount;
    u32 prevCount;
    u8 *pPoly;
    u8 *pPacket;

    polyCount = *pPolyNo;
    pPacket = *(u8 **)(pMw + 0x10);
    if (polyCount != 0) {
        pPolyNo++;
        polyCount--;
        do {
            pPoly = pPacket + (u32)*pPolyNo * 0x68;
            pPolyNo++;
            prevCount = polyCount;
            polyCount--;
            du = mvmu;
            dv = mvmu >> 0x10;
            *(s8 *)(pPoly + 0x0C) += du;
            *(s8 *)(pPoly + 0x0D) += dv;
            *(s8 *)(pPoly + 0x18) += du;
            *(s8 *)(pPoly + 0x19) += dv;
            *(s8 *)(pPoly + 0x24) += du;
            *(s8 *)(pPoly + 0x25) += dv;
            *(s8 *)(pPoly + 0x30) += du;
            *(s8 *)(pPoly + 0x31) += dv;
            *(u16 *)(pPoly + 0x1A) = (*(u16 *)(pPoly + 0x1A) & 0xFFE0) | (tex_page & 0x1F);
            *(u16 *)(pPoly + 0x0E) = (*(u16 *)(pPoly + 0x0E) & 0x803F) | (clut_plus << 6);
            pPoly += 0x34;
            *(s8 *)(pPoly + 0x0C) += du;
            *(s8 *)(pPoly + 0x0D) += dv;
            *(s8 *)(pPoly + 0x18) += du;
            *(s8 *)(pPoly + 0x19) += dv;
            *(s8 *)(pPoly + 0x24) += du;
            *(s8 *)(pPoly + 0x25) += dv;
            *(s8 *)(pPoly + 0x30) += du;
            *(s8 *)(pPoly + 0x31) += dv;
            *(u16 *)(pPoly + 0x1A) = (*(u16 *)(pPoly + 0x1A) & 0xFFE0) | (tex_page & 0x1F);
            *(u16 *)(pPoly + 0x0E) = (*(u16 *)(pPoly + 0x0E) & 0x803F) | (clut_plus << 6);
        } while (prevCount != 0);
    }
}
