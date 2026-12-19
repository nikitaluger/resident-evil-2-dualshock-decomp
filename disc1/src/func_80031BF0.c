void addPrimToList(void *arg0, void *arg1);
extern u8 gCbufId[];
extern char D_800E2AB0[];
extern void *D_800E8430[];
extern void *D_800E8434;

void func_80031BF0(void) {
    u32 i;
    s8 *pDr_mode;
    s8 *pOt;
    void **pp;
    u8 *b0;
    u8 id;
    int temp;

    i = 8;
    pDr_mode = (s8 *)D_800E2AB0 + gCbufId[0] * 0xC0;
    pOt = (s8 *)(gCbufId - 0x23F8) + gCbufId[0] * 0x20;
    do {
        addPrimToList(pOt, pDr_mode);
        addPrimToList(pOt, pDr_mode + 0xC);
        pDr_mode += 0x18;
        i--;
        pOt += 4;
    } while (i != 0);
    pp = D_800E8430;
    id = gCbufId[0];
    temp = id * 0x1400;
    b0 = (u8 *)pp - 0x5800;
    pp[0] = (void *)(b0 + temp);
    D_800E8434 = (void *)((u8 *)D_800E8430 - 0x3000 + id * 0x1800);
}
