/* identical to func_80015CB8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
struct MATRIX8 {
    s32 w[8];
};
struct SVECTOR {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
};
extern s32 D_8009DB00[];
void func_80015DB0(struct SVECTOR *arg0, u32 arg1, u32 arg2, u32 arg3);
void func_8008E86C(s32 arg0, struct MATRIX8 *arg1);
void func_8008DB5C(struct MATRIX8 *arg0, struct SVECTOR *arg1, struct SVECTOR *arg2);

void func_80015CB8(u8 *pEm, u32 Kan, u32 Seq, u32 R_flg) {
    struct MATRIX8 m;
    struct SVECTOR sv;
    struct SVECTOR *pSv;
    struct MATRIX8 *pM;

    pSv = &sv;
    pM = &m;
    func_80015DB0(pSv, R_flg, Kan, Seq);
    m = *(struct MATRIX8 *)D_8009DB00;
    func_8008E86C(*(s16 *)(pEm + 0x76), pM);
    func_8008DB5C(pM, pSv, pSv);
    *(s32 *)(pEm + 0x38) = *(s16 *)(pEm + 0x164) + sv.vx;
    *(s32 *)(pEm + 0x3C) = *(s16 *)(pEm + 0x166) + sv.vy;
    *(s32 *)(pEm + 0x40) = *(s16 *)(pEm + 0x168) + sv.vz;
}
