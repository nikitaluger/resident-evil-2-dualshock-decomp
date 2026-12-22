/* identical to updateFadePrimitives in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 gGpuWork[];
extern s32 gSysFlag;
extern s32 gGameStatusFlag;
extern s32 gStatusScreenWork;
extern u8 gFades[];
extern u8 g_primFadeLevel[];
extern u8 gFadeOverlayTileBuf[];
extern u8 D_8009DB6E[];

void addPrimitive(void *arg0, void *arg1);

/**
 * Per-frame update of the faded status primitives: for each of four work entries it applies the fade
 * mask to the colour, advances the animation word, copies position data and links the primitives into
 * the appropriate ordering table. It then ramps g_primFadeLevel up or down from gGameStatusFlag and links
 * the fade overlay primitives when they are visible.
 */
void updateFadePrimitives(void) {
    u8 fade;
    s32 colorMask;
    s32 bufIndex;
    s32 remaining;
    u8 *work;
    u8 *fadePtr;
    u8 *prim;
    u16 alphaWord;
    u8 *gameWork;

    work = gFades;
    gameWork = gGpuWork;
    remaining = 4;
    do {
        alphaWord = *(u16 *)work;
        colorMask = (s32)(alphaWord << 16) >> 23;
        if ((s32)(alphaWord << 16) >= 0) {
            *(u8 *)(work + ((*(u8 *)(gameWork + 0x23F8)) << 4) + 0x10) = (work + 8)[-3] & colorMask;
            *(u8 *)(work + ((*(u8 *)(gameWork + 0x23F8)) << 4) + 0x11) = (work + 8)[-2] & colorMask;
            *(u8 *)(work + ((*(u8 *)(gameWork + 0x23F8)) << 4) + 0x12) = (work + 8)[-1] & colorMask;
            *(u16 *)work += *(u16 *)((work + 8) - 6);
            *(s32 *)((((*(u8 *)(gameWork + 0x23F8)) << 4) + (s32)work) + 0x14) = *(s32 *)((work + 8) + 0x3C);
            *(s32 *)((((*(u8 *)(gameWork + 0x23F8)) << 4) + (s32)work) + 0x18) = *(s32 *)((work + 8) + 0x40);
            if (remaining < 2) {
                addPrimitive((u8 *)*(s32 *)(gameWork + 0x20C8) + ((work + 8)[0] * 4), &work[((*(u8 *)(gameWork + 0x23F8)) << 4) + 0xC]);
                addPrimitive((u8 *)*(s32 *)(gameWork + 0x20C8) + ((work + 8)[0] * 4), &work[((*(u8 *)(gameWork + 0x23F8)) * 0xC) + 0x2C]);
            } else {
                addPrimitive((u8 *)*(s32 *)(gameWork + 0x40) + ((work + 8)[0] * 4), &work[((*(u8 *)(gameWork + 0x23F8)) << 4) + 0xC]);
                addPrimitive((u8 *)*(s32 *)(gameWork + 0x40) + ((work + 8)[0] * 4), &work[((*(u8 *)(gameWork + 0x23F8)) * 0xC) + 0x2C]);
            }
        }
        work += 0x4C;
        remaining--;
    } while (remaining > 0);

    if (gGameStatusFlag & 0x10) {
        if (g_primFadeLevel[0] < 0xF0) {
            g_primFadeLevel[0] += 0x10;
        }
    } else if (g_primFadeLevel[0] >= 0x10) {
        g_primFadeLevel[0] -= 0x10;
    }

    work = gFadeOverlayTileBuf;
    fadePtr = g_primFadeLevel;
    bufIndex = *(u8 *)(gameWork + 0x23F8);
    bufIndex <<= 4;
    fade = *fadePtr;
    *(u8 *)(work + bufIndex + 0x24) = fade;
    *(u8 *)(work + bufIndex + 0x25) = fade;
    *(u8 *)(work + bufIndex + 0x26) = fade;
    *(u8 *)(work + bufIndex + 4) = fade;
    *(u8 *)(work + bufIndex + 5) = fade;
    D_8009DB6E[bufIndex] = fade;

    if (!(gSysFlag & 0x4000) && (*fadePtr != 0)) {
        addPrimitive((u8 *)*(s32 *)(gameWork + 0x40) + 0x10, work + ((*(u8 *)(gameWork + 0x23F8)) << 4));
        prim = work + 0x20;
        addPrimitive((u8 *)*(s32 *)(gameWork + 0x40) + 0x10, prim + ((*(u8 *)(gameWork + 0x23F8)) << 4));
        addPrimitive((u8 *)*(s32 *)(gameWork + 0x40) + 0x10, (u8 *)gStatusScreenWork + 0x70);
    }
}
