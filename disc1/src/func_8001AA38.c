extern u8 D_800CFBF3;
extern char gGame[];
extern char *gRodemBufPtr;

void func_8001AA38(void) {
    u32 Mem_top;
    u32 Em_num;
    s8 *pG = (s8 *)gGame;
    u32 Em_size = 0x248;
    s32 i;

    Em_num = D_800CFBF3;
    i = -1;
    Mem_top = (u32)gRodemBufPtr;
    gRodemBufPtr = (char *)(Mem_top + Em_num * Em_size);

    do {
        *(u32 *)(pG + 0x3C30 + (i + 1) * 4) = Mem_top;
        *(s32 *)Mem_top = 0;
        Mem_top += Em_size;
        i++;
    } while (--Em_num != 0);

    *(u32 *)(pG + 0x214C) = (u32)(pG + 0x3C34 + i * 4);
}
