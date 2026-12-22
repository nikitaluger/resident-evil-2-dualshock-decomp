extern u8 gGame[];
extern s32 gSystemFlg;
extern s32 gGameStatusFlags;
extern s32 gSlideWork;
extern u8 gFadeWork[];
extern u8 gFadeOverlayAlpha[];
extern u8 gFadeOverlayPrimTable[];
extern u8 gFadeOverlayPrimColors[];

void addPrimToList(void *arg0, void *arg1);

/**
 * Updates screen-fade primitive colors/alpha and submits fade overlay primitives to the ordering
 * tables based on current fade state.
 */
void updateFadePrimitives(void) {
    u8 fadeAlpha;
    s32 brightness;
    s32 cbufOffset;
    s32 remaining;
    u8 *prim;
    u8 *fadeAlphaPtr;
    u8 *overlayPrim;
    u16 fadeValue;
    u8 *game;

    prim = gFadeWork;
    game = gGame;
    remaining = 4;
    do {
        fadeValue = *(u16 *)prim;
        brightness = (s32)(fadeValue << 16) >> 23;
        if ((s32)(fadeValue << 16) >= 0) {
            *(u8 *)(prim + ((*(u8 *)(game + 0x23F8)) << 4) + 0x10) = (prim + 8)[-3] & brightness;
            *(u8 *)(prim + ((*(u8 *)(game + 0x23F8)) << 4) + 0x11) = (prim + 8)[-2] & brightness;
            *(u8 *)(prim + ((*(u8 *)(game + 0x23F8)) << 4) + 0x12) = (prim + 8)[-1] & brightness;
            *(u16 *)prim += *(u16 *)((prim + 8) - 6);
            *(s32 *)((((*(u8 *)(game + 0x23F8)) << 4) + (s32)prim) + 0x14) = *(s32 *)((prim + 8) + 0x3C);
            *(s32 *)((((*(u8 *)(game + 0x23F8)) << 4) + (s32)prim) + 0x18) = *(s32 *)((prim + 8) + 0x40);
            if (remaining < 2) {
                addPrimToList((u8 *)*(s32 *)(game + 0x20C8) + ((prim + 8)[0] * 4), &prim[((*(u8 *)(game + 0x23F8)) << 4) + 0xC]);
                addPrimToList((u8 *)*(s32 *)(game + 0x20C8) + ((prim + 8)[0] * 4), &prim[((*(u8 *)(game + 0x23F8)) * 0xC) + 0x2C]);
            } else {
                addPrimToList((u8 *)*(s32 *)(game + 0x40) + ((prim + 8)[0] * 4), &prim[((*(u8 *)(game + 0x23F8)) << 4) + 0xC]);
                addPrimToList((u8 *)*(s32 *)(game + 0x40) + ((prim + 8)[0] * 4), &prim[((*(u8 *)(game + 0x23F8)) * 0xC) + 0x2C]);
            }
        }
        prim += 0x4C;
        remaining--;
    } while (remaining > 0);

    if (gGameStatusFlags & 0x10) {
        if (gFadeOverlayAlpha[0] < 0xF0) {
            gFadeOverlayAlpha[0] += 0x10;
        }
    } else if (gFadeOverlayAlpha[0] >= 0x10) {
        gFadeOverlayAlpha[0] -= 0x10;
    }

    prim = gFadeOverlayPrimTable;
    fadeAlphaPtr = gFadeOverlayAlpha;
    cbufOffset = *(u8 *)(game + 0x23F8);
    cbufOffset <<= 4;
    fadeAlpha = *fadeAlphaPtr;
    *(u8 *)(prim + cbufOffset + 0x24) = fadeAlpha;
    *(u8 *)(prim + cbufOffset + 0x25) = fadeAlpha;
    *(u8 *)(prim + cbufOffset + 0x26) = fadeAlpha;
    *(u8 *)(prim + cbufOffset + 4) = fadeAlpha;
    *(u8 *)(prim + cbufOffset + 5) = fadeAlpha;
    gFadeOverlayPrimColors[cbufOffset] = fadeAlpha;

    if (!(gSystemFlg & 0x4000) && (*fadeAlphaPtr != 0)) {
        addPrimToList((u8 *)*(s32 *)(game + 0x40) + 0x10, prim + ((*(u8 *)(game + 0x23F8)) << 4));
        overlayPrim = prim + 0x20;
        addPrimToList((u8 *)*(s32 *)(game + 0x40) + 0x10, overlayPrim + ((*(u8 *)(game + 0x23F8)) << 4));
        addPrimToList((u8 *)*(s32 *)(game + 0x40) + 0x10, (u8 *)gSlideWork + 0x70);
    }
}
