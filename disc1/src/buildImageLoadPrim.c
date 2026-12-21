/**
 * Prepares a GPU DMA packet that copies a rectangle of pixels from main memory to VRAM: it sets the
 * tag length, the CPU-to-VRAM copy command, the source x/y and w/h, and a trailing texture-cache clear
 * command. The length is left 0 when the rectangle is too large for the 16-word packet buffer.
 */
void buildImageLoadPrim(u8 *packet, u8 *rect) {
    s32 pixelWords;
    s32 length;

    pixelWords = (*(s16 *)(rect + 4) * *(s16 *)(rect + 6) + 1) / 2;
    length = pixelWords + 4;
    if ((u32)pixelWords >= 0xD) {
        length = 0;
    }
    *(s8 *)(packet + 3) = length;
    *(s32 *)(packet + 4) = 0xA0000000;
    *(s32 *)(packet + 8) = *(s32 *)rect;
    *(s32 *)(packet + 0xC) = *(s32 *)(rect + 4);
    *(s32 *)(packet + (length *= 4)) = 0x01000000;
}
