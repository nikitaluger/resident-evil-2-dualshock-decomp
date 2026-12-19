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
s32 func_8008F7E0(s32 arg0, s32 arg1);

void func_800751A4(void) {
    register struct SPRT *sp;
    register u32 clut;
    register u32 i;

    clut = func_8008F7E0(0, 0x1E5) & 0xFFFF;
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
