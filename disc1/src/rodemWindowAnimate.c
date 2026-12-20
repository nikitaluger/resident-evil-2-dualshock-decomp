s32 drawRodemWindowFrame();
extern u8 gRodemWindowClosing[];
extern u8 *gRodemWorkBuf;

/**
 * Animates the Rodem terminal window opening or closing in 13 steps: each call draws the current
 * window rectangle and advances the step counter, returning 1 while the animation runs and 0 once it
 * has finished. gRodemWindowClosing selects the direction (0 = opening, 1 = closing).
 */
s32 rodemWindowAnimate(u32 x, u32 y, u32 w, u32 h) {
    u8 *work;

    work = gRodemWorkBuf;
    switch (gRodemWindowClosing[0]) {
    case 0:
        if (work[0x2DC] < 13) {
            drawRodemWindowFrame(x, y, x + work[0x2DC] * (w / 12), y + work[0x2DC] * (h / 12));
            work[0x2DC]++;
            return 1;
        }
        work[0x2DC] = 0;
        gRodemWindowClosing[0] = 0;
        return 0;
    case 1:
        if (work[0x2DC] >= 13) {
            work[0x2DC] = 0;
            gRodemWindowClosing[0] = 0;
            return 0;
        }
        drawRodemWindowFrame(x, y, x + w - work[0x2DC] * w / 12, y + h - work[0x2DC] * h / 12);
        work[0x2DC]++;
        return 1;
    }
}
