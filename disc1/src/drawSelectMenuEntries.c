extern u8 gCbufId[];
extern void checkMemoryCard(void);
void addPrimToList(u8 *arg0, u8 *arg1);

typedef struct SrcEntry {
    u16 unk_0;
    u16 unk_2;
    u8 unk_4;
    u8 unk_5;
} SrcEntry;

extern SrcEntry D_801C3A88[];

typedef struct DstEntry {
    u8 pad0[4];
    u8 unk_4;
    u8 unk_5;
    u8 unk_6;
    u8 pad7[5];
    u8 unk_C;
    u8 unk_D;
    u8 padE[2];
    u16 unk_10;
    u16 unk_12;
} DstEntry;

/**
 * Draws the six visible select-menu entry sprites: for each slot it looks up the sprite's texture/clut
 * data in the shared table, fills a primitive in the current display-list buffer and links it (plus a
 * second primitive) into the ordering table.
 */
void drawSelectMenuEntries(s8 *arg0) {
    s32 slot;
    s32 entryNo;
    u8 *cbufId;
    u8 *otBase;
    u8 *spritePtr;
    DstEntry *prim;
    u8 *work;
    u8 *prim2;
    u8 *spriteTable;
    u8 bufIndex;
    s32 color;

    slot = 0xC;
    color = 0x80;
    cbufId = gCbufId;
    otBase = gCbufId - 0x23B0;
    spriteTable = (u8 *)((u8 *)&checkMemoryCard + 0x78) + arg0[0x784] * 6;
    for (; (u32)(slot & 0xFF) < 0x12U; slot++) {
        entryNo = slot & 0xFF;
        spritePtr = (u8 *)(entryNo + (s32)spriteTable);
        if (spritePtr[-0xC] != 0xFF) {
            work = (u8 *)(arg0 + ((entryNo << 6) + 4));
            bufIndex = *cbufId;
            prim = (DstEntry *)(work + bufIndex * 0x14);
            prim->unk_6 = color;
            prim->unk_5 = color;
            prim->unk_4 = color;
            prim->unk_10 = D_801C3A88[spritePtr[-0xC]].unk_0;
            prim->unk_12 = D_801C3A88[spritePtr[-0xC]].unk_2;
            prim->unk_C = D_801C3A88[spritePtr[-0xC]].unk_4;
            prim->unk_D = D_801C3A88[spritePtr[-0xC]].unk_5;
            prim2 = work + (bufIndex * 0xC + 0x28);
            addPrimToList((u8 *)((*cbufId << 0xC) + (s32)otBase), (u8 *)prim);
            addPrimToList((u8 *)((*cbufId << 0xC) + (s32)otBase), prim2);
        }
    }
}
