extern s32 *pEnemy[];
extern u8 gPlayerEm[];
typedef struct { s32 w[8]; } Blk;
typedef struct { s32 *f0; u8 pad04[0x20]; Blk blk; u8 pad44[0x154]; s32 f198; } Entry;
typedef struct { s32 *f0; u8 pad04[0x18E8]; Blk blk; u8 pad190C[0x154]; s32 f1A60; } Base;
void drawSelectMenuEntry(Entry *e);
void selectMenuAimDispatch(Entry *e);
void spadSetStack(void);
void switchToSpadStack(void);
void drawSelectModelParts(Entry *e, s32 a1, s32 a2, s32 *a3);
void drawSelectMenuSprites(void);

/**
 * Draws the four select-menu model entries: copies entry state into the work base, renders each
 * entry with SPAD stack active, then draws the menu sprites.
 */
void drawSelectMenuModels(void) {
    Entry *entry;
    Base *work;
    u32 i;
    entry = (Entry *)pEnemy[0];
    i = 0;
    work = (Base *)((u8 *)pEnemy - 0x1AE4);
    for (; i < 4; i++) {
        work->f0 = (s32 *)entry;
        drawSelectMenuEntry(entry);
        work->f1A60 = entry->f198;
        work->blk = entry->blk;
        selectMenuAimDispatch(entry);
        spadSetStack();
        drawSelectModelParts(entry, entry->f198, entry->f0, &entry->blk.w[5]);
        switchToSpadStack();
        entry = (Entry *)((u8 *)entry + 0x248);
    }
    drawSelectMenuSprites();
}
