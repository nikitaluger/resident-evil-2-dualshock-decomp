void updateSelectEntry(s32 arg0, void *arg1);
void setColorMatrix(void *arg0);

extern u8 gSaveScreenWork[];
extern s32 g_lightMatrix[];
extern s32 g_colorMatrix[];
extern u8 D_801C382C;
extern u8 D_801C394C;
extern void (*gSelectCameraData[])(void *, void *);

typedef struct { s32 w[8]; } Blk;

/* One entry of the select screen's entry table (0x10 bytes each). */
typedef struct {
    s32 callbackIndex; /* 0x00: index into the entry callback table */
    u8 scale;          /* 0x04 */
    u8 colorR;         /* 0x05 */
    u8 colorG;         /* 0x06 */
    u8 colorB;         /* 0x07 */
    s16 x;             /* 0x08: entry position */
    s16 y;             /* 0x0A */
    s16 z;             /* 0x0C */
    u16 radius;        /* 0x0E */
} SelectEntry;

/* Per-entry motion work driving the select screen. */
typedef struct {
    u8 pad0[4];
    u8 entryIndex;     /* 0x04: which select entry this work drives */
    u8 pad5[0x33];
    s32 posX;          /* 0x38: reference position */
    s32 posY;          /* 0x3C */
    s32 posZ;          /* 0x40 */
    u8 pad44[0x154];
    s32 posSrc;        /* 0x198: base of the eye position (Vec3 at +0x5C) */
} SelectMotionWork;

/**
 * Refreshes the select-screen entry driven by this motion work: runs the
 * entry's callback, copies the work's 3D position into the entry, updates the
 * entry's text, and reloads its colour matrix into the GTE and the software
 * colour/light matrix copies.
 */
void refreshSelectEntry(SelectMotionWork *work) {
    SelectEntry *entry;
    u8 *colorTable;

    entry = (SelectEntry *)(gSaveScreenWork + work->entryIndex * 0x10);
    gSelectCameraData[entry->callbackIndex](work, entry);
    entry->x = work->posX + 0x4B0;
    entry->y = work->posY - 0x3E8;
    entry->z = work->posZ;
    updateSelectEntry(work->posSrc + 0x5C, work);
    colorTable = (u8 *)&D_801C394C + 0x5C;
    setColorMatrix(colorTable + (work->entryIndex << 5));
    *(Blk *)g_lightMatrix = *(Blk *)((u8 *)&D_801C382C + 0xFC + (work->entryIndex << 5));
    *(Blk *)g_colorMatrix = *(Blk *)(colorTable + (work->entryIndex << 5));
}
