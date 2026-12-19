/* identical to func_80015B94 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
struct MATRIX8 {
    s32 w[8];
};
struct SVECTOR {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
};
extern u8 *D_800CE2E8;
extern s32 D_8009DB00[];
void func_80015DB0(struct SVECTOR *arg0, u32 arg1, u32 arg2, u32 arg3);
void func_8008E86C(s32 arg0, struct MATRIX8 *arg1);
void func_8008DB5C(struct MATRIX8 *arg0, struct SVECTOR *arg1, struct SVECTOR *arg2);

void func_80015B94(u8 *pEm, u32 Kan, u32 Seq, u32 R_flg) {
    struct MATRIX8 m;
    struct SVECTOR sv;
    struct SVECTOR *pSv;
    struct MATRIX8 *pM;
    u8 *pPm;

    pPm = D_800CE2E8;
    pSv = &sv;
    pM = &m;
    func_80015DB0(pSv, R_flg, Kan, Seq);
    m = *(struct MATRIX8 *)D_8009DB00;
    func_8008E86C(*(s16 *)(pPm + 0x76), pM);
    func_8008DB5C(pM, pSv, pSv);
    *(s16 *)(pPm + 0x164) = *(s32 *)(pPm + 0x38) - pSv->vx;
    *(s16 *)(pPm + 0x166) = *(s32 *)(pPm + 0x3C) - pSv->vy;
    *(s16 *)(pPm + 0x168) = *(s32 *)(pPm + 0x40) - pSv->vz;
    *(s16 *)(pEm + 0x164) = *(s16 *)(pPm + 0x164);
    *(s16 *)(pEm + 0x166) = *(s16 *)(pPm + 0x166);
    *(s16 *)(pEm + 0x168) = *(s16 *)(pPm + 0x168);
}
