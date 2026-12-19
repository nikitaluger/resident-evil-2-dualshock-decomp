/* identical to func_80074610 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

s32 func_8008F7E0();
extern u8 D_800AB064;
extern u8 D_800AB065;
extern char D_800AB066[];
extern char D_800AB067[];
extern s8 D_800AB070;
extern u8 D_800D5BB7;
extern s16 D_800D5BF0;
extern s16 D_800D5BF2;

void func_800745C8(s32 arg0, s32 arg1) {
    struct SPRT *sp;
    s32 clut;
    u32 i;
    s32 j;
    s32 k;
    s32 k2;
    s32 code;

    sp = (struct SPRT *)0x8019BA00;
    clut = func_8008F7E0(0, 0x1E4) & 0xFFFF;
    i = 8;
    if (arg1 != 0) {
        i = 9;
    }
    if (arg0 & 1) {
        D_800AB070 = 0;
    } else {
        D_800AB070 = 0x30;
    }
    if (arg0 & 2) {
        D_800AB064 = 0x68;
        D_800AB065 = 0x13;
    } else {
        D_800AB064 = 0xC0;
        D_800AB065 = 0x38;
    }
    do {
        i -= 1;
        k = i * 4;
        j = 2;
        do {
            sp->tag[3] = 4;
            sp->code = 0x64;
            sp->r0 = 0x80;
            sp->g0 = 0x80;
            sp->b0 = 0x80;
            sp->u0 = (&D_800AB064)[k];
            sp->v0 = (&D_800AB065)[k];
            sp->w = (s16) *(D_800AB066 + k);
            sp->h = (s16) *(D_800AB067 + k);
            sp->clut = (u16) clut;
            sp++;
            j -= 1;
        } while (j != 0);
    } while (i > 4);
    clut = func_8008F7E0(0x100, 0x1EA) & 0xFFFF;
    code = 0x64;
    do {
        i -= 1;
        k2 = i * 4;
        j = 2;
        do {
            sp->tag[3] = 4;
            sp->code = code;
            if (i == D_800D5BB7) {
                sp->r0 = 0x40;
                sp->g0 = 0x40;
            } else {
                sp->r0 = 0x80;
                sp->g0 = 0x80;
            }
            sp->b0 = 0x80;
            sp->u0 = (&D_800AB064)[k2];
            sp->v0 = (&D_800AB065)[k2];
            sp->w = (s16) *(D_800AB066 + k2);
            sp->h = (s16) *(D_800AB067 + k2);
            func_8008F7E0(0x100, 0x1EA);
            sp->clut = (u16) clut;
            sp++;
            j -= 1;
        } while (j != 0);
    } while (i != 0);
    D_800D5BF0 = 0xA2;
    D_800D5BF2 = 0x46;
    D_800D5BB7 = 3;
}
