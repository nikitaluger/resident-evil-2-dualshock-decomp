/* identical to func_80077200 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void func_8008D3DC(void *arg0, s32 *arg1);
extern char D_8009DB20[];
extern char D_8009DB40[];
extern void *D_800CE2DC;
extern s16 D_800D47D8;

void func_800771B8(u32 No, void *pLig, u8 *pRgb) {
    s32 normVec[3];
    s8 *pLight;
    s16 *pLm;
    s16 *pCm;

    pLight = *(s8 **)((s8 *)D_800CE2DC + 0x2C) + D_800D47D8 * 0x28;
    pLm = (s16 *)(D_8009DB20 + No * 6);
    pCm = (s16 *)(D_8009DB40 + No * 2);
    func_8008D3DC(pLig, normVec);
    pLm[0] = normVec[0] * -(s32)*(u8 *)pLight;
    pLm[1] = normVec[1] * -(s32)*(u8 *)pLight;
    pLm[2] = normVec[2] * -(s32)*(u8 *)pLight;
    pCm[0] = (u16)*pRgb << 4;
    pCm[3] = (u16)pRgb[1] << 4;
    pCm[6] = (u16)pRgb[2] << 4;
}
