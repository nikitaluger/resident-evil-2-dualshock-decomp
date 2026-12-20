/**
 * Applies a texture move to a run of GT3 primitives: for each polygon index it shifts the vertex
 * coordinates of the polygon's two GT3 packets (0x28 bytes apart) by the packed move delta and
 * rewrites their texture-page and CLUT fields.
 */
void Texture_Move_GT3(u8 *pWork, u16 tex_page, u32 moveDelta, s16 clutOffset, u8 *pPolyIndex) {
    u8 *pPrim;
    u8 *pPacketBase;
    u32 remaining;
    u32 prevRemaining;
    u32 count;

    pPacketBase = *(u8 **)(pWork + 8);
    remaining = *pPolyIndex++;
    count = remaining;
    remaining--;
    if (count != 0) {
        do {
            pPrim = pPacketBase + (u32)*pPolyIndex * 0x50;
            pPolyIndex++;
            pPrim[0x0C] += moveDelta;
            pPrim[0x0D] += moveDelta >> 16;
            pPrim[0x18] += moveDelta;
            pPrim[0x19] += moveDelta >> 16;
            pPrim[0x24] += moveDelta;
            pPrim[0x25] += moveDelta >> 16;
            *(u16 *)(pPrim + 0x1A) = (*(u16 *)(pPrim + 0x1A) & 0xFFE0) | (tex_page & 0x1F);
            *(u16 *)(pPrim + 0x0E) = (*(u16 *)(pPrim + 0x0E) & 0x803F) | (clutOffset << 6);
            pPrim += 0x28;
            pPrim[0x0C] += moveDelta;
            pPrim[0x0D] += moveDelta >> 16;
            pPrim[0x18] += moveDelta;
            pPrim[0x19] += moveDelta >> 16;
            pPrim[0x24] += moveDelta;
            pPrim[0x25] += moveDelta >> 16;
            *(u16 *)(pPrim + 0x1A) = (*(u16 *)(pPrim + 0x1A) & 0xFFE0) | (tex_page & 0x1F);
            *(u16 *)(pPrim + 0x0E) = (*(u16 *)(pPrim + 0x0E) & 0x803F) | (clutOffset << 6);
            prevRemaining = remaining;
            remaining--;
        } while (prevRemaining != 0);
    }
}
