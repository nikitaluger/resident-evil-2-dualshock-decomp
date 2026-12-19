/* identical to func_8001BBA4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void func_8001BCA0(s32 *arg0, s32 *arg1, s32 *arg2, s32 arg3);
void func_8001BD38(s32 *arg0, s32 *arg1);
extern s32 *D_800D4C90[];
extern s32 *D_800D4DD0[];
extern u8 D_800EAE00[];
extern char D_800D8CA8[];
extern void *D_800CE2DC;

u8 func_8001BBA4(void) {
    u8 cnt0;
    u8 Ret;
    s32 *ptr8;
    u32 cnt;
    s32 off;

    cnt = 0x60;
    off = 0x2E80;
    do {
        off -= 0x7C;
        cnt -= 1;
        *(u16 *)((s8 *)&D_800D8CA8[0x18] + off) = 0;
    } while (cnt != 0);

    cnt = 8;
    do {
        cnt0 = D_800EAE00[cnt];
        if (cnt0 == 0xFF) {
            cnt = 0x10;
        } else {
            D_800D4C90[cnt0] = (s32 *)-1;
            D_800D4DD0[cnt0] = (s32 *)-1;
            D_800EAE00[cnt] = 0xFF;
            cnt++;
        }
        Ret = cnt < 0x10;
    } while (Ret);

    ptr8 = *(s32 **)((s8 *)D_800CE2DC + 0x50);
    if ((ptr8 != NULL) && (*ptr8 != -1)) {
        func_8001BCA0(ptr8, *(s32 **)((s8 *)D_800CE2DC + 0x54), ptr8, 8);
        func_8001BD38(*(s32 **)((s8 *)D_800CE2DC + 0x5C), *(s32 **)((s8 *)D_800CE2DC + 0x58));
    }
}
