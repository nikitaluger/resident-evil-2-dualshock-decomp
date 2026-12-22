/* identical to func_800919E0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* Builds the GP0 texture-window command word (0xE2) from an 8-byte rect [x1, y1, x2, y2], packing each value >>3 into its bit field. */ s32 makeTextureWindow(u8 *rect) {
    u32 packed[4];
    u32 x1;
    s32 x2;
    u32 word;
    s32 y1;
    u32 y2;

    if (rect != NULL) {
        x1 = (u8)rect[0] >> 3;
        packed[0] = x1;
        x2 = (-(s32)*(s16 *)(rect + 4) & 0xFF) >> 3;
        packed[2] = x2;
        y2 = (u8)rect[2] >> 3;
        packed[1] = y2;
        y1 = (-(s32)*(s16 *)(rect + 6) & 0xFF) >> 3;
        packed[3] = y1;
        return (y2 << 0xF) | (word = (x1 << 0xA) | 0xE2000000) | (y1 << 5) | x2;
    }
    return 0;
}
