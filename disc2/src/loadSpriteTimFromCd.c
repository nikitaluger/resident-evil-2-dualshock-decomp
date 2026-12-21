/* identical to loadSpriteTimFromCd in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u16 gSpriteCdSectorTable[];
extern u8 gSpriteTexPage;
extern u8 gSpriteTexClut;
extern u8 D_800D0324[];
extern s32 D_80198008;
extern s32 D_8019800C;
extern u8 D_80011B28;
void cdReadSectors(u16 arg0, u8 *arg1, s32 arg2, u8 *arg3);
void loadTimImage(u32 *arg0, s32 arg1);
void prepareSpritePrimitive(s32 arg0);

/* Loads a sprite TIM image from CD for an actor: reads sectors via cdReadSectors, parses the offset table, sets sprite pointers, then builds the GPU primitive via loadTimImage and prepareSpritePrimitive. */ void loadSpriteTimFromCd(register u8 *pEm) {
    register u8 *bufTop;
    u8 *pTbl;
    u32 *pBase;
    u32 unusedSlot[6];
    s32 tempA1;
    s32 tempA2;

    (void)unusedSlot;
    bufTop = (u8 *)0x80198000;
    cdReadSectors(gSpriteCdSectorTable[pEm[8]], bufTop, 1, &D_80011B28);
    tempA2 = *(s32 *)bufTop;
    pTbl = bufTop + tempA2;
    tempA1 = 1;
    pEm[0x105] = tempA1;
    pEm[0x104] = 0x17;
    pBase = (u32 *)(0x801CD414 + *(s32 *)(tempA2 + 0x80198008));
    *(u32 *)(pEm + 0x14) = (u32)(pBase + 3);
    *(u32 *)(pEm + 0x1C) = (u32)(pBase + 10);
    gSpriteTexClut = tempA1;
    gSpriteTexPage = 0x17;
    loadTimImage((u32 *)(bufTop + *(s32 *)(tempA2 + 0x8019800C)), tempA1);
    prepareSpritePrimitive(0);
}
