extern u8 gPlayerWork[];
extern s32 gStatusFlags;
extern void *D_800CFD90;
extern s32 D_800D7840;
extern s32 D_800D8CEC;
extern s32 D_800D7660;
extern s32 D_800D7858;
extern s32 gRodemBufPtr;
void func_80041060(u8 *arg0);
s32 setupPartsWork(u8 *arg0, s32 arg1);
void Pl_weapon_chg(u8 *arg0);
s32 func_8002E4F8(u8 *arg0, s32 arg1);
void setupEnemyPartsModel(u8 *arg0);

void func_800532D8(void) {
    u8 *pEm;
    u8 *pParts;
    s32 t1;
    s32 t2;
    s32 t3;
    s32 t4;

    pEm = gPlayerWork;
    if ((gStatusFlags & 0x10000) != 0) {
        func_80041060(pEm);
        pParts = (u8 *)D_800CFD90;
        t1 = D_800D7840;
        t2 = D_800D8CEC;
        t3 = D_800D7660;
        t4 = D_800D7858;
        *(s32 *)(pParts + 0x76C) = t1;
        *(s32 *)(pParts + 0x774) = t2;
        *(s32 *)(pParts + 0x770) = t3;
        *(s32 *)(pParts + 0x778) = t4;
        gRodemBufPtr = setupPartsWork(pEm, gRodemBufPtr);
        Pl_weapon_chg(pEm);
        gRodemBufPtr = func_8002E4F8(pEm, gRodemBufPtr);
        setupEnemyPartsModel(pEm);
    }
}
