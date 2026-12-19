/* identical to func_8001AA38 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 D_800CFBAB;
extern char D_800CC1A0[];
extern char *D_800CE2E4;

void func_8001AA38(void) {
    u32 Mem_top;
    u32 Em_num;
    s8 *pG = (s8 *)D_800CC1A0;
    u32 Em_size = 0x248;
    s32 i;

    Em_num = D_800CFBAB;
    i = -1;
    Mem_top = (u32)D_800CE2E4;
    D_800CE2E4 = (char *)(Mem_top + Em_num * Em_size);

    do {
        *(u32 *)(pG + 0x3C30 + (i + 1) * 4) = Mem_top;
        *(s32 *)Mem_top = 0;
        Mem_top += Em_size;
        i++;
    } while (--Em_num != 0);

    *(u32 *)(pG + 0x214C) = (u32)(pG + 0x3C34 + i * 4);
}
