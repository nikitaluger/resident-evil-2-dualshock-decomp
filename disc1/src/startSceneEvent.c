extern s32 gSceneEvtPtr;

void startSceneEvent(u8 *pSce, u32 Evt_no) {
    u8 *pScd;
    u32 D0;

    pScd = (u8 *)gSceneEvtPtr;
    D0 = ((u16 *)pScd)[Evt_no];
    pSce[1] = 1;
    pSce[0] = 0;
    *(s32 *)(pSce + 0x140) = (s32)(pSce + ((*(s8 *)(pSce + 2) << 5) + 0xC0));
    *(s8 *)(pSce + 4) = -1;
    *(s8 *)(pSce + 8) = -1;
    *(u8 **)(pSce + 0x1C) = pScd + D0;
}
