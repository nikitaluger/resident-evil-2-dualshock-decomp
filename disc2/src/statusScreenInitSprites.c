/* identical to func_800751EC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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
void func_8008FAA8(u8 *arg0);
s32 computeClut(s32 arg0, s32 arg1);

/* Fills the status-screen sprite table with default grey 0x30x0x30 sprites using the status CLUT */ void statusScreenInitSprites(void) {
    register struct SPRT *pSprite;
    register u32 clut;
    register u32 index;

    clut = computeClut(0, 0x1E5) & 0xFFFF;
    pSprite = (struct SPRT *)0x80199200;
    index = 0x46;
    do {
        index--;
        pSprite->tag[3] = 4;
        pSprite->code = 0x64;
        pSprite->r0 = 0x80;
        pSprite->g0 = 0x80;
        pSprite->b0 = 0x80;
        pSprite->u0 = 0x50;
        pSprite->v0 = 0x96;
        pSprite->w = 0x30;
        pSprite->h = 0x30;
        pSprite->clut = clut;
        pSprite++;
    } while (index != 0);
}
