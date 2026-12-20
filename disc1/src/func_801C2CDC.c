s32 MessPrint(s32 arg0, s32 arg1, void *arg2, s32 arg3);
extern s32 D_801C3E1C;
extern u16 D_801C42E4;
extern u16 D_801C42E6;
extern u8 *gSelectMenuWork;

void func_801C2CDC(void) {
    u8 *p;
    s8 temp;

    p = gSelectMenuWork;
    temp = p[0x11D6] + p[0x11D7];
    p[0x11D6] = temp;
    if ((temp == 0xF) || (temp == 0)) {
        ((s8 *)p)[0x11D7] *= -1;
    }
    if (p[0x11D4] != 0) {
        MessPrint(0x16, ((s32)(p[0x11D6] << 0x18) >> 0x1B) + 0x24, (void *)((s32)&D_801C3E1C + D_801C42E6), 0x44002);
    } else {
        MessPrint(0x16, ((s32)(p[0x11D6] << 0x18) >> 0x1B) + 0x24, (void *)((s32)&D_801C3E1C + D_801C42E4), 0x44002);
    }
}
