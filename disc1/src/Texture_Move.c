/**
 * Walks the two primitive lists (GT3 and GT4) of a texture work area and, for every primitive, shifts
 * each vertex's u/v coordinates by the packed uvDelta, writes texPage into the texture-page field and
 * clutId into the CLUT field. Used to retarget a model's textured polygons to another page/CLUT at
 * load or palette-change time.
 */
void Texture_Move(u8 *pTexWork, u16 texPage, u32 uvDelta, s16 clutId) {
    u8 *pGt3;
    u8 *pGt4;
    u32 remaining;
    u32 prevRemaining;
    u32 polyCount;
    u32 prevRemaining2;

    pGt3 = *(u8 **)(pTexWork + 8);
    pGt4 = *(u8 **)(pTexWork + 0x10);
    remaining = *(s32 *)(*(u8 **)(pTexWork + 4) + 0x14) * 2;
    polyCount = remaining;
    remaining--;
    if (polyCount != 0) {
        do {
            pGt3[0x0C] += uvDelta;
            pGt3[0x0D] += uvDelta >> 16;
            pGt3[0x18] += uvDelta;
            pGt3[0x19] += uvDelta >> 16;
            pGt3[0x24] += uvDelta;
            pGt3[0x25] += uvDelta >> 16;
            *(u16 *)(pGt3 + 0x1A) = (*(u16 *)(pGt3 + 0x1A) & 0xFFE0) | (texPage & 0x1F);
            *(u16 *)(pGt3 + 0x0E) = (*(u16 *)(pGt3 + 0x0E) & 0x803F) | (clutId << 6);
            pGt3 += 0x28;
            prevRemaining = remaining;
            remaining--;
        } while (prevRemaining != 0);
    }
    remaining = *(s32 *)(*(u8 **)(pTexWork + 0x0C) + 0x14) * 2;
    polyCount = remaining;
    remaining--;
    if (polyCount != 0) {
        do {
            pGt4[0x0C] += uvDelta;
            pGt4[0x0D] += uvDelta >> 16;
            pGt4[0x18] += uvDelta;
            pGt4[0x19] += uvDelta >> 16;
            pGt4[0x24] += uvDelta;
            pGt4[0x25] += uvDelta >> 16;
            pGt4[0x30] += uvDelta;
            pGt4[0x31] += uvDelta >> 16;
            *(u16 *)(pGt4 + 0x1A) = (*(u16 *)(pGt4 + 0x1A) & 0xFFE0) | (texPage & 0x1F);
            *(u16 *)(pGt4 + 0x0E) = (*(u16 *)(pGt4 + 0x0E) & 0x803F) | (clutId << 6);
            pGt4 += 0x34;
            prevRemaining2 = remaining;
            remaining--;
        } while (prevRemaining2 != 0);
    }
}
