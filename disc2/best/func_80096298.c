s32 func_80096528(s32 arg0);
void func_8009673C(s32 arg0);

extern void (*D_800C3958)(s32);
extern s32 D_800C398C;
extern s32 D_800C3990;
extern s32 D_800C3998;
extern s32 D_800C399C;
extern s32 D_800C39A0;
extern s32 D_800C39A8;
extern s32 D_800C39AC;
extern void *D_800C39BC;
extern s32 D_800C39C0;
extern s32 D_800C4070[];
extern s32 D_800C4074[];

s32 func_80096298(void) {
    D_800C39C0 = 1;
    if (D_800C39A8 != 0) {
        if (D_800C4070[0] < 0x96) {
            D_800C4070[0] += 1;
        }
    }
    if (D_800C39AC == 0) {
        if (D_800C4074[0] < 0x96) {
            D_800C4074[0] += 1;
        }
    }
    if (D_800C3990 != 0) {
        if (D_800C39A8 <= D_800C39AC) {
            D_800C399C = 0;
            D_800C3998 = D_800C39A8;
            if (func_80096528(D_800C398C + (D_800C39A8 * 0xF0)) == 0) {
                D_800C3958(0xFFFF);
            }
            D_800C39A0 = 0;
            while (D_800C39AC >= D_800C3998) {
                func_8009673C(D_800C398C + (D_800C3998 * 0xF0));
            }
            *(s16 *)((u8 *)D_800C39BC + 0xE) = 0x88;
        }
    }
    return 0;
}
