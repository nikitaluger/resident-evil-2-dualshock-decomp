void func_80031AC4(void);
u16 getTPage(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_800912AC(void *arg0, s32 arg1, s32 arg2, u32 arg3, void *arg4);
void func_80031BF0(void);
extern char D_800E2AB0[];
extern char D_800E2C30[];

void func_80031AF4(void) {
    u16 tpage;
    s32 i;
    s32 j;
    s32 k;
    s8 *pDr_mode;
    s8 *pSpr;
    s8 *pSpr8;

    pDr_mode = (s8 *)D_800E2AB0;
    i = 0x10;
    do {
        tpage = getTPage(0, 0, 0x300, 0x100);
        func_800912AC(pDr_mode, 0, 0, tpage, NULL);
        tpage = getTPage(0, 0, 0x340, 0x100);
        func_800912AC(pDr_mode + 0xC, 0, 0, tpage, NULL);
        pDr_mode += 0x18;
        i--;
    } while (i != 0);
    pSpr = (s8 *)D_800E2C30;
    pSpr8 = (s8 *)D_800E2C30 + 0x2800;
    j = 0x200;
    k = 0x300;
    do {
        *(s32 *)(pSpr + 0) = 0x4000000;
        *(s32 *)(pSpr + 4) = 0x64808080;
        pSpr += 0x14;
        j--;
    } while (j != 0);
    do {
        *(s32 *)(pSpr8 + 0) = 0x3000000;
        *(s32 *)(pSpr8 + 4) = 0x74808080;
        pSpr8 += 0x10;
        k--;
    } while (k != 0);
    func_80031AC4();
    func_80031BF0();
}
