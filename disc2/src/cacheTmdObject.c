s32 analyzeTmdObject(void *tmd, s32 objId, s32 *pPrim, s32 *pVert, s32 *pNorm);
extern s32 g_pTmdVertex;
extern s32 g_pTmdNormal;
extern s32 g_pTmdPrim;
extern s32 gTmdPrimCount;

/**
 * Selects one object of a TMD model and caches its primitive, vertex and normal
 * array addresses plus the primitive count in the globals that readTmdRecord
 * later reads from.
 */
void cacheTmdObject(void *tmd, s32 objId) {
    gTmdPrimCount = analyzeTmdObject(tmd, objId, &g_pTmdPrim, &g_pTmdVertex, &g_pTmdNormal);
}
