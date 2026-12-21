/* identical to func_800933F8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 getDebugLevel(void);
s32 biosPrintf();
extern s32 tmdAnalyzeMsg;
extern s32 tmdHeaderFmt;
extern s32 tmdVertexFmt;
extern s32 tmdNormalFmt;
extern s32 tmdPrimFmt;
/**
 * Reads one object (objId) of a PSX TMD model. At debug level 2 it prints the model header and the
 * object's vertex, normal and primitive block addresses and counts. It stores the absolute addresses
 * of the primitive, vertex and normal arrays through pPrim, pVert and pNorm and returns the primitive
 * count.
 */
s32 analyzeTmdObject(void *tmd, s32 objId, s32 *pPrim, s32 *pVert, s32 *pNorm) {
    s32 objTable;
    s32 var_v1;
    void *vertEntry;
    void *normEntry;
    void *primEntry;
    void *obj;
    objTable = tmd + 0xC;
    if (getDebugLevel() == 2) {
        biosPrintf(&tmdAnalyzeMsg);
    }
    if (getDebugLevel() == 2) {
        biosPrintf(&tmdHeaderFmt, *(s32 *)((s8 *)tmd + 0), *(s32 *)((s8 *)tmd + 4), *(s32 *)((s8 *)tmd + 8), objId);
    }
    if (getDebugLevel() == 2) {
        vertEntry = (objId * 0x1C) + objTable;
        biosPrintf(&tmdVertexFmt, *(s32 *)((s8 *)vertEntry + 0), *(s32 *)((s8 *)vertEntry + 4));
    }
    if (getDebugLevel() == 2) {
        normEntry = (objId * 0x1C) + objTable;
        biosPrintf(&tmdNormalFmt, *(s32 *)((s8 *)normEntry + 8), *(s32 *)((s8 *)normEntry + 0xC));
    }
    if (getDebugLevel() == 2) {
        primEntry = (objId * 0x1C) + objTable;
        biosPrintf(&tmdPrimFmt, *(s32 *)((s8 *)primEntry + 0x10), *(s32 *)((s8 *)primEntry + 0x14));
    }
    obj = ((objId * 8 - objId) * 4) + objTable;
    *pVert = objTable + *(s32 *)((s8 *)obj + 0);
    *pNorm = objTable + *(s32 *)((s8 *)obj + 8);
    *pPrim = objTable + *(s32 *)((s8 *)obj + 0x10);
    return *(s32 *)((s8 *)obj + 0x14);
}
