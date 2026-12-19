/* identical to func_8001BABC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
u32 func_80012FB8(s32 arg0, s32 arg1, s32 arg2, void *arg3);
u8 func_8001BCA0(u8 *arg0, s32 *arg1, u32 arg2, u32 arg3);
extern u8 D_800EAE00[];
extern s32 *D_800D4C90[];
extern s32 *D_800D4DD0[];
extern char D_800D8CA8[];
extern s32 D_800108CC;

u8 func_8001BABC(void) {
    u32 D0;
    s32 *pCore_end;
    s32 cnt;
    s32 off;

    cnt = 0x60;
    off = 0x2E80;
    do {
        off -= 0x7C;
        cnt -= 1;
        *(u16 *)((s8 *)&D_800D8CA8[0x18] + off) = 0;
    } while (cnt != 0);

    D0 = 16;
    while (D0) {
        D0--;
        D_800EAE00[D0] = 0xFF;
    }

    D0 = 64;
    while (D0) {
        D0--;
        D_800D4C90[D0] = (s32 *)-1;
        D_800D4DD0[D0] = (s32 *)-1;
    }

    D0 = func_80012FB8(0x90, 0x801FC400, 1, &D_800108CC);

    pCore_end = (s32 *)0x801FC400;
    pCore_end += D0 >> 2;
    if (D0 & 3) {
        pCore_end++;
    }

    func_8001BCA0((u8 *)0x801FC400, pCore_end - 1, 0x801FC400, 0);
}
