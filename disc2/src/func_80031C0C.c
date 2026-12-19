/* identical to func_80031BF0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void func_8008F8D0(void *arg0, void *arg1);
extern u8 D_800CE598[];
extern char D_800E2A68[];
extern void *D_800E83E8[];
extern void *D_800E83EC;

void func_80031C0C(void) {
    u32 i;
    s8 *pDr_mode;
    s8 *pOt;
    void **pp;
    u8 *b0;
    u8 id;
    int temp;

    i = 8;
    pDr_mode = (s8 *)D_800E2A68 + D_800CE598[0] * 0xC0;
    pOt = (s8 *)(D_800CE598 - 0x23F8) + D_800CE598[0] * 0x20;
    do {
        func_8008F8D0(pOt, pDr_mode);
        func_8008F8D0(pOt, pDr_mode + 0xC);
        pDr_mode += 0x18;
        i--;
        pOt += 4;
    } while (i != 0);
    pp = D_800E83E8;
    id = D_800CE598[0];
    temp = id * 0x1400;
    b0 = (u8 *)pp - 0x5800;
    pp[0] = (void *)(b0 + temp);
    D_800E83EC = (void *)((u8 *)D_800E83E8 - 0x3000 + id * 0x1800);
}
