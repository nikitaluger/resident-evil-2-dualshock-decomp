/* identical to func_80048F24 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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
extern struct POLY_EFF2 g_polyEffect[];
extern struct POLY_EFF2_WORK g_polyEffectWork[];
void initPolyGt4Packet(u8 *arg0);

/**
 * Resets all 32 polygon-effect slots and their work records: clears each slot's active flag,
 * re-initialises its four POLY_GT4 packets, sets the six colour words to mid grey and clears the work
 * routines and timers.
 */
void initPolyEff2(void) {
    s32 count;
    struct POLY_EFF2 *pEffect;
    struct POLY_EFF2_WORK *pWork;

    count = 32;
    pEffect = g_polyEffect;
    pWork = g_polyEffectWork;
    do {
        pEffect->Be_flg = 0;
        initPolyGt4Packet(&pEffect->Prim[0][0]);
        initPolyGt4Packet(&pEffect->Prim[1][0]);
        initPolyGt4Packet(&pEffect->Prim[2][0]);
        initPolyGt4Packet(&pEffect->Prim[3][0]);
        pEffect->Rgb0 = 0x808080;
        pEffect->Rgb1 = 0x808080;
        pEffect->Rgb2 = 0x808080;
        pEffect->Rgb3 = 0x808080;
        pEffect->Rgb4 = 0x808080;
        pEffect->Rgb5 = 0x808080;
        pEffect++;
        pWork->Be_flg = 0;
        pWork->R0 = 0;
        pWork->R1 = 0;
        pWork->R2 = 0;
        pWork->Timer0 = 0;
        pWork->Timer1 = 0;
        pWork++;
        count--;
    } while (count != 0);
}
