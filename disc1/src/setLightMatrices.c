void VectorNormal(void *arg0, s32 *arg1);
extern char gLightMatrix[];
extern char gColorMatrix[];
extern void *gCurrentRoom;
extern s16 gCutNo;

/**
 * Uploads one room light into the GTE matrices. It takes the light entry for the current cut,
 * normalises the light direction, scales it by the entry's intensity into the three light-matrix rows,
 * and writes the RGB colour components into the colour matrix.
 */
void setLightMatrices(u32 No, void *pLig, u8 *pRgb) {
    s32 normVec[3];
    s8 *pLight;
    s16 *pLm;
    s16 *pCm;

    pLight = *(s8 **)((s8 *)gCurrentRoom + 0x2C) + gCutNo * 0x28;
    pLm = (s16 *)(gLightMatrix + No * 6);
    pCm = (s16 *)(gColorMatrix + No * 2);
    VectorNormal(pLig, normVec);
    pLm[0] = normVec[0] * -(s32)*(u8 *)pLight;
    pLm[1] = normVec[1] * -(s32)*(u8 *)pLight;
    pLm[2] = normVec[2] * -(s32)*(u8 *)pLight;
    pCm[0] = (u16)*pRgb << 4;
    pCm[3] = (u16)pRgb[1] << 4;
    pCm[6] = (u16)pRgb[2] << 4;
}
