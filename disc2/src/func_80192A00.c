extern u8 D_800CE598[];
extern s32 D_800CC1E0;
extern s32 D_800CFB2C;
s16 func_80085D88(s16 arg0);
s32 func_8005BA00(s32 arg0, s32 arg1);
s32 func_8008CD48(s32 arg0);
void func_8008F8D0(s32 *arg0, s32 *arg1);
void func_8008F984(void *arg0, s32 arg1);

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} SVecA00;

typedef struct {
    u32 tag;
    u8 c0;
    u8 pad05[3];
    u32 sx0;
    u32 f0C;
    u32 sx1;
    u32 f14;
    u32 sx2;
    u32 f1C;
    u32 sx3;
    u32 f24;
} PolyA00;

typedef struct {
    u8 pad0[6];
    u16 f06;
} WorkA00;

extern s32 func_801936D4;
#define WP_A00 (*(WorkA00 **)((u8 *)&func_801936D4 + 0x1f0))

void func_80192A00(void) {
    SVecA00 v[4];
    PolyA00 *pPoly;
    u16 var30;
    u16 j;
    u16 i;
    u16 t;
    s32 temp;
    s32 a0v;
    s32 s3val;
    s32 adjust;
    s32 factor;
    s32 j2;
    s32 temp2;

    temp = 100 - WP_A00->f06;
    var30 = (u16)temp;
    if (func_80085D88(0) != 0) {
        if ((s16)temp == 100) {
            func_8005BA00(0x04000000, 0);
        }
    }
    if ((D_800CFB2C & 0x800) == 0) {
        if ((s16)var30 < 0) {
            return;
        }
        for (i = 0; (s16)i < 3; i++) {
            pPoly = (PolyA00 *)((u8 *)WP_A00 + 0x7354 + (s16)i * 0x2800 + D_800CE598[0] * 0x1400);
            for (j = 0; (s16)j < 16; j++) {
                for (t = 0; (s16)t < 16; t += 2) {
                    v[0] = *(SVecA00 *)((u8 *)WP_A00 + 0x6808 + (s16)t * 136 + (s16)j * 8);
                    v[1] = *(SVecA00 *)((u8 *)WP_A00 + 0x6918 + (s16)t * 136 + (s16)j * 8);
                    v[2] = *(SVecA00 *)((u8 *)WP_A00 + 0x6810 + (s16)t * 136 + ((s16)j << 3));
                    v[3] = *(SVecA00 *)((u8 *)WP_A00 + 0x6920 + (s16)t * 136 + ((s16)j << 3));
                    j2 = (s16)j + 2;
                    switch ((s16)i) {
                    case 0:
                        if (*(s16 *)&WP_A00->f06 < 5) {
                            pPoly->c0 = (u8)(*(s16 *)&WP_A00->f06 * 40);
                            s3val = *(s16 *)&WP_A00->f06 * *(s16 *)&WP_A00->f06 * 14 + 0x168;
                        } else {
                            pPoly->c0 = 0xC8;
                            s3val = 0x258;
                        }
                        *(u16 *)&v[0].x += 0x5A;
                        *(u16 *)&v[1].x += 0x5A;
                        *(u16 *)&v[2].x += 0x5A;
                        *(u16 *)&v[3].x += 0x5A;
                        break;
                    case 1:
                        a0v = (s16)(WP_A00->f06 - 4);
                        if (a0v >= 0) {
                            if (a0v < 5) {
                                pPoly->c0 = (u8)(a0v * 40);
                                s3val = a0v * a0v * 14 + 0xC8;
                            } else {
                                pPoly->c0 = 0xC8;
                                s3val = 0x1B8;
                            }
                            *(u16 *)&v[0].x += 0x104;
                            *(u16 *)&v[1].x += 0x104;
                            *(u16 *)&v[2].x += 0x104;
                            *(u16 *)&v[3].x += 0x104;
                            *(u16 *)&v[0].z -= 0x70;
                            *(u16 *)&v[1].z -= 0x70;
                            *(u16 *)&v[2].z -= 0x70;
                            *(u16 *)&v[3].z -= 0x70;
                        }
                        break;
                    case 2:
                        a0v = (s16)(WP_A00->f06 - 9);
                        if (a0v >= 0) {
                            if (a0v < 3) {
                                pPoly->c0 = (u8)(a0v * 40);
                                s3val = a0v * a0v * 10 + 0xA0;
                            } else {
                                pPoly->c0 = 0xC8;
                                s3val = 0x140;
                            }
                            *(u16 *)&v[0].x -= 0x10E;
                            *(u16 *)&v[1].x -= 0x10E;
                            *(u16 *)&v[2].x -= 0x10E;
                            *(u16 *)&v[3].x -= 0x10E;
                            *(u16 *)&v[0].z -= 0x54;
                            *(u16 *)&v[1].z -= 0x54;
                            *(u16 *)&v[2].z -= 0x54;
                            *(u16 *)&v[3].z -= 0x54;
                        }
                        break;
                    default:
                        break;
                    }
                    if (pPoly->c0 != 0) {
                        v[0].y = s3val;
                        v[1].y = s3val;
                        v[2].y = s3val;
                        v[3].y = s3val;
                        v[0].z = (s16)(v[0].z * 2);
                        v[1].z = (s16)(v[1].z * 2);
                        v[2].z = (s16)(v[2].z * 2);
                        v[3].z = (s16)(v[3].z * 2);
                        if (*(s16 *)&WP_A00->f06 >= 0x15) {
                            adjust = func_8008CD48(((s16)i << 16) + ((s16)t << 6)) + (temp2 = func_8008CD48((((s16)i * 7) + (s16)t) << 8) + 0x1000);
                            adjust /= 320;
                            adjust *= (*(s16 *)&WP_A00->f06 - 20);
                            if ((((s16)t >> 1) & 3) == 1) {
                                goto rot1;
                            }
                            if ((((s16)t >> 1) & 3) >= 2) {
                                goto rot23;
                            }
                            if ((((s16)t >> 1) & 3) == 0) {
                                goto rot0;
                            }
                            goto rotEnd;
                        rot23:
                            if ((((s16)t >> 1) & 3) == 2) {
                                goto rot2;
                            }
                            if ((((s16)t >> 1) & 3) != 3) {
                                goto rotEnd;
                            }
                            factor = 15;
                            goto rot0;
                        rot0:
                            factor = (s16)j + 1;
                            *(u16 *)&v[0].z += (adjust * factor / 40) >> 4;
                            *(u16 *)&v[1].z += (adjust * factor / 40) >> 4;
                            *(u16 *)&v[2].z += (adjust * j2 / 40) >> 4;
                            *(u16 *)&v[3].z += (adjust * j2 / 40) >> 4;
                            goto rotEnd;
                        rot1:
                            factor = (s16)j + 1;
                            *(u16 *)&v[0].z += (adjust * factor / 40) >> 4;
                            *(u16 *)&v[1].z += (adjust * factor / 40) >> 3;
                            *(u16 *)&v[2].z += (adjust * j2 / 40) >> 4;
                            *(u16 *)&v[3].z += (adjust * j2 / 40) >> 3;
                            goto rotEnd;
                        rot2:
                            factor = (s16)j + 1;
                            *(u16 *)&v[0].z += (adjust * factor / 40) >> 3;
                            *(u16 *)&v[1].z += (adjust * factor / 40) >> 4;
                            *(u16 *)&v[2].z += (adjust * j2 / 40) >> 3;
                            *(u16 *)&v[3].z += (adjust * j2 / 40) >> 4;
                        rotEnd:
                            if ((s16)j == 15) {
                                *(u16 *)&v[2].z += adjust >> 4;
                                *(u16 *)&v[3].z += adjust >> 4;
                            }
                        }
                        gte_ldv3(&v[0], &v[1], &v[2]);
                        gte_rtpt();
                        gte_stsxy3((s32 *)((u8 *)pPoly + 8), (s32 *)((u8 *)pPoly + 0x10), (s32 *)((u8 *)pPoly + 0x18));
                        gte_ldv0(&v[3]);
                        gte_rtps();
                        if ((s16)var30 < 0x29) {
                            func_8008F984(pPoly, 1);
                            pPoly->c0 = (u8)((s16)var30 * 6);
                            if ((s16)var30 < 0x14) {
                                *(u16 *)((u8 *)WP_A00 + 0xEB56) = 1;
                                *(s16 *)((u8 *)pPoly + 0x16) = 0xB5;
                                pPoly->c0 = (u8)((s16)var30 * 3);
                            }
                        }
                        gte_stsxy2((u8 *)pPoly + 0x20);
                        func_8008F8D0((s32 *)(D_800CC1E0 + 0x18), (s32 *)pPoly);
                    }
                    pPoly++;
                }
            }
        }
    }
    WP_A00->f06 = WP_A00->f06 + 1;
}
