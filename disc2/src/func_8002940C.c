/* identical to func_8002940C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    u32 ver_top;
    u32 n_ver;
    u32 nor_top;
    u32 n_nor;
    u32 prim_top;
    u32 n_poly;
} TMD_MEM;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code0;
    s16 x0, y0;
    u16 u0, v0;
    u8 r1, g1, b1, code1;
    s16 x1, y1;
    u16 u1, v1;
    u8 r2, g2, b2, code2;
    s16 x2, y2;
    u16 u2, v2;
} POLY_GT3;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code0;
    s16 x0, y0;
    u16 u0, v0;
    u8 r1, g1, b1, code1;
    s16 x1, y1;
    u16 u1, v1;
    u8 r2, g2, b2, code2;
    s16 x2, y2;
    u16 u2, v2;
    u8 r3, g3, b3, code3;
    s16 x3, y3;
    u16 u3, v3;
} POLY_GT4;

typedef struct {
    u32 Attribute;
    u32 *pTmd;
    u32 *pPacket;
    u32 *pTmd2;
    u32 *pPacket2;
} MODEL_WORK;

extern u8 D_800CE598;

#define PC_SAME(x)          (-(-((u32)(x) + 0x100U) + 0x100U))
#define PC_HALF(x)          ((u32)(-(-(x) + 0x100U) + 0x100U) >> 1)
#define PC_WITH_I(x)        (-(-((x) + i) + i))
#define PC_MIX(v, c)        (((v) + (c)) >> 1)

void func_8002940C(MODEL_WORK *pMw, u32 Pluscolor_1, u32 Pluscolor_2) {
    POLY_GT3 *pGt3;
    POLY_GT4 *pGt4;
    u32 i;
    u32 red1;
    u32 red1_mix;
    u32 green1;
    u32 green1_mix;
    u32 blue1;
    u32 blue1_mix;
    u32 red2;
    u32 red2_mix;
    u32 green2;
    u32 green2_mix;
    u32 blue2;
    u32 blue2_mix;
    u32 gt3_red;
    u32 gt3_red_mix;
    u32 gt3_green;
    u32 gt3_green_mix;
    u32 gt3_blue;
    u32 gt3_blue_mix;
    u32 gt3_left;
    u32 gt4_left;
    u32 copy_red;
    u32 copy_green;
    u32 copy_blue;
    u32 mix_green;
    u32 mix_blue;
    u32 green2_addend;
    u32 green2_sum;
    u32 b3_addr;

    Pluscolor_2 = PC_SAME(Pluscolor_2);

    i = ((TMD_MEM *)pMw->pTmd)->n_poly;
    pGt3 = (POLY_GT3 *)pMw->pPacket + D_800CE598;

    if (i-- > 0) {
        do {
            do {
                gt3_left = i--;
                gt3_red = pGt3->r2;
                gt3_green = pGt3->g2;
                gt3_blue = pGt3->b2;
            } while (0);
            pGt3->r1 = Pluscolor_1;
            pGt3->g1 = Pluscolor_1 >> 8;
            pGt3->b1 = Pluscolor_1 >> 16;

            do {
                gt3_red_mix = PC_MIX(gt3_red, Pluscolor_2 & 0xFF);
                do {
                    gt3_green_mix = PC_MIX(gt3_green, (Pluscolor_2 >> 8) & 0xFF);
                    do {
                        gt3_blue_mix = PC_MIX(gt3_blue, (Pluscolor_2 >> 16) & 0xFF);
                        pMw = (MODEL_WORK *)(-(-((u32)pMw + sizeof(MODEL_WORK)) + sizeof(MODEL_WORK)));
                    } while (0);
                } while (0);
            } while (0);
            pGt3->r2 = gt3_red_mix;
            pGt3->g2 = gt3_green_mix;
            pGt3->b2 = gt3_blue_mix;

            pGt3 += 2;
        } while (gt3_left > 0);
    }

    i = ((TMD_MEM *)pMw->pTmd2)->n_poly;
    pGt4 = (POLY_GT4 *)pMw->pPacket2 + D_800CE598;

    if (i-- > 0) {
        copy_green = Pluscolor_1 >> 8;
        copy_blue = Pluscolor_1 >> 16;
        mix_green = (Pluscolor_2 >> 8) & 0xFF;
        mix_blue = (Pluscolor_2 >> 16) & 0xFF;
        do {
            do {
                gt4_left = i--;
            } while (0);
            do {
                red1 = pGt4->r1;
                green1 = pGt4->g1;
                blue1 = pGt4->b1;

                red2 = pGt4->r2;
                green2 = pGt4->g2;
            } while (0);
            green2_addend = PC_WITH_I(mix_green);
            do {
                copy_red = Pluscolor_1 & 0xFF;
            } while (0);

            pGt4->r3 = Pluscolor_1;
            pGt4->g3 = copy_green;
            pGt4->b3 = copy_blue;
            do {
                Pluscolor_2 = PC_SAME(Pluscolor_2);
                red1_mix = PC_HALF(red1 + copy_red);
                do {
                    green1_mix = PC_HALF(green1 + (PC_WITH_I(copy_green) & 0xFFUL));
                    do {
                        blue1_mix = PC_HALF(blue1 + (PC_WITH_I(copy_blue) & 0xFFUL));

                        do {
                            red2_mix = PC_HALF(red2 + (PC_WITH_I(Pluscolor_2) & 0xFFUL));
                            do {
                                green2_sum = (u32)(-(-(green2 + green2_addend) + 0x100UL) + 0x100UL);
                                do {
                                    blue2 = pGt4->b2;
                                } while (0);
                                green2_mix = green2_sum >> 1;
                                Pluscolor_1 = PC_SAME(Pluscolor_1);
                            } while (0);
                        } while (0);
                    } while (0);
                } while (0);
            } while (0);
            do {
                pGt4->r1 = red1_mix;
                pGt4->g1 = green1_mix;
                pGt4->b1 = blue1_mix;

                pGt4->r2 = red2_mix;
                pGt4->g2 = green2_mix;
            } while (0);
            do {
                do {
                    blue2_mix = PC_HALF(blue2 + mix_blue);
                } while (0);
            } while (0);
            b3_addr = (u32)&pGt4->b3;
            *(u8 *)(-(-(b3_addr + i) + (i + (u32)&((POLY_GT4 *)0)->b3 - (u32)&((POLY_GT4 *)0)->b2))) = blue2_mix;

            pGt4 += 2;
        } while (gt4_left > 0);
    }
}
