/* identical to func_80077200 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void normalizeVector(void *arg0, s32 *arg1);
extern char g_lightMatrix[];
extern char g_colorMatrix[];
extern void *gRoomWork;
extern s16 gViewIndex;

/**
 * Writes one light's row of the GTE light matrix (the normalized light direction scaled by minus its
 * intensity) and the diagonal of the color matrix (the light color in 4.12 fixed point), reading the
 * per-view light record from gRoomWork.
 */
void setGteLight(u32 lightIndex, void *pLightSrc, u8 *pRgb) {
    s32 normVec[3];
    s8 *pViewLight;
    s16 *pLm;
    s16 *pCm;

    pViewLight = *(s8 **)((s8 *)gRoomWork + 0x2C) + gViewIndex * 0x28;
    pLm = (s16 *)(g_lightMatrix + lightIndex * 6);
    pCm = (s16 *)(g_colorMatrix + lightIndex * 2);
    normalizeVector(pLightSrc, normVec);
    pLm[0] = normVec[0] * -(s32)*(u8 *)pViewLight;
    pLm[1] = normVec[1] * -(s32)*(u8 *)pViewLight;
    pLm[2] = normVec[2] * -(s32)*(u8 *)pViewLight;
    pCm[0] = (u16)*pRgb << 4;
    pCm[3] = (u16)pRgb[1] << 4;
    pCm[6] = (u16)pRgb[2] << 4;
}
