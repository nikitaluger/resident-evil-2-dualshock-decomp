extern s32 *pDoor;
s32 buildModelGt3Primitives(u8 *arg0, s32 arg1, s32 arg2);

void buildDoorModelPrims(u8 *arg0, u32 arg1) {
    s32 *pDoor_cur;
    s32 *Tmd_adr;

    pDoor_cur = pDoor;
    Tmd_adr = (s32 *)pDoor_cur[1];
    *(s32 *)(arg0 + 0x7C) = 0x808080;
    *(s32 *)(arg0 + 0x14) = (s32)(Tmd_adr + arg1 * 0xE);
    *(s32 *)(arg0 + 0x1C) = (s32)(Tmd_adr + arg1 * 0xE + 7);
    Tmd_adr = (s32 *)buildModelGt3Primitives(arg0 + 0x10, pDoor_cur[0], 0);
    ((s32 *)pDoor)[0] = (s32)Tmd_adr;
}
