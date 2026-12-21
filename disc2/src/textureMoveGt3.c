/* identical to textureMoveGt3 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/**
 * Moves the texture coordinates of a run of GT3 polygons: for each index in the list it adds the
 * packed UV offset to the U/V fields of both 0x28-byte halves of the 0x50-byte entry and rewrites
 * their texture-page and CLUT bits. Used when a model's textures are swapped or animated.
 */
void textureMoveGt3(u8 *work, u16 texPage, u32 uvOffset, s16 clutIndex, u8 *polyIndex) {
    u8 *poly;
    u8 *packetBase;
    u32 remaining;
    u32 prevRemaining;
    u32 polyCount;

    packetBase = *(u8 **)(work + 8);
    remaining = *polyIndex++;
    polyCount = remaining;
    remaining--;
    if (polyCount != 0) {
        do {
            poly = packetBase + (u32)*polyIndex * 0x50;
            polyIndex++;
            poly[0x0C] += uvOffset;
            poly[0x0D] += uvOffset >> 16;
            poly[0x18] += uvOffset;
            poly[0x19] += uvOffset >> 16;
            poly[0x24] += uvOffset;
            poly[0x25] += uvOffset >> 16;
            *(u16 *)(poly + 0x1A) = (*(u16 *)(poly + 0x1A) & 0xFFE0) | (texPage & 0x1F);
            *(u16 *)(poly + 0x0E) = (*(u16 *)(poly + 0x0E) & 0x803F) | (clutIndex << 6);
            poly += 0x28;
            poly[0x0C] += uvOffset;
            poly[0x0D] += uvOffset >> 16;
            poly[0x18] += uvOffset;
            poly[0x19] += uvOffset >> 16;
            poly[0x24] += uvOffset;
            poly[0x25] += uvOffset >> 16;
            *(u16 *)(poly + 0x1A) = (*(u16 *)(poly + 0x1A) & 0xFFE0) | (texPage & 0x1F);
            *(u16 *)(poly + 0x0E) = (*(u16 *)(poly + 0x0E) & 0x803F) | (clutIndex << 6);
            prevRemaining = remaining;
            remaining--;
        } while (prevRemaining != 0);
    }
}
