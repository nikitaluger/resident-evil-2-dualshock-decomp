/* identical to func_8008FC7C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/**
 * Builds a GP0 LoadImage (A0) primitive packet, copying position/size from rect and setting the packet
 * size/terminator for the image data words. Used to transfer a rectangular image to VRAM.
 */
void buildImageLoadPrim(u8 *prim, u8 *rect) {
    s32 pixelWords;
    s32 packetWords;

    pixelWords = (*(s16 *)(rect + 4) * *(s16 *)(rect + 6) + 1) / 2;
    packetWords = pixelWords + 4;
    if ((u32)pixelWords >= 0xD) {
        packetWords = 0;
    }
    *(s8 *)(prim + 3) = packetWords;
    *(s32 *)(prim + 4) = 0xA0000000;
    *(s32 *)(prim + 8) = *(s32 *)rect;
    *(s32 *)(prim + 0xC) = *(s32 *)(rect + 4);
    *(s32 *)(prim + (packetWords *= 4)) = 0x01000000;
}
