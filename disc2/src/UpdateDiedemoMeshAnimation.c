/* identical to UpdateDiedemoMeshAnimation in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 gDiedemoCamera;
extern u8 gDrawBufferId[];
extern s32 g_pOt0[];
void addPrimitive(s32 *arg0, s32 *arg1);

typedef struct {
    u16 x;
    u16 y;
    u16 z;
    u16 pad;
} DiedemoVert;

typedef struct {
    u32 tag;
    u8 c0;
    u8 pad05[3];
    u32 sx0;
    u32 pad0C;
    u8 c1;
    u8 pad15[3];
    u32 sx1;
    u32 pad18;
    u8 c2;
    u8 pad1D[3];
    u32 sx2;
    u32 pad24;
    u8 c3;
    u8 pad29[3];
    u32 sx3;
    u8 pad30[4];
} DiedemoPoly;

typedef struct {
    u16 f00;
    u16 f02;
    u8 f04;
    u8 f05;
    u8 pad06[2];
    u8 bufs[2][0x3400];
    union {
        DiedemoVert pts[128][17];
        struct {
            u8 pad0[0x908];
            s16 shade[128][17];
        } sh;
    } u6808;
    u8 padAfter[0xEB54 - 0x6808 - 128 * 17 * 8];
    s16 fEB54;
} DiedemoWork;

#define BWORK (*(DiedemoWork **)((u8 *)&gDiedemoCamera + 0x208))

/**
 * Animates the death-demo background mesh by scrolling vertices, fading vertex colors, projecting
 * quads with GTE, and submitting them to the ordering table until the effect completes.
 */
void UpdateDiedemoMeshAnimation(void) {
    s16 i;
    s16 j;
    u16 temp;
    u8 temp8;
    u8 temp9;
    u8 frame;
    DiedemoPoly *pPoly0;
    DiedemoPoly *pPoly1;
    s16 diff;
    s16 shadeVal;
    s16 shadeTmp;
    DiedemoVert v[4];
    DiedemoWork *pWork;

    temp = BWORK->f02 + 1;
    BWORK->f02 = temp;
    if ((s16)temp < BWORK->fEB54) {
        return;
    }
    for (i = 0; i < 17; i++) {
        for (j = 0; j < 17; j++) {
            if (BWORK->f04 != 0) {
                BWORK->u6808.pts[j][i].y += BWORK->f04;
            }
        }
    }
    temp9 = BWORK->f05;
    temp9--;
    BWORK->f05 = temp9;
    if (temp9 == 0) {
        switch (BWORK->f04) {
            case 4:
                BWORK->f05 = 3;
                break;
            case 3:
                BWORK->f05 = 5;
                break;
            case 2:
                BWORK->f05 = 8;
                break;
            default:
                BWORK->f05 = 1;
                break;
        }
        pWork = BWORK;
        temp8 = pWork->f04;
        if (temp8 == 0) {
            temp8 = 0;
        } else {
            temp8--;
        }
        pWork->f04 = temp8;
    }
    frame = gDrawBufferId[0];
    pPoly0 = (DiedemoPoly *)BWORK->bufs[frame];
    pPoly1 = (DiedemoPoly *)BWORK->bufs[frame ^ 1];
    for (i = 0; i < 16; i++) {
        for (j = 0; j < 16; j++) {
            v[0] = *(DiedemoVert *)((u8 *)BWORK + 0x6808 + j * 136 + i * 8);
            v[1] = *(DiedemoVert *)((u8 *)BWORK + 0x6808 + j * 136 + i * 8 + 136);
            v[2] = *(DiedemoVert *)((u8 *)BWORK + j * 136 + (i << 3) + 0x6810);
            v[3] = *(DiedemoVert *)((u8 *)BWORK + j * 136 + (i << 3) + 0x6898);
            gte_ldv3(&v[0], &v[1], &v[2]);
            gte_rtpt();
            diff = BWORK->f02 - (u16)BWORK->fEB54;
            gte_stsxy3((u8 *)pPoly0 + 8, (u8 *)pPoly0 + 0x14, (u8 *)pPoly0 + 0x20);
            gte_ldv0(&v[3]);
            gte_rtps();
            gte_stsxy2((u8 *)pPoly0 + 0x2C);
            v[0].z += diff * i >> 1;
            v[1].z += diff * i >> 1;
            v[2].z += diff * (i + 1) >> 1;
            v[3].z += diff * (i + 1) >> 1;
            shadeTmp = BWORK->u6808.sh.shade[j][i];
            shadeVal = (0xFF - shadeTmp) / 28;
            shadeVal += pPoly0->c0;
            if (shadeVal >= 0xFB) {
                shadeVal = 0xFA;
            }
            pPoly0->c0 = shadeVal;
            pPoly1->c0 = shadeVal;
            shadeTmp = BWORK->u6808.sh.shade[j + 1][i];
            shadeVal = (0xFF - shadeTmp) / 28;
            shadeVal += pPoly0->c1;
            if (shadeVal >= 0xFB) {
                shadeVal = 0xFA;
            }
            pPoly0->c1 = shadeVal;
            pPoly1->c1 = shadeVal;
            shadeTmp = BWORK->u6808.sh.shade[j][i + 1];
            shadeVal = (0xFF - shadeTmp) / 28;
            shadeVal += pPoly0->c2;
            if (shadeVal >= 0xFB) {
                shadeVal = 0xFA;
            }
            pPoly0->c2 = shadeVal;
            pPoly1->c2 = shadeVal;
            shadeTmp = BWORK->u6808.sh.shade[j + 1][i + 1];
            shadeVal = (0xFF - shadeTmp) / 28;
            shadeVal += pPoly0->c3;
            if (shadeVal >= 0xFB) {
                shadeVal = 0xFA;
            }
            pPoly0->c3 = shadeVal;
            pPoly1->c3 = shadeVal;
            addPrimitive((s32 *)((u8 *)g_pOt0[0] + 0x14), (s32 *)pPoly0);
            pPoly0++;
            pPoly1++;
        }
    }
    if (BWORK->fEB54 + 0x30 < (s16)BWORK->f02) {
        temp = BWORK->f00;
        BWORK->f02 = 0;
        BWORK->f00 = temp + 1;
    }
}
