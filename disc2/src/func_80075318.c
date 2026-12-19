/* identical to func_80075360 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 D_800AB150[];
extern u8 D_800AB151[];
extern u8 D_800AB152[];
extern u8 D_800AB153[];
extern u8 D_800D5BA8[];

s32 func_8008F7E0(s32, s32);

typedef struct {
    u8 pad0[3];
    u8 f3;
    u8 f4;
    u8 f5;
    u8 f6;
    u8 f7;
    u8 pad8[4];
    u8 fC;
    u8 fD;
    u16 fE;
    u16 f10;
    u16 f12;
} Entry;

typedef struct {
    u8 pad0[3];
    u8 f3;
    u8 f4;
    u8 f5;
    u8 f6;
    u8 f7;
    u8 pad8[8];
} Rec;

void func_80075318(void) {
    Entry *e;
    Rec *r;
    u8 *base;
    s32 t;
    s32 i;
    s32 j;
    s32 k;
    s32 c4;
    s32 c66;
    s32 c80;

    e = (Entry *)0x80198100;
    r = (Rec *)0x80198180;
    base = D_800D5BA8;
    t = func_8008F7E0(0, 0x1E4) & 0xFFFF;
    c4 = 4;
    c66 = 0x66;
    c80 = 0x80;
    i = 8;
    do {
        i -= 4;
        for (j = 2; j != 0; j--) {
            e->f3 = c4;
            e->f7 = c66;
            e->f4 = c80;
            e->f5 = c80;
            e->f6 = c80;
            e->fC = D_800AB150[i];
            e->fD = D_800AB151[i];
            e->f10 = D_800AB152[i];
            e->f12 = D_800AB153[i];
            e->fE = t;
            e++;
        }
    } while (i != 0);
    for (k = 0x40; k != 0; k--) {
        r->f3 = 3;
        r->f7 = 0x42;
        r->f4 = 0x80;
        r->f5 = 0x80;
        r->f6 = 0x80;
        r++;
    }
    *(s16 *)(base + 0x64) = 0xA;
    *(s16 *)(base + 0x66) = 0x46;
    *(s16 *)(base + 0x3C) = 0x3A;
    *(s16 *)(base + 0x60) = 0;
    *(base + 0x63) = 0;
    *(base + 0x62) = 0;
    *(s16 *)(base + 0x3E) = 0x1D;
}
