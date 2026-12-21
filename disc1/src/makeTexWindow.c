/**
 * Encodes a texture-window RECT (X/Y offsets, W/H masks) as the GPU texture-window command word
 * 0xE2000000: X/Y offsets scaled by 8 go in bits 10-19, inverted W/H masks in bits 0-9. Returns 0 for
 * a NULL pointer.
 */
s32 makeTexWindow(u8 *texWindow) {
    u32 scratch[4];
    u32 offsetX;
    s32 maskX;
    u32 windowCmd;
    s32 maskY;
    u32 offsetY;

    if (texWindow != NULL) {
        offsetX = (u8)texWindow[0] >> 3;
        scratch[0] = offsetX;
        maskX = (-(s32)*(s16 *)(texWindow + 4) & 0xFF) >> 3;
        scratch[2] = maskX;
        offsetY = (u8)texWindow[2] >> 3;
        scratch[1] = offsetY;
        maskY = (-(s32)*(s16 *)(texWindow + 6) & 0xFF) >> 3;
        scratch[3] = maskY;
        return (offsetY << 0xF) | (windowCmd = (offsetX << 0xA) | 0xE2000000) | (maskY << 5) | maskX;
    }
    return 0;
}
