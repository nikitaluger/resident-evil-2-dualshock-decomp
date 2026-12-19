u32 CdRead(s32 arg0, s32 arg1, s32 arg2, void *arg3);
u8 func_8001BCA0(u8 *arg0, s32 *arg1, u32 arg2, u32 arg3);
extern u8 espEffectIds[];
extern s32 *pEspdt[];
extern s32 *D_800D4E18[];
extern char gEspSlots[];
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
        *(u16 *)((s8 *)&gEspSlots[0x18] + off) = 0;
    } while (cnt != 0);

    D0 = 16;
    while (D0) {
        D0--;
        espEffectIds[D0] = 0xFF;
    }

    D0 = 64;
    while (D0) {
        D0--;
        pEspdt[D0] = (s32 *)-1;
        D_800D4E18[D0] = (s32 *)-1;
    }

    D0 = CdRead(0x90, 0x801FC400, 1, &D_800108CC);

    pCore_end = (s32 *)0x801FC400;
    pCore_end += D0 >> 2;
    if (D0 & 3) {
        pCore_end++;
    }

    func_8001BCA0((u8 *)0x801FC400, pCore_end - 1, 0x801FC400, 0);
}
