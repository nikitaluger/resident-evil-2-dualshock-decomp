/* identical to func_80014B40 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 *gDoor;
s32 buildGt3Packets(u8 *arg0, s32 arg1, s32 arg2);

void func_80014B40(u8 *arg0, u32 arg1) {
    s32 *pDoor_cur;
    s32 *Tmd_adr;

    pDoor_cur = gDoor;
    Tmd_adr = (s32 *)pDoor_cur[1];
    *(s32 *)(arg0 + 0x7C) = 0x808080;
    *(s32 *)(arg0 + 0x14) = (s32)(Tmd_adr + arg1 * 0xE);
    *(s32 *)(arg0 + 0x1C) = (s32)(Tmd_adr + arg1 * 0xE + 7);
    Tmd_adr = (s32 *)buildGt3Packets(arg0 + 0x10, pDoor_cur[0], 0);
    ((s32 *)gDoor)[0] = (s32)Tmd_adr;
}
