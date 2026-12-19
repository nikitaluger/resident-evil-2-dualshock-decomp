struct MATRIX8 {
    s32 w[8];
};
struct SVECTOR {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
};
extern u8 *D_800CE330;
extern s32 GsIDMATRIX[];
void func_80015DB0(struct SVECTOR *arg0, u32 arg1, u32 arg2, u32 arg3);
void RotMatrixY(s32 arg0, struct MATRIX8 *arg1);
void ApplyMatrixSV(struct MATRIX8 *arg0, struct SVECTOR *arg1, struct SVECTOR *arg2);

void func_80015B94(u8 *pEm, u32 Kan, u32 Seq, u32 R_flg) {
    struct MATRIX8 m;
    struct SVECTOR sv;
    struct SVECTOR *pSv;
    struct MATRIX8 *pM;
    u8 *pPm;

    pPm = D_800CE330;
    pSv = &sv;
    pM = &m;
    func_80015DB0(pSv, R_flg, Kan, Seq);
    m = *(struct MATRIX8 *)GsIDMATRIX;
    RotMatrixY(*(s16 *)(pPm + 0x76), pM);
    ApplyMatrixSV(pM, pSv, pSv);
    *(s16 *)(pPm + 0x164) = *(s32 *)(pPm + 0x38) - pSv->vx;
    *(s16 *)(pPm + 0x166) = *(s32 *)(pPm + 0x3C) - pSv->vy;
    *(s16 *)(pPm + 0x168) = *(s32 *)(pPm + 0x40) - pSv->vz;
    *(s16 *)(pEm + 0x164) = *(s16 *)(pPm + 0x164);
    *(s16 *)(pEm + 0x166) = *(s16 *)(pPm + 0x166);
    *(s16 *)(pEm + 0x168) = *(s16 *)(pPm + 0x168);
}
