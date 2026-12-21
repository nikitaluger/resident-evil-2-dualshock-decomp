/* identical to func_80042368 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s16 gHandAimOfsTable[];
extern s16 gHandAimLoTable[];
extern s16 gHandAimHiTable[];
extern s16 gHandAimSpecialOfs;
extern s8 gHandAimJointOfs[];

/**
 * Checks the hand aim for one direction and joint: derives the aim height from the direction offset
 * tables and the work's base height, scales it, and sets the low, high or in-range flag bit on the
 * work compared with targetHeight.
 */
void checkHandAim(void *pWork, s32 targetHeight, s16 dir) {
    s32 joint = ((u8 *)pWork)[8];
    s32 baseY;
    s32 aimY;
    s32 scaledAimY;
    s32 rangeOfs;
    s16 *pOfs;

    ((u32 *)pWork)[0] &= 0x1FFFFFFF;
    pOfs = (s16 *)((u8 *)gHandAimOfsTable + (dir + (dir * 7)));
    baseY = ((s32 *)pWork)[0xF];
    aimY = *(s16 *)((u8 *)pOfs + gHandAimJointOfs[joint] * 2 + 4) + baseY;
    if ((dir == 0xD) && (joint == 0xE)) {
        aimY = gHandAimSpecialOfs + baseY;
    }
    scaledAimY = aimY * (((s16 *)pWork)[0xEF]);
    scaledAimY >>= 0xC;
    rangeOfs = ((dir << 16) >> 13) - 8;
    if (targetHeight < (scaledAimY + *(s16 *)((u8 *)gHandAimLoTable + rangeOfs))) {
        ((u32 *)pWork)[0] |= 0x80000000;
    } else if (targetHeight > (scaledAimY + *(s16 *)((u8 *)gHandAimHiTable + rangeOfs))) {
        ((u32 *)pWork)[0] |= 0x20000000;
    } else {
        ((u32 *)pWork)[0] |= 0x40000000;
    }
}
