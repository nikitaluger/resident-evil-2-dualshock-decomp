/* identical to func_8003A6AC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
extern u8 *gMessageWork;

/* Builds message-window sprite packets from decoded character text: sets each sprite's code, colour/UV, and blink flag; then updates cursor position, blink phase, and visibility. */ void renderMessageTextSprites(s32 blink) {
    u8 *work;
    u8 *code;
    u8 *color;
    u8 *spr;
    u8 *sprEnd;
    u16 uv;
    u8 col;
    u8 cy;
    u8 cur;

    work = gMessageWork;
    code = work + 4;
    color = work + 0x16C;
    spr = work + 0x34F;
    sprEnd = work + 0x19CF;

    do {
        uv = *code++ - 0x20;
        uv = ((uv / 32) * 10 << 8) | ((uv % 32) << 3);

        *(s32 *)(spr - 0xB) = 0xA0008;
        col = *color++;
        *(s32 *)(spr - 7) = uv + ((col + 0x7B40) << 16);

        *(s8 *)spr = blink;
        spr += 0x10;
    } while (spr < sprEnd);

    *(s16 *)(work + 0x320) = (work[0] << 3) + 0x10;
    cy = work[1];
    *(s16 *)(work + 0x322) = cy * 10 + 0x15;
    cur = work[0x2D5];
    work[0x2D5] = (cur + 1) & 0x1F;
    *(s16 *)(work + 0x32A) = work[0x2D7] + 0x7B40;
    if (blink != 0) {
        work[0x32F] = work[0x2D5] & 0x10;
    } else {
        work[0x32F] = 0;
    }
    work[0x33F] = blink;
}
