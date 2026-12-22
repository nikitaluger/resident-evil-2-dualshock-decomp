/* identical to func_80072C1C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
struct SPRT {
    u8 tag[4];
    u8 r0;
    u8 g0;
    u8 b0;
    u8 code;
    s16 x;
    s16 y;
    u8 u0;
    u8 v0;
    u16 clut;
    s16 w;
    s16 h;
};

/**
 * Initializes 160 status-screen SPRT primitives at the fixed sprite work buffer. Sets each entry's
 * packet size, textured-sprite code, neutral grey color, and 8x9 glyph size.
 */
void initStatusScreenFontSprts(void) {
    register struct SPRT *sprt;
    register u32 count;

    sprt = (struct SPRT *)0x80199600;
    count = 160;
    do {
        count--;
        sprt->tag[3] = 4;
        sprt->code = 0x64;
        sprt->r0 = 0x80;
        sprt->g0 = 0x80;
        sprt->b0 = 0x80;
        sprt->w = 8;
        sprt->h = 9;
        sprt++;
    } while (count != 0);
}
