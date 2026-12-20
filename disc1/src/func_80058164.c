extern u8 *gSlideWork;
s32 beginLineScreenOt(u32 arg0, u32 arg1);
s32 buildSlideLine(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void endLineScreenOt(void);

u32 func_80058164(u8 *pSce) {
    register s32 i;
    register s32 D0;
    register s32 D1;
    register s32 Ofs;
    u8 *pData;

    pData = *(u8 **)(pSce + 0x1C);
    D0 = *(s8 *)(pData + 1);
    D1 = *(s8 *)(pData + 2);
    Ofs = *(s16 *)(gSlideWork + 0xA);
    beginLineScreenOt(0, 7);
    i = 0;
    while (i != 240) {
        buildSlideLine(i, -D0, D1, Ofs);
        i++;
    }
    endLineScreenOt();
    *(u8 **)(pSce + 0x1C) = *(u8 **)(pSce + 0x1C) + 3;
    return 1;
}
