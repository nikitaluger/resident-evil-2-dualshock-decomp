/* identical to func_80076640 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern void drawTmdPolygons(s32, s32, s32, s32);
extern void sortTmdGt4Prims(s32, s32, s32, s32);
extern void ComposeMatrix(s32 *, s32 *, s32 *);
extern void setUpLighting(void *);
extern void mulMatrix(s32 *, s32 *, s32 *);
extern void ApplyMatrixSV(s32 *, s16 *, s16 *);
extern void GteSetRotMatrixWrapper(s32 *);
extern void SetLightMatrix(s32 *);
extern void setColorMatrix(s32 *);
extern void GteSetTransMatrixWrapper(s32 *);
extern void RotMatrix(s16 *, s32 *);
extern s32 g_lightMatrix[];
extern s32 g_colorMatrix[];
extern s32 g_fileModelBaseX;
extern s32 g_fileModelBaseY;
extern s32 g_fileScreenBaseZ;
extern u8 gDrawBufferId[];
extern u8 fileScreenStep;
extern s8 g_fileSelBook;
extern s16 D_800D5BD6;
extern u16 D_800D5BD8;
extern s32 gCameraMatrix[];

/**
 * Positions and draws one model on the file screen: builds its rotation and translation matrices from
 * the current screen step, applies lighting and colour, and queues the model's polygons. type selects
 * the book model versus a file icon.
 */
void setupFileScreenModel(s32 *pOm, s32 type, s32 no) {
    __typeof__(fileScreenStep) mode;
    s32 sp10[8];
    s32 sp30[8];
    s16 sp50[4];
    s16 sp58[4];
    s32 *pMtx;
    s32 *pTransMtx;
    s16 angleZ;
    s32 temp_v0;
    s32 temp_v1;
    s32 temp_v1_2;

    if (type != 0) {
        sp50[0] = 0;
        sp58[0] = 0;
        sp50[1] = 0;
        sp58[1] = 0;
        sp50[2] = 0;
        sp58[2] = 0;
        RotMatrix(sp58, sp10);
        ApplyMatrixSV(sp10, sp50, sp50);
        pOm[0xA] = (((sp50[0] + g_fileModelBaseX) - no) - 0x17);
        pOm[0xB] = ((sp50[1] + g_fileModelBaseY + (no * 0x3E)) - 0xDE);
        pOm[0xC] = (sp50[2] + g_fileScreenBaseZ + 0xE9);
    } else {
        sp58[0] = 0;
        sp58[1] = 0;
        {
            s32 t1 = g_fileSelBook * 0x555;
            s32 t2 = no * 0x555;
            angleZ = D_800D5BD8 + (t1 - t2);
        }
        sp58[2] = angleZ;
        RotMatrix(sp58, sp10);
        sp50[0] = 0x1AE;
        sp50[1] = 0;
        sp50[2] = 0;
        ApplyMatrixSV(sp10, sp50, sp50);
        pOm[0xA] = (sp50[0] + g_fileModelBaseX);
        pOm[0xB] = (sp50[1] + g_fileModelBaseY);
        pOm[0xC] = (sp50[2] + g_fileScreenBaseZ);
        do { do { mode = fileScreenStep; } while (0); } while (0);
        if (mode == 8) {
            ((u16 *)pOm)[0x33] = ((u16 *)pOm)[0x33] + 0x26;
        }
        if (fileScreenStep == 9) {
            ((u16 *)pOm)[0x33] = ((u16 *)pOm)[0x33] - 0x26;
        }
        if (fileScreenStep == 0xB) {
            pOm[0xB] = pOm[0xB] + 0x26;
        }
        if (fileScreenStep == 0xC) {
            pOm[0xB] = pOm[0xB] - 0x26;
        }
        if ((u8)fileScreenStep < 9U) {
            temp_v1 = pOm[0xA];
            if (temp_v1 >= 0) {
                temp_v0 = temp_v1 - ((D_800D5BD6 + 2) * 2);
                pOm[0xA] = temp_v0;
                if (temp_v0 <= 0) {
                    pOm[0xA] = 0;
                    goto block_14;
                }
            } else {
block_14:
                temp_v1_2 = pOm[0xA] + ((D_800D5BD6 + 2) * 2);
                pOm[0xA] = temp_v1_2;
                if (temp_v1_2 >= 0) {
                    goto block_15;
                }
            }
        } else {
block_15:
            pOm[0xA] = 0;
        }
    }
    pMtx = pOm + 5;
    RotMatrix((s16 *)(pOm + 0x19), pMtx);
    pTransMtx = pOm + 0x11;
    ComposeMatrix((s32 *)pOm[0x1C], pMtx, pTransMtx);
    setUpLighting((void *)(pOm + 0x16));
    setColorMatrix(g_colorMatrix);
    mulMatrix(g_lightMatrix, pTransMtx, sp30);
    SetLightMatrix(sp30);
    ComposeMatrix(gCameraMatrix, pTransMtx, sp30);
    GteSetRotMatrixWrapper(sp30);
    GteSetTransMatrixWrapper(sp30);
    drawTmdPolygons(pOm[1], pOm[2] + (gDrawBufferId[0] * 0x28), pOm[0x1B], 0);
    sortTmdGt4Prims(pOm[3], pOm[4] + (gDrawBufferId[0] * 0x34), pOm[0x1B], 0);
}
