struct MATRIX8 {
    s32 w[8];
};
struct SVECTOR {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
};
extern s32 GsIDMATRIX[];
void func_80015DB0(struct SVECTOR *arg0, u32 arg1, u32 arg2, u32 arg3);
void RotMatrixY(s32 arg0, struct MATRIX8 *arg1);
void ApplyMatrixSV(struct MATRIX8 *arg0, struct SVECTOR *arg1, struct SVECTOR *arg2);

void func_80015CB8(u8 *pEm, u32 Kan, u32 Seq, u32 R_flg) {
    struct MATRIX8 m;
    struct SVECTOR sv;
    struct SVECTOR *pSv;
    struct MATRIX8 *pM;

    pSv = &sv;
    pM = &m;
    func_80015DB0(pSv, R_flg, Kan, Seq);
    m = *(struct MATRIX8 *)GsIDMATRIX;
    RotMatrixY(*(s16 *)(pEm + 0x76), pM);
    ApplyMatrixSV(pM, pSv, pSv);
    *(s32 *)(pEm + 0x38) = *(s16 *)(pEm + 0x164) + sv.vx;
    *(s32 *)(pEm + 0x3C) = *(s16 *)(pEm + 0x166) + sv.vy;
    *(s32 *)(pEm + 0x40) = *(s16 *)(pEm + 0x168) + sv.vz;
}
