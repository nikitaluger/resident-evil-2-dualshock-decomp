extern void sortTmdGt3(s32, s32, s32, s32);
extern void drawTmdMeshGt4(s32, s32, s32, s32);
extern void CompM(s32 *, s32 *, s32 *);
extern void Gte_light(void *);
extern void MulMatrix0(s32 *, s32 *, s32 *);
extern void ApplyMatrix(s32 *, s16 *, s16 *);
extern void SetRotMatrix(s32 *);
extern void SetLightMatrix(s32 *);
extern void SetColorMatrix(s32 *);
extern void SetTransMatrix(s32 *);
extern void RotMatrix(s16 *, s32 *);
extern s32 gLightMatrix[];
extern s32 gColorMatrix[];
extern s32 gFileModelOffsetX;
extern s32 gFileModelOffsetY;
extern s32 gFileModelOffsetZ;
extern u8 gCbufId[];
extern u8 gStatus_Sub_rtn1;
extern s8 gStatusSelBook;
extern s16 D_800D5C1E;
extern u16 D_800D5C20;
extern s32 GsWSMATRIX[];

/**
 * Positions, lights and draws one model on the file screen: builds the model's rotation from its
 * angles, applies the mode-dependent offsets and X clamp, composes the world/light/colour matrices and
 * sets the GTE transform, then submits the TMD's GT3 and GT4 packets. type 0 draws a book cover fanned
 * out by no; type 1 draws the file card in slot no.
 */
void drawFileModel(s32 *pOm, s32 type, s32 no) {
    __typeof__(gStatus_Sub_rtn1) mode;
    s32 matRot[8];
    s32 matDraw[8];
    s16 vecPos[4];
    s16 vecRot[4];
    s32 *pMatRot;
    s32 *pMatWorld;
    s16 rotZ;
    s32 newX;
    s32 posX;
    s32 newX2;

    if (type != 0) {
        vecPos[0] = 0;
        vecRot[0] = 0;
        vecPos[1] = 0;
        vecRot[1] = 0;
        vecPos[2] = 0;
        vecRot[2] = 0;
        RotMatrix(vecRot, matRot);
        ApplyMatrix(matRot, vecPos, vecPos);
        pOm[0xA] = (((vecPos[0] + gFileModelOffsetX) - no) - 0x17);
        pOm[0xB] = ((vecPos[1] + gFileModelOffsetY + (no * 0x3E)) - 0xDE);
        pOm[0xC] = (vecPos[2] + gFileModelOffsetZ + 0xE9);
    } else {
        vecRot[0] = 0;
        vecRot[1] = 0;
        {
            s32 t1 = gStatusSelBook * 0x555;
            s32 t2 = no * 0x555;
            rotZ = D_800D5C20 + (t1 - t2);
        }
        vecRot[2] = rotZ;
        RotMatrix(vecRot, matRot);
        vecPos[0] = 0x1AE;
        vecPos[1] = 0;
        vecPos[2] = 0;
        ApplyMatrix(matRot, vecPos, vecPos);
        pOm[0xA] = (vecPos[0] + gFileModelOffsetX);
        pOm[0xB] = (vecPos[1] + gFileModelOffsetY);
        pOm[0xC] = (vecPos[2] + gFileModelOffsetZ);
        do { do { mode = gStatus_Sub_rtn1; } while (0); } while (0);
        if (mode == 8) {
            ((u16 *)pOm)[0x33] = ((u16 *)pOm)[0x33] + 0x26;
        }
        if (gStatus_Sub_rtn1 == 9) {
            ((u16 *)pOm)[0x33] = ((u16 *)pOm)[0x33] - 0x26;
        }
        if (gStatus_Sub_rtn1 == 0xB) {
            pOm[0xB] = pOm[0xB] + 0x26;
        }
        if (gStatus_Sub_rtn1 == 0xC) {
            pOm[0xB] = pOm[0xB] - 0x26;
        }
        if ((u8)gStatus_Sub_rtn1 < 9U) {
            posX = pOm[0xA];
            if (posX >= 0) {
                newX = posX - ((D_800D5C1E + 2) * 2);
                pOm[0xA] = newX;
                if (newX <= 0) {
                    pOm[0xA] = 0;
                    goto block_14;
                }
            } else {
block_14:
                newX2 = pOm[0xA] + ((D_800D5C1E + 2) * 2);
                pOm[0xA] = newX2;
                if (newX2 >= 0) {
                    goto block_15;
                }
            }
        } else {
block_15:
            pOm[0xA] = 0;
        }
    }
    pMatRot = pOm + 5;
    RotMatrix((s16 *)(pOm + 0x19), pMatRot);
    pMatWorld = pOm + 0x11;
    CompM((s32 *)pOm[0x1C], pMatRot, pMatWorld);
    Gte_light((void *)(pOm + 0x16));
    SetColorMatrix(gColorMatrix);
    MulMatrix0(gLightMatrix, pMatWorld, matDraw);
    SetLightMatrix(matDraw);
    CompM(GsWSMATRIX, pMatWorld, matDraw);
    SetRotMatrix(matDraw);
    SetTransMatrix(matDraw);
    sortTmdGt3(pOm[1], pOm[2] + (gCbufId[0] * 0x28), pOm[0x1B], 0);
    drawTmdMeshGt4(pOm[3], pOm[4] + (gCbufId[0] * 0x34), pOm[0x1B], 0);
}
