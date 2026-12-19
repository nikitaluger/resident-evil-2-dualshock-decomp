void stageSoundEffect(s32 arg0, s32 arg1);
void func_801C1E94(void);
void stepSelectMenuAnimation(void);

extern u8 D_801C4317;
extern s32 gKeyTrigger;
extern s32 gPadTrigger;
extern u16 gPadHeld;
extern s32 D_801C4314;
extern u8 func_801C3B50[];

void func_801C09F4(void) {
    u8 *p;
    s8 t;

    p = (u8 *)func_801C3B50 + 0x40;
    if (D_801C4317 & 1) {
        goto tail;
    }
    if ((gKeyTrigger & 0x1000) || (gPadTrigger & 0x800)) {
        *p = 3;
        stageSoundEffect(0x04060000, 0);
        return;
    }
    if (gPadHeld & 0x8000) {
        if (((D_801C4314 & 0x020000FF) == 0x02000001) || ((D_801C4314 & 0x040000FF) == 0x04000000)) {
            goto tail;
        }
        t = *(u8 *)&D_801C4314 - 1;
        *(u8 *)&D_801C4314 = t;
        if (t < 0) {
            *(u8 *)&D_801C4314 = 3;
        }
        func_801C1E94();
        stageSoundEffect(0x04040000, 0);
    }
    if ((gPadHeld & 0x2000) && ((*(s32 *)(p + 0x784) & 0x040000FF) != 0x04000002)) {
        t = *(u8 *)(p + 0x784) + 1;
        *(u8 *)(p + 0x784) = t;
        if (t >= 4) {
            *(u8 *)(p + 0x784) = 0;
        }
        func_801C1E94();
        stageSoundEffect(0x04040000, 0);
    }
tail:
    stepSelectMenuAnimation();
}
