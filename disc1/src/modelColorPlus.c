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

extern u8 gCbufId;

#define PC_SAME(x)          (-(-((u32)(x) + 0x100U) + 0x100U))
#define PC_HALF(x)          ((u32)(-(-(x) + 0x100U) + 0x100U) >> 1)
#define PC_WITH_I(x)        (-(-((x) + i) + i))
#define PC_MIX(v, c)        (((v) + (c)) >> 1)

/**
 * Applies a "plus color" to a TMD model's polygons: the first vertex color is set to plusColor1 and
 * the other vertex colors are averaged with plusColor2, for both the GT3 and GT4 primitive lists in
 * the model work area.
 */
void modelColorPlus(MODEL_WORK *pModel, u32 plusColor1, u32 plusColor2) {
    POLY_GT3 *pGt3;
    POLY_GT4 *pGt4;
    u32 i;
    u32 red1;
    u32 red1Mix;
    u32 green1;
    u32 green1Mix;
    u32 blue1;
    u32 blue1Mix;
    u32 red2;
    u32 red2Mix;
    u32 green2;
    u32 green2Mix;
    u32 blue2;
    u32 blue2Mix;
    u32 gt3Red;
    u32 gt3RedMix;
    u32 gt3Green;
    u32 gt3GreenMix;
    u32 gt3Blue;
    u32 gt3BlueMix;
    u32 gt3Left;
    u32 gt4Left;
    u32 plusRed;
    u32 plusGreen;
    u32 plusBlue;
    u32 blendGreen;
    u32 blendBlue;
    u32 green2Addend;
    u32 green2Sum;
    u32 b3Addr;

    plusColor2 = PC_SAME(plusColor2);

    i = ((TMD_MEM *)pModel->pTmd)->n_poly;
    pGt3 = (POLY_GT3 *)pModel->pPacket + gCbufId;

    if (i-- > 0) {
        do {
            do {
                gt3Left = i--;
                gt3Red = pGt3->r2;
                gt3Green = pGt3->g2;
                gt3Blue = pGt3->b2;
            } while (0);
            pGt3->r1 = plusColor1;
            pGt3->g1 = plusColor1 >> 8;
            pGt3->b1 = plusColor1 >> 16;

            do {
                gt3RedMix = PC_MIX(gt3Red, plusColor2 & 0xFF);
                do {
                    gt3GreenMix = PC_MIX(gt3Green, (plusColor2 >> 8) & 0xFF);
                    do {
                        gt3BlueMix = PC_MIX(gt3Blue, (plusColor2 >> 16) & 0xFF);
                        pModel = (MODEL_WORK *)(-(-((u32)pModel + sizeof(MODEL_WORK)) + sizeof(MODEL_WORK)));
                    } while (0);
                } while (0);
            } while (0);
            pGt3->r2 = gt3RedMix;
            pGt3->g2 = gt3GreenMix;
            pGt3->b2 = gt3BlueMix;

            pGt3 += 2;
        } while (gt3Left > 0);
    }

    i = ((TMD_MEM *)pModel->pTmd2)->n_poly;
    pGt4 = (POLY_GT4 *)pModel->pPacket2 + gCbufId;

    if (i-- > 0) {
        plusGreen = plusColor1 >> 8;
        plusBlue = plusColor1 >> 16;
        blendGreen = (plusColor2 >> 8) & 0xFF;
        blendBlue = (plusColor2 >> 16) & 0xFF;
        do {
            do {
                gt4Left = i--;
            } while (0);
            do {
                red1 = pGt4->r1;
                green1 = pGt4->g1;
                blue1 = pGt4->b1;

                red2 = pGt4->r2;
                green2 = pGt4->g2;
            } while (0);
            green2Addend = PC_WITH_I(blendGreen);
            do {
                plusRed = plusColor1 & 0xFF;
            } while (0);

            pGt4->r3 = plusColor1;
            pGt4->g3 = plusGreen;
            pGt4->b3 = plusBlue;
            do {
                plusColor2 = PC_SAME(plusColor2);
                red1Mix = PC_HALF(red1 + plusRed);
                do {
                    green1Mix = PC_HALF(green1 + (PC_WITH_I(plusGreen) & 0xFFUL));
                    do {
                        blue1Mix = PC_HALF(blue1 + (PC_WITH_I(plusBlue) & 0xFFUL));

                        do {
                            red2Mix = PC_HALF(red2 + (PC_WITH_I(plusColor2) & 0xFFUL));
                            do {
                                green2Sum = (u32)(-(-(green2 + green2Addend) + 0x100UL) + 0x100UL);
                                do {
                                    blue2 = pGt4->b2;
                                } while (0);
                                green2Mix = green2Sum >> 1;
                                plusColor1 = PC_SAME(plusColor1);
                            } while (0);
                        } while (0);
                    } while (0);
                } while (0);
            } while (0);
            do {
                pGt4->r1 = red1Mix;
                pGt4->g1 = green1Mix;
                pGt4->b1 = blue1Mix;

                pGt4->r2 = red2Mix;
                pGt4->g2 = green2Mix;
            } while (0);
            do {
                do {
                    blue2Mix = PC_HALF(blue2 + blendBlue);
                } while (0);
            } while (0);
            b3Addr = (u32)&pGt4->b3;
            *(u8 *)(-(-(b3Addr + i) + (i + (u32)&((POLY_GT4 *)0)->b3 - (u32)&((POLY_GT4 *)0)->b2))) = blue2Mix;

            pGt4 += 2;
        } while (gt4Left > 0);
    }
}
