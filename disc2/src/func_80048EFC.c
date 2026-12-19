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
extern struct POLY_EFF2 D_800DCDE8[];
extern struct POLY_EFF2_WORK D_800C4300[];
void func_8008FA60(u8 *arg0);

void func_80048EFC(void) {
    s32 i;
    struct POLY_EFF2 *pPe;
    struct POLY_EFF2_WORK *pPew;

    i = 32;
    pPe = D_800DCDE8;
    pPew = D_800C4300;
    do {
        pPe->Be_flg = 0;
        func_8008FA60(&pPe->Prim[0][0]);
        func_8008FA60(&pPe->Prim[1][0]);
        func_8008FA60(&pPe->Prim[2][0]);
        func_8008FA60(&pPe->Prim[3][0]);
        pPe->Rgb0 = 0x808080;
        pPe->Rgb1 = 0x808080;
        pPe->Rgb2 = 0x808080;
        pPe->Rgb3 = 0x808080;
        pPe->Rgb4 = 0x808080;
        pPe->Rgb5 = 0x808080;
        pPe++;
        pPew->Be_flg = 0;
        pPew->R0 = 0;
        pPew->R1 = 0;
        pPew->R2 = 0;
        pPew->Timer0 = 0;
        pPew->Timer1 = 0;
        pPew++;
        i--;
    } while (i != 0);
}
