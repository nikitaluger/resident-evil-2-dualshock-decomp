struct POLY_EFF2 {
    u8 pad0[0x30];
    u8 Prim[4][0x34];
    u8 pad1[6];
    u8 Be_flg;
    u8 pad2[9];
    s32 Rgb0;
    s32 Rgb1;
    s32 Rgb2;
    s32 Rgb3;
    s32 Rgb4;
    s32 Rgb5;
};
struct POLY_EFF2_WORK {
    u8 Be_flg;
    u8 pad0;
    u8 R0;
    u8 R1;
    u8 Timer1;
    u8 R2;
    s16 Timer0;
    u8 pad1[4];
};
extern struct POLY_EFF2 gPolyEff2[];
extern struct POLY_EFF2_WORK gPolyEff2Work[];
void initGt4Prim(u8 *arg0);

/**
 * Initializes all 32 POLY_EFF2 effect slots and their work entries, clearing primitives/state and
 * resetting RGB and timers to defaults.
 */
void initPolyEff2(void) {
    s32 count;
    struct POLY_EFF2 *eff;
    struct POLY_EFF2_WORK *work;

    count = 32;
    eff = gPolyEff2;
    work = gPolyEff2Work;
    do {
        eff->Be_flg = 0;
        initGt4Prim(&eff->Prim[0][0]);
        initGt4Prim(&eff->Prim[1][0]);
        initGt4Prim(&eff->Prim[2][0]);
        initGt4Prim(&eff->Prim[3][0]);
        eff->Rgb0 = 0x808080;
        eff->Rgb1 = 0x808080;
        eff->Rgb2 = 0x808080;
        eff->Rgb3 = 0x808080;
        eff->Rgb4 = 0x808080;
        eff->Rgb5 = 0x808080;
        eff++;
        work->Be_flg = 0;
        work->R0 = 0;
        work->R1 = 0;
        work->R2 = 0;
        work->Timer0 = 0;
        work->Timer1 = 0;
        work++;
        count--;
    } while (count != 0);
}
