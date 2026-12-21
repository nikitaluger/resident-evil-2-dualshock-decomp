extern u8 *gRodemWorkBuf;

/**
 * Builds the RODEM terminal text sprite primitives from the work buffer contents and updates the
 * cursor position and blink state.
 */
void renderRodemText(s32 Be_flg) {
    u8 *work;
    u8 *text;
    u8 *color;
    u8 *sprt;
    u8 *sprtEnd;
    u16 uv;
    u8 chColor;
    u8 cursorY;
    u8 cursorBlink;

    work = gRodemWorkBuf;
    text = work + 4;
    color = work + 0x16C;
    sprt = work + 0x34F;
    sprtEnd = work + 0x19CF;

    do {
        uv = *text++ - 0x20;
        uv = ((uv / 32) * 10 << 8) | ((uv % 32) << 3);

        *(s32 *)(sprt - 0xB) = 0xA0008;
        chColor = *color++;
        *(s32 *)(sprt - 7) = uv + ((chColor + 0x7B40) << 16);

        *(s8 *)sprt = Be_flg;
        sprt += 0x10;
    } while (sprt < sprtEnd);

    *(s16 *)(work + 0x320) = (work[0] << 3) + 0x10;
    cursorY = work[1];
    *(s16 *)(work + 0x322) = cursorY * 10 + 0x15;
    cursorBlink = work[0x2D5];
    work[0x2D5] = (cursorBlink + 1) & 0x1F;
    *(s16 *)(work + 0x32A) = work[0x2D7] + 0x7B40;
    if (Be_flg != 0) {
        work[0x32F] = work[0x2D5] & 0x10;
    } else {
        work[0x32F] = 0;
    }
    work[0x33F] = Be_flg;
}
