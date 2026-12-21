/* identical to func_800548C8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 gStatusFlag[];

u32 func_800548A0(u8 *pSce) {
    if (*(u8 *)(*(u8 **)(pSce + 0x1C) + 1) == 1) {
        gStatusFlag[0] &= ~0x100;
    } else {
        gStatusFlag[0] |= 0x100;
    }
    *(u8 **)(pSce + 0x1C) += 2;
    return 1;
}
