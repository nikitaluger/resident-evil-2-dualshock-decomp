/* identical to func_8002D030 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void transposeMatrix(void *, void *);
void mulMatrix(void *, void *, void *);
void func_8008D78C(void *, s32 *, s32 *);

/**
 * Computes a matrix relative to a base matrix by combining inverse-rotated orientation and translating
 * by the transformed position delta.
 */
void calcRelativeMatrix(void *baseMtx, void *mtx, void *outMtx) {
    s32 invMtx[8];
    s32 delta[3];

    transposeMatrix(baseMtx, invMtx);
    mulMatrix(invMtx, mtx, outMtx);
    delta[0] = ((s32 *)mtx)[5] - ((s32 *)baseMtx)[5];
    delta[1] = ((s32 *)mtx)[6] - ((s32 *)baseMtx)[6];
    delta[2] = ((s32 *)mtx)[7] - ((s32 *)baseMtx)[7];
    func_8008D78C(invMtx, delta, delta);
    ((s32 *)outMtx)[5] = delta[0];
    ((s32 *)outMtx)[6] = delta[1];
    ((s32 *)outMtx)[7] = delta[2];
}
