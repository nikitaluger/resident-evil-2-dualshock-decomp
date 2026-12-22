/* identical to func_80045850 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 gGameStatusFlag[];
s32 randByte(void);
s32 espCall(s32 arg0, s16 arg1, void *arg2, s16 *arg3);
s32 advanceAnimationFrame(void *arg0, s32 arg1, s32 arg2, s32 arg3);

void triggerAnimFrameEffects(void *pObj, s32 arg1, s32 arg2, s32 effectFlags) {
    s16 effectPos[3];
    void *pSource;

    if (*(u8 *)((u8 *)pObj + 7) == 0) {
        *(u8 *)((u8 *)pObj + 7) = 1;
        *(s32 *)((u8 *)pObj + 0x14C) = 0xF0109;
    }
    if (*(s16 *)((u8 *)pObj + 0x10C) != 0) {
        pSource = *(void **)((u8 *)pObj + 0x198);
        effectPos[0] = 0;
        effectPos[1] = 0xC8;
        effectPos[2] = 0;
        if (*(s16 *)((u8 *)pObj + 0x10C) < (*(s32 *)((u8 *)pSource + 0x7C4) + 0x12C)) {
            espCall(((randByte() * 4) + 0x60C) | 0x1A000000, *(s16 *)((u8 *)pObj + 0x76), (u8 *)pSource + 0x7AC, effectPos);
        }
        pSource = *(void **)((u8 *)pObj + 0x198);
        if (*(s16 *)((u8 *)pObj + 0x10C) < (*(s32 *)((u8 *)pSource + 0x9C8) + 0x12C)) {
            espCall(((randByte() * 4) + 0x60C) | 0x1A000000, *(s16 *)((u8 *)pObj + 0x76), (u8 *)pSource + 0x9B0, effectPos);
        }
    }
    if (effectFlags & 8) {
        *(s16 *)((u8 *)pObj + 0x76) = (s16)((u16)*(s16 *)((u8 *)pObj + 0x76) - 0x40);
    }
    if (effectFlags & 2) {
        *(s16 *)((u8 *)pObj + 0x76) = (s16)((u16)*(s16 *)((u8 *)pObj + 0x76) + 0x40);
    }
    if (advanceAnimationFrame(pObj, arg1, arg2, 0x10100) != 0) {
        s32 *p = gGameStatusFlag;
        *(s32 *)((u8 *)pObj + 4) = 1;
        *(u8 *)((u8 *)pObj + 0x1C0) = (u8)(*(u8 *)((u8 *)pObj + 0x1C0) & 0xED);
        *p &= ~0x80;
    }
}
