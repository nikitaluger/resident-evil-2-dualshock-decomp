/**
 * Builds a 6-word GPU DMA packet that copies a rectangle of pixels from one place in VRAM to another:
 * tag length, texture-cache clear, the VRAM-to-VRAM copy command (0x80), the source x/y, the
 * destination x/y and the width/height. The length is left 0 when the rectangle has zero width or
 * height, so the packet is skipped.
 */
void buildMoveImagePrim(u8 *packet, u8 *rect, s32 x, s32 y) {
    s32 srcXy;
    s8 length;

    length = 5;
    if ((*(s16 *)(rect + 4) == 0) || (*(s16 *)(rect + 6) == 0)) {
        length = 0;
    }
    *(s32 *)(packet + 4) = 0x01000000;
    *(s32 *)(packet + 8) = 0x80000000;
    *(s8 *)(packet + 3) = length;
    srcXy = *(s32 *)rect;
    *(s32 *)(packet + 0x10) = (y << 0x10) | (x & 0xFFFF);
    *(s32 *)(packet + 0xC) = srcXy;
    *(s32 *)(packet + 0x14) = *(s32 *)(rect + 4);
}
