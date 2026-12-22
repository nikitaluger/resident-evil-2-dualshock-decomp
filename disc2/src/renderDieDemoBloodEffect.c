extern u8 gDrawBufferId[];
extern s32 g_pOt0;
extern s32 gSysFlag;
s16 ssVabTransCompleted(s16 arg0);
s32 soundEffect(s32 arg0, s32 arg1);
s32 cosQ12(s32 arg0);
void addPrimitive(s32 *arg0, s32 *arg1);
void setSemiTrans(void *arg0, s32 arg1);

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

extern s32 titleSpecialStartTask;
#define WP_A00 (*(WorkA00 **)((u8 *)&titleSpecialStartTask + 0x1f0))

/**
 * Draws the blood spray of the death-demo sequence: three emitter groups each walk a 16x16 grid of
 * quad corners, animate them from the work frame counter, project them through the GTE and link the
 * resulting semi-transparent polygons into the ordering table.
 */
void renderDieDemoBloodEffect(void) {
    SVecA00 v[4];
    PolyA00 *pPoly;
    u16 timeLeft;
    u16 row;
    u16 group;
    u16 col;
    s32 temp;
    s32 age;
    s32 quadY;
    s32 wobble;
    s32 rowFactor;
    s32 jNext;
    s32 cosB;

    temp = 100 - WP_A00->f06;
    timeLeft = (u16)temp;
    if (ssVabTransCompleted(0) != 0) {
        if ((s16)temp == 100) {
            soundEffect(0x04000000, 0);
        }
    }
    if ((gSysFlag & 0x800) == 0) {
        if ((s16)timeLeft < 0) {
            return;
        }
        for (group = 0; (s16)group < 3; group++) {
            pPoly = (PolyA00 *)((u8 *)WP_A00 + 0x7354 + (s16)group * 0x2800 + gDrawBufferId[0] * 0x1400);
            for (row = 0; (s16)row < 16; row++) {
                for (col = 0; (s16)col < 16; col += 2) {
                    v[0] = *(SVecA00 *)((u8 *)WP_A00 + 0x6808 + (s16)col * 136 + (s16)row * 8);
                    v[1] = *(SVecA00 *)((u8 *)WP_A00 + 0x6918 + (s16)col * 136 + (s16)row * 8);
                    v[2] = *(SVecA00 *)((u8 *)WP_A00 + 0x6810 + (s16)col * 136 + ((s16)row << 3));
                    v[3] = *(SVecA00 *)((u8 *)WP_A00 + 0x6920 + (s16)col * 136 + ((s16)row << 3));
                    jNext = (s16)row + 2;
                    switch ((s16)group) {
                    case 0:
                        if (*(s16 *)&WP_A00->f06 < 5) {
                            pPoly->c0 = (u8)(*(s16 *)&WP_A00->f06 * 40);
                            quadY = *(s16 *)&WP_A00->f06 * *(s16 *)&WP_A00->f06 * 14 + 0x168;
                        } else {
                            pPoly->c0 = 0xC8;
                            quadY = 0x258;
                        }
                        *(u16 *)&v[0].x += 0x5A;
                        *(u16 *)&v[1].x += 0x5A;
                        *(u16 *)&v[2].x += 0x5A;
                        *(u16 *)&v[3].x += 0x5A;
                        break;
                    case 1:
                        age = (s16)(WP_A00->f06 - 4);
                        if (age >= 0) {
                            if (age < 5) {
                                pPoly->c0 = (u8)(age * 40);
                                quadY = age * age * 14 + 0xC8;
                            } else {
                                pPoly->c0 = 0xC8;
                                quadY = 0x1B8;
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
                        age = (s16)(WP_A00->f06 - 9);
                        if (age >= 0) {
                            if (age < 3) {
                                pPoly->c0 = (u8)(age * 40);
                                quadY = age * age * 10 + 0xA0;
                            } else {
                                pPoly->c0 = 0xC8;
                                quadY = 0x140;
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
                        v[0].y = quadY;
                        v[1].y = quadY;
                        v[2].y = quadY;
                        v[3].y = quadY;
                        v[0].z = (s16)(v[0].z * 2);
                        v[1].z = (s16)(v[1].z * 2);
                        v[2].z = (s16)(v[2].z * 2);
                        v[3].z = (s16)(v[3].z * 2);
                        if (*(s16 *)&WP_A00->f06 >= 0x15) {
                            wobble = cosQ12(((s16)group << 16) + ((s16)col << 6)) + (cosB = cosQ12((((s16)group * 7) + (s16)col) << 8) + 0x1000);
                            wobble /= 320;
                            wobble *= (*(s16 *)&WP_A00->f06 - 20);
                            if ((((s16)col >> 1) & 3) == 1) {
                                goto rot1;
                            }
                            if ((((s16)col >> 1) & 3) >= 2) {
                                goto rot23;
                            }
                            if ((((s16)col >> 1) & 3) == 0) {
                                goto rot0;
                            }
                            goto rotEnd;
                        rot23:
                            if ((((s16)col >> 1) & 3) == 2) {
                                goto rot2;
                            }
                            if ((((s16)col >> 1) & 3) != 3) {
                                goto rotEnd;
                            }
                            rowFactor = 15;
                            goto rot0;
                        rot0:
                            rowFactor = (s16)row + 1;
                            *(u16 *)&v[0].z += (wobble * rowFactor / 40) >> 4;
                            *(u16 *)&v[1].z += (wobble * rowFactor / 40) >> 4;
                            *(u16 *)&v[2].z += (wobble * jNext / 40) >> 4;
                            *(u16 *)&v[3].z += (wobble * jNext / 40) >> 4;
                            goto rotEnd;
                        rot1:
                            rowFactor = (s16)row + 1;
                            *(u16 *)&v[0].z += (wobble * rowFactor / 40) >> 4;
                            *(u16 *)&v[1].z += (wobble * rowFactor / 40) >> 3;
                            *(u16 *)&v[2].z += (wobble * jNext / 40) >> 4;
                            *(u16 *)&v[3].z += (wobble * jNext / 40) >> 3;
                            goto rotEnd;
                        rot2:
                            rowFactor = (s16)row + 1;
                            *(u16 *)&v[0].z += (wobble * rowFactor / 40) >> 3;
                            *(u16 *)&v[1].z += (wobble * rowFactor / 40) >> 4;
                            *(u16 *)&v[2].z += (wobble * jNext / 40) >> 3;
                            *(u16 *)&v[3].z += (wobble * jNext / 40) >> 4;
                        rotEnd:
                            if ((s16)row == 15) {
                                *(u16 *)&v[2].z += wobble >> 4;
                                *(u16 *)&v[3].z += wobble >> 4;
                            }
                        }
                        gte_ldv3(&v[0], &v[1], &v[2]);
                        gte_rtpt();
                        gte_stsxy3((s32 *)((u8 *)pPoly + 8), (s32 *)((u8 *)pPoly + 0x10), (s32 *)((u8 *)pPoly + 0x18));
                        gte_ldv0(&v[3]);
                        gte_rtps();
                        if ((s16)timeLeft < 0x29) {
                            setSemiTrans(pPoly, 1);
                            pPoly->c0 = (u8)((s16)timeLeft * 6);
                            if ((s16)timeLeft < 0x14) {
                                *(u16 *)((u8 *)WP_A00 + 0xEB56) = 1;
                                *(s16 *)((u8 *)pPoly + 0x16) = 0xB5;
                                pPoly->c0 = (u8)((s16)timeLeft * 3);
                            }
                        }
                        gte_stsxy2((u8 *)pPoly + 0x20);
                        addPrimitive((s32 *)(g_pOt0 + 0x18), (s32 *)pPoly);
                    }
                    pPoly++;
                }
            }
        }
    }
    WP_A00->f06 = WP_A00->f06 + 1;
}
