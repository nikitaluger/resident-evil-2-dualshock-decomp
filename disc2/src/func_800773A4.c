/* identical to func_800773EC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s16 D_800AB1CE[];
extern s32 D_800C3BB8[];
void func_8008E1AC(s16 *arg0, s32 *arg1);
void func_8008D9FC(s32 *arg0, s32 *arg1);
void func_8008DB5C(s32 *arg0, s32 *arg1, s32 *arg2);

void func_800773A4(s16 dir, s32 *pM, s32 *p, s32 *q) {
    register s16 *pVy;
    register s32 *pMat;

    pVy = &D_800AB1CE[0];
    *pVy = dir;
    pMat = D_800C3BB8;
    func_8008E1AC(pVy - 1, pMat);
    func_8008D9FC(pM, pMat);
    func_8008DB5C(pMat, p, q);
}
