void func_8001BCA0(s32 *arg0, s32 *arg1, s32 *arg2, s32 arg3);
void espLoadTextures(s32 *arg0, s32 *arg1);
extern s32 *pEspdt[];
extern s32 *D_800D4E18[];
extern u8 espEffectIds[];
extern char gEspSlots[];
extern void *pRoom;

u8 Esp_init_R(void) {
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
        *(u16 *)((s8 *)&gEspSlots[0x18] + off) = 0;
    } while (cnt != 0);

    cnt = 8;
    do {
        cnt0 = espEffectIds[cnt];
        if (cnt0 == 0xFF) {
            cnt = 0x10;
        } else {
            pEspdt[cnt0] = (s32 *)-1;
            D_800D4E18[cnt0] = (s32 *)-1;
            espEffectIds[cnt] = 0xFF;
            cnt++;
        }
        Ret = cnt < 0x10;
    } while (Ret);

    ptr8 = *(s32 **)((s8 *)pRoom + 0x50);
    if ((ptr8 != NULL) && (*ptr8 != -1)) {
        func_8001BCA0(ptr8, *(s32 **)((s8 *)pRoom + 0x54), ptr8, 8);
        espLoadTextures(*(s32 **)((s8 *)pRoom + 0x5C), *(s32 **)((s8 *)pRoom + 0x58));
    }
}
