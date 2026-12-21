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
void initGt4Prim(u8 *arg0);
s32 getClut(s32 arg0, s32 arg1);

/* Initializes a block of status-screen SPRT sprites at 0x80199200: sets tag length to 4, sprite code 0x64, gray color, 0x50/0x96 UV, 0x30x0x30 size, and the clut from getClut(0, 0x1E5). Called by statusScreenMain. */ void initStatusSprtBlock(void) {
    register struct SPRT *sp;
    register u32 clut;
    register u32 i;

    clut = getClut(0, 0x1E5) & 0xFFFF;
    sp = (struct SPRT *)0x80199200;
    i = 0x46;
    do {
        i--;
        sp->tag[3] = 4;
        sp->code = 0x64;
        sp->r0 = 0x80;
        sp->g0 = 0x80;
        sp->b0 = 0x80;
        sp->u0 = 0x50;
        sp->v0 = 0x96;
        sp->w = 0x30;
        sp->h = 0x30;
        sp->clut = clut;
        sp++;
    } while (i != 0);
}
