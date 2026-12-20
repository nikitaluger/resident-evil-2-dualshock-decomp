extern s32 *pMdecCtrl;
extern s32 D_80012814;
s32 mdecSyncTimeout(s32 *arg0);

s32 func_80094D58(void) {
    volatile s32 sp10;

    sp10 = 0x100000;
    if ((*pMdecCtrl & 0x20000000) != 0) {
        do {
            sp10 -= 1;
            if (sp10 == -1) {
                mdecSyncTimeout(&D_80012814);
                return -1;
            }
        } while ((*pMdecCtrl & 0x20000000) != 0);
    }
    return 0;
}
