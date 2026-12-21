extern s32 dieDemo;
extern u8 gCbufId[];
extern s32 gOtWork;
extern s32 gSystemFlg;
s16 vabWaitTransferComplete(s16 arg0);
s32 stageSoundEffect(s32 arg0, s32 arg1);
s32 rcos(s32 arg0);
void addPrimToList(s32 *arg0, s32 *arg1);
void setPrimSemiTrans(void *arg0, s32 arg1);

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

#define WP_A00 (*(WorkA00 **)((u8 *)&dieDemo + 0x208))

/**
 * Renders the expanding/fading blood splatter polygons for the death demo, driven by the dieDemo work
 * counter.
 */
void renderDieDemoBloodEffect(void) {
    SVecA00 verts[4];
    PolyA00 *poly;
    u16 progressVal;
    u16 polyIndex;
    u16 polyGroup;
    u16 vertIndex;
    s32 progress;
    s32 age;
    s32 polySize;
    s32 radiusAdjust;
    s32 spreadFactor;
    s32 nextPolyIndex;
    s32 cos2val;

    progress = 100 - WP_A00->f06;
    progressVal = (u16)progress;
    if (vabWaitTransferComplete(0) != 0) {
        if ((s16)progress == 100) {
            stageSoundEffect(0x04000000, 0);
        }
    }
    if ((gSystemFlg & 0x800) == 0) {
        if ((s16)progressVal < 0) {
            return;
        }
        for (polyGroup = 0; (s16)polyGroup < 3; polyGroup++) {
            poly = (PolyA00 *)((u8 *)WP_A00 + 0x7354 + (s16)polyGroup * 0x2800 + gCbufId[0] * 0x1400);
            for (polyIndex = 0; (s16)polyIndex < 16; polyIndex++) {
                for (vertIndex = 0; (s16)vertIndex < 16; vertIndex += 2) {
                    verts[0] = *(SVecA00 *)((u8 *)WP_A00 + 0x6808 + (s16)vertIndex * 136 + (s16)polyIndex * 8);
                    verts[1] = *(SVecA00 *)((u8 *)WP_A00 + 0x6918 + (s16)vertIndex * 136 + (s16)polyIndex * 8);
                    verts[2] = *(SVecA00 *)((u8 *)WP_A00 + 0x6810 + (s16)vertIndex * 136 + ((s16)polyIndex << 3));
                    verts[3] = *(SVecA00 *)((u8 *)WP_A00 + 0x6920 + (s16)vertIndex * 136 + ((s16)polyIndex << 3));
                    nextPolyIndex = (s16)polyIndex + 2;
                    switch ((s16)polyGroup) {
                    case 0:
                        if (*(s16 *)&WP_A00->f06 < 5) {
                            poly->c0 = (u8)(*(s16 *)&WP_A00->f06 * 40);
                            polySize = *(s16 *)&WP_A00->f06 * *(s16 *)&WP_A00->f06 * 14 + 0x168;
                        } else {
                            poly->c0 = 0xC8;
                            polySize = 0x258;
                        }
                        *(u16 *)&verts[0].x += 0x5A;
                        *(u16 *)&verts[1].x += 0x5A;
                        *(u16 *)&verts[2].x += 0x5A;
                        *(u16 *)&verts[3].x += 0x5A;
                        break;
                    case 1:
                        age = (s16)(WP_A00->f06 - 4);
                        if (age >= 0) {
                            if (age < 5) {
                                poly->c0 = (u8)(age * 40);
                                polySize = age * age * 14 + 0xC8;
                            } else {
                                poly->c0 = 0xC8;
                                polySize = 0x1B8;
                            }
                            *(u16 *)&verts[0].x += 0x104;
                            *(u16 *)&verts[1].x += 0x104;
                            *(u16 *)&verts[2].x += 0x104;
                            *(u16 *)&verts[3].x += 0x104;
                            *(u16 *)&verts[0].z -= 0x70;
                            *(u16 *)&verts[1].z -= 0x70;
                            *(u16 *)&verts[2].z -= 0x70;
                            *(u16 *)&verts[3].z -= 0x70;
                        }
                        break;
                    case 2:
                        age = (s16)(WP_A00->f06 - 9);
                        if (age >= 0) {
                            if (age < 3) {
                                poly->c0 = (u8)(age * 40);
                                polySize = age * age * 10 + 0xA0;
                            } else {
                                poly->c0 = 0xC8;
                                polySize = 0x140;
                            }
                            *(u16 *)&verts[0].x -= 0x10E;
                            *(u16 *)&verts[1].x -= 0x10E;
                            *(u16 *)&verts[2].x -= 0x10E;
                            *(u16 *)&verts[3].x -= 0x10E;
                            *(u16 *)&verts[0].z -= 0x54;
                            *(u16 *)&verts[1].z -= 0x54;
                            *(u16 *)&verts[2].z -= 0x54;
                            *(u16 *)&verts[3].z -= 0x54;
                        }
                        break;
                    default:
                        break;
                    }
                    if (poly->c0 != 0) {
                        verts[0].y = polySize;
                        verts[1].y = polySize;
                        verts[2].y = polySize;
                        verts[3].y = polySize;
                        verts[0].z = (s16)(verts[0].z * 2);
                        verts[1].z = (s16)(verts[1].z * 2);
                        verts[2].z = (s16)(verts[2].z * 2);
                        verts[3].z = (s16)(verts[3].z * 2);
                        if (*(s16 *)&WP_A00->f06 >= 0x15) {
                            radiusAdjust = rcos(((s16)polyGroup << 16) + ((s16)vertIndex << 6)) + (cos2val = rcos((((s16)polyGroup * 7) + (s16)vertIndex) << 8) + 0x1000);
                            radiusAdjust /= 320;
                            radiusAdjust *= (*(s16 *)&WP_A00->f06 - 20);
                            if ((((s16)vertIndex >> 1) & 3) == 1) {
                                goto rot1;
                            }
                            if ((((s16)vertIndex >> 1) & 3) >= 2) {
                                goto rot23;
                            }
                            if ((((s16)vertIndex >> 1) & 3) == 0) {
                                goto rot0;
                            }
                            goto rotEnd;
                        rot23:
                            if ((((s16)vertIndex >> 1) & 3) == 2) {
                                goto rot2;
                            }
                            if ((((s16)vertIndex >> 1) & 3) != 3) {
                                goto rotEnd;
                            }
                            spreadFactor = 15;
                            goto rot0;
                        rot0:
                            spreadFactor = (s16)polyIndex + 1;
                            *(u16 *)&verts[0].z += (radiusAdjust * spreadFactor / 40) >> 4;
                            *(u16 *)&verts[1].z += (radiusAdjust * spreadFactor / 40) >> 4;
                            *(u16 *)&verts[2].z += (radiusAdjust * nextPolyIndex / 40) >> 4;
                            *(u16 *)&verts[3].z += (radiusAdjust * nextPolyIndex / 40) >> 4;
                            goto rotEnd;
                        rot1:
                            spreadFactor = (s16)polyIndex + 1;
                            *(u16 *)&verts[0].z += (radiusAdjust * spreadFactor / 40) >> 4;
                            *(u16 *)&verts[1].z += (radiusAdjust * spreadFactor / 40) >> 3;
                            *(u16 *)&verts[2].z += (radiusAdjust * nextPolyIndex / 40) >> 4;
                            *(u16 *)&verts[3].z += (radiusAdjust * nextPolyIndex / 40) >> 3;
                            goto rotEnd;
                        rot2:
                            spreadFactor = (s16)polyIndex + 1;
                            *(u16 *)&verts[0].z += (radiusAdjust * spreadFactor / 40) >> 3;
                            *(u16 *)&verts[1].z += (radiusAdjust * spreadFactor / 40) >> 4;
                            *(u16 *)&verts[2].z += (radiusAdjust * nextPolyIndex / 40) >> 3;
                            *(u16 *)&verts[3].z += (radiusAdjust * nextPolyIndex / 40) >> 4;
                        rotEnd:
                            if ((s16)polyIndex == 15) {
                                *(u16 *)&verts[2].z += radiusAdjust >> 4;
                                *(u16 *)&verts[3].z += radiusAdjust >> 4;
                            }
                        }
                        gte_ldv3(&verts[0], &verts[1], &verts[2]);
                        gte_rtpt();
                        gte_stsxy3((s32 *)((u8 *)poly + 8), (s32 *)((u8 *)poly + 0x10), (s32 *)((u8 *)poly + 0x18));
                        gte_ldv0(&verts[3]);
                        gte_rtps();
                        if ((s16)progressVal < 0x29) {
                            setPrimSemiTrans(poly, 1);
                            poly->c0 = (u8)((s16)progressVal * 6);
                            if ((s16)progressVal < 0x14) {
                                *(u16 *)((u8 *)WP_A00 + 0xEB56) = 1;
                                *(s16 *)((u8 *)poly + 0x16) = 0xB5;
                                poly->c0 = (u8)((s16)progressVal * 3);
                            }
                        }
                        gte_stsxy2((u8 *)poly + 0x20);
                        addPrimToList((s32 *)(gOtWork + 0x18), (s32 *)poly);
                    }
                    poly++;
                }
            }
        }
    }
    WP_A00->f06 = WP_A00->f06 + 1;
}
