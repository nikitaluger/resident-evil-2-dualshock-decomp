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

void func_80072BD4(void) {
    register struct SPRT *sp;
    register u32 i;

    sp = (struct SPRT *)0x80199600;
    i = 160;
    do {
        i--;
        sp->tag[3] = 4;
        sp->code = 0x64;
        sp->r0 = 0x80;
        sp->g0 = 0x80;
        sp->b0 = 0x80;
        sp->w = 8;
        sp->h = 9;
        sp++;
    } while (i != 0);
}
