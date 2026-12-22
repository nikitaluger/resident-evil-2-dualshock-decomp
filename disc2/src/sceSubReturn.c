/* identical to func_800537FC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/**
 * Returns from one SCE subroutine level: if the call depth is non-zero it pops the saved data pointer,
 * restores it at +0x1C and rebuilds the code pointer at +0x140 from the per-level if/else table,
 * returning 1. With an empty stack it clears the byte at +1 and returns 2.
 */
u32 sceSubReturn(u8 *pSce) {
    s32 subDepth;
    u8 *pData;
    s32 ifLevel;

    subDepth = *(s8 *)(pSce + 2);
    if (subDepth != 0) {
        subDepth--;
        pData = *(u8 **)(pSce + 0x144 + subDepth * 4);
        ifLevel = *(s8 *)((pSce + subDepth) + 4);
        *(s8 *)(pSce + 2) = subDepth;
        *(u8 **)(pSce + 0x1C) = pData;
        *(u8 **)(pSce + 0x140) = pSce + ((subDepth << 5) + 0xC0) + ((ifLevel * 4) + 4);
        return 1;
    }
    pSce[1] = 0;
    return 2;
}
