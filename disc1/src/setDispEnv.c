/**
 * Fills in a DISPENV: sets the display rectangle to (x, y, w, h), clears the screen rectangle, and
 * resets the interlace/RGB24 flags and padding. Returns the environment pointer.
 */
u8 *setDispEnv(u8 *env, s16 x, s16 y, s16 w, s32 h) {
    *(s16 *)(env + 0x0) = x;
    *(s16 *)(env + 0x2) = y;
    *(s16 *)(env + 0x4) = w;
    *(s16 *)(env + 0x8) = 0;
    *(s16 *)(env + 0xA) = 0;
    *(s16 *)(env + 0xC) = 0;
    *(s16 *)(env + 0xE) = 0;
    *(u8 *)(env + 0x11) = 0;
    *(u8 *)(env + 0x10) = 0;
    *(u8 *)(env + 0x13) = 0;
    *(u8 *)(env + 0x12) = 0;
    *(s16 *)(env + 0x6) = h;
    return env;
}
