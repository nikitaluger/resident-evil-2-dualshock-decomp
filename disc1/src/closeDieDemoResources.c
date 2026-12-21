extern s32 gSystemFlg[];
extern s32 dieDemo;
void closeBgmAndVabs(s32 *);
void releaseCdAsyncSlot(void);
/* Shuts down demo (cutscene) CD/audio resources: clears dieDemo+0x1B6, masks off CD-related bits (0x100, 0x10000000, 0x40000000, 0x80000000) in gSystemFlg, then calls closeBgmAndVabs and releaseCdAsyncSlot. */ void closeDieDemoResources(void) {
    s32 *sysFlagsPtr;
    s32 maskCDBits1;
    s32 maskCDBits2;
    s32 newFlags;
    maskCDBits1 = 0xFFEFFFFF;
    maskCDBits2 = 0xBFFFFFFF;
    sysFlagsPtr = gSystemFlg;
    *(s16 *)((u8 *)&dieDemo + 0x1B6) = 0;
    newFlags = *sysFlagsPtr & ~0x100;
    newFlags &= maskCDBits1;
    newFlags &= maskCDBits2;
    *sysFlagsPtr = newFlags;
    closeBgmAndVabs(sysFlagsPtr);
    releaseCdAsyncSlot();
}
