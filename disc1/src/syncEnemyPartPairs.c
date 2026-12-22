s32 setPolyTpage();
extern u8 gEnemyPartPairIdx[];
extern u8 gEnemyPartPairs[];
typedef struct { s32 w[8]; } Words8;
typedef struct Elem {
    s32 f0; s32 f4; s32 f8; s32 fC; s32 f10; s32 f14;
    Words8 blk;
    s32 pad38[14];
    s32 f70; s32 f74;
    s32 pad78[3];
    s16 f84; s16 pad86;
    s32 pad88[3];
    s32 f94; s32 pad98[5];
} Elem;
typedef struct Sub { char pad[0xE]; s8 fE; } Sub;
typedef struct Arg {
    char pad0[0x10C];
    s16 pad10C; u16 f10E; u16 pad110;
    char pad112[0x16C - 0x112];
    Sub *p16C;
    char pad170[0x198 - 0x170];
    Elem *base;
} Arg;

/**
 * Synchronizes paired enemy model-part slots using the pair index tables, either copying or swapping
 * transform/state fields depending on the current entity flags.
 */
void syncEnemyPartPairs(Arg *arg) {
    Elem *p1; Elem *p2; s32 t; s32 i; s32 idx; s32 tmp;
    arg->p16C->fE = 0;
    *(s32 *)((char *)arg->base + 0xF74) = 0;
    if (arg->f10E & 0x800) {
        Elem *b; b = arg->base;
        *(s32 *)((char *)b + 0xF74) = 0;
        *(s32 *)((char *)b + 0x764) = 1;
        *(s32 *)((char *)b + 0x76C) = *(s32 *)((char *)b + 0xF7C);
        *(s32 *)((char *)b + 0x774) = *(s32 *)((char *)b + 0xF84);
        *(s32 *)((char *)b + 0x770) = *(s32 *)((char *)b + 0xF80);
        *(s32 *)((char *)b + 0x778) = *(s32 *)((char *)b + 0xF88);
    }
    i = 7;
    if (*(s32 *)((char *)arg + 0x10C) & 0x03000000) {
        do {
            i -= 1;
            idx = i * 2;
            p2 = &arg->base[gEnemyPartPairs[idx]];
            p1 = &arg->base[gEnemyPartPairIdx[idx]];
            p1->f8 = p2->f8;
            p1->f10 = p2->f10;
            p1->fC = p2->fC;
            p1->f14 = p2->f14;
            p2->f0 = 0;
        } while (i != 0);
        arg->f10E &= 0xFCFF;
        return;
    }
    do {
        t = i - 1;
        i = t * 2;
        p1 = &arg->base[gEnemyPartPairIdx[i]];
        p2 = &arg->base[gEnemyPartPairs[i]];
        setPolyTpage((s32)((char *)p1 + 4), 1, i);
        setPolyTpage((s32)((char *)p2 + 4), 1);
        tmp = p1->f8; p1->f8 = p2->f8; p2->f8 = tmp;
        tmp = p1->f10; p1->f10 = p2->f10; p2->f10 = tmp;
        tmp = p1->fC; p1->fC = p2->fC; p2->fC = tmp;
        tmp = p1->f14; p1->f14 = p2->f14; p2->f14 = tmp;
        p2->f74 = p1->f74;
        p2->f94 = p1->f94;
        p2->blk = p1->blk;
        i = t;
        p1->f84 = 0;
        p1->f70 = 0;
        p1->f4 |= 2;
    } while (i != 0);
}
