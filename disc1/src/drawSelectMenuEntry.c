void drawAttenuatedMarker(s32 arg0, void *arg1);
void SetColorMatrix(void *arg0);

extern u8 gAttenuatedMarkerTable[];
extern s32 gLightMatrix[];
extern s32 gColorMatrix[];
extern u8 readMemoryCardFile;
extern u8 readMemoryCardDirectory;
extern void (*checkMemoryCardFormat[])(void *, void *);

typedef struct { s32 w[8]; } Blk;

typedef struct {
    u8 pad0[4];
    u8 Entry_no;      /* 0x04: index into the select entry table */
    u8 pad5[0x33];
    s32 Pos_x;        /* 0x38 */
    s32 Pos_y;        /* 0x3C */
    s32 Pos_z;        /* 0x40 */
    u8 pad44[0x154];
    s32 Draw_work;    /* 0x198: base of the draw work */
} S_selectWork;

typedef struct {
    s32 Func_no;      /* 0x00: index into the entry draw function table */
    u8 pad4[4];
    s16 Pos_x;        /* 0x08 */
    s16 Pos_y;        /* 0x0A */
    s16 Pos_z;        /* 0x0C */
    u8 padE[2];
} S_selectEntry;

/**
 * Draws one entry of the select menu: calls the entry's own draw function, stores
 * the entry's screen position (the work position shifted by a fixed offset), draws
 * the attenuated marker, and loads the entry's color and light matrices from the
 * tables that follow the neighbouring functions.
 */
void drawSelectMenuEntry(S_selectWork *arg0) {
    S_selectEntry *entry;
    u8 *pColorTbl;

    entry = (S_selectEntry *)(gAttenuatedMarkerTable + arg0->Entry_no * 0x10);
    checkMemoryCardFormat[entry->Func_no](arg0, entry);
    entry->Pos_x = arg0->Pos_x + 0x4B0;
    entry->Pos_y = arg0->Pos_y - 0x3E8;
    entry->Pos_z = arg0->Pos_z;
    drawAttenuatedMarker(arg0->Draw_work + 0x5C, arg0);
    pColorTbl = (u8 *)&readMemoryCardDirectory + 0x5C;
    SetColorMatrix(pColorTbl + (arg0->Entry_no << 5));
    *(Blk *)gLightMatrix = *(Blk *)((u8 *)&readMemoryCardFile + 0xFC + (arg0->Entry_no << 5));
    *(Blk *)gColorMatrix = *(Blk *)(pColorTbl + (arg0->Entry_no << 5));
}
