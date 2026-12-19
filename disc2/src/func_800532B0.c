/* identical to func_800532D8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 D_800CFBB0[];
extern s32 D_800CFB90;
extern void *D_800CFD48;
extern s32 D_800D77F8;
extern s32 D_800D8CA4;
extern s32 D_800D7618;
extern s32 D_800D7810;
extern s32 D_800CE2E4;
void func_80041038(u8 *arg0);
s32 func_8002E2F4(u8 *arg0, s32 arg1);
void func_800408E4(u8 *arg0);
s32 func_8002E514(u8 *arg0, s32 arg1);
void func_8002E564(u8 *arg0);

void func_800532B0(void) {
    u8 *pEm;
    u8 *pParts;
    s32 t1;
    s32 t2;
    s32 t3;
    s32 t4;

    pEm = D_800CFBB0;
    if ((D_800CFB90 & 0x10000) != 0) {
        func_80041038(pEm);
        pParts = (u8 *)D_800CFD48;
        t1 = D_800D77F8;
        t2 = D_800D8CA4;
        t3 = D_800D7618;
        t4 = D_800D7810;
        *(s32 *)(pParts + 0x76C) = t1;
        *(s32 *)(pParts + 0x774) = t2;
        *(s32 *)(pParts + 0x770) = t3;
        *(s32 *)(pParts + 0x778) = t4;
        D_800CE2E4 = func_8002E2F4(pEm, D_800CE2E4);
        func_800408E4(pEm);
        D_800CE2E4 = func_8002E514(pEm, D_800CE2E4);
        func_8002E564(pEm);
    }
}
