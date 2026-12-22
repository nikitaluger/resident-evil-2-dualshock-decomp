/* adapted from similar verified C in loadSelectModelSprites in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
void drawSync(s32);
s32 loadSelectSpritePrimitive(s32);
s32 getSelectSpritePrimitive(s32);
void cdReadSectors(u16, s32 *, s32, void *);
void loadImage(void *, s32);
extern s32 gMcSearchNameBuf;
extern s8 gSelectCursor;
extern u8 func_801C3A98[];

/**
 * Loads the current select-screen character's sprite TIM from CD and emits the two GPU sprite
 * primitives for it: the model portrait positioned from the cursor, and the small texture strip beside
 * it, using the model's texture page and CLUT.
 */
void loadSelectModelSprites(void *arg0, s32 *arg1) {
    u8 timWork[0x18];
    void *pTim;

    cdReadSectors(*(u16 *)(&func_801C3A98[0x98 + gSelectCursor * 2]), arg1, 0, &gMcSearchNameBuf);
    loadSelectSpritePrimitive((s32)arg1 + *(s32 *)((u8 *)arg1 + *arg1 + 0xC));
    pTim = (void *)getSelectSpritePrimitive((s32)timWork);

    *(s16 *)(*(s32 *)((u8 *)pTim + 0xC) + 0) = (*(u8 *)((u8 *)arg0 + 0x104) << 6) - 0x39C;
    *(s16 *)(*(s32 *)((u8 *)pTim + 0xC) + 2) = 0xE0;
    *(s16 *)(*(s32 *)((u8 *)pTim + 0xC) + 4) = 0x1C;
    *(s16 *)(*(s32 *)((u8 *)pTim + 0xC) + 6) = 0x20;
    loadImage(*(void **)((u8 *)pTim + 0xC), *(s32 *)((u8 *)pTim + 0x10));
    drawSync(0);

    *(s16 *)(*(s32 *)((u8 *)pTim + 4) + 0) = 0xF0;
    *(s16 *)(*(s32 *)((u8 *)pTim + 4) + 2) = *(u8 *)((u8 *)arg0 + 0x105) + 0x1E1;
    *(s16 *)(*(s32 *)((u8 *)pTim + 4) + 4) = 0x10;
    loadImage(*(void **)((u8 *)pTim + 4), *(s32 *)((u8 *)pTim + 8));
    drawSync(0);
}
