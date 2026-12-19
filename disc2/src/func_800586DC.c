/* identical to func_80058704 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void func_80041038();
s32 func_800408E4();
s32 func_800696CC();
extern char D_800CFBB0[];
extern u16 D_800CFCBE;
extern u8 D_800D5BB0;
extern u8 D_800D5BB2;

s32 func_800586DC(void *arg0) {
    s32 temp_s0;
    char *p;

    p = D_800CFBB0;
    temp_s0 = *(u8 *)(*(s32 *)((u8 *)arg0 + 0x1C) + 1);
    D_800CFCBE = (D_800CFCBE & 0xF000) | temp_s0;
    if (temp_s0 != 0) {
        D_800D5BB0 = func_800696CC(temp_s0);
        D_800D5BB2 = temp_s0;
    } else {
        D_800D5BB0 = 0x80;
        D_800D5BB2 = 0;
    }
    func_80041038(p);
    func_800408E4(p);
    *(s32 *)((u8 *)arg0 + 0x1C) += 2;
    return 1;
}
