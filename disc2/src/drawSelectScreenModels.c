/** The four select-screen character works in gMotionWork (0x248 bytes each).
 *  Only the fields this drawing path touches are described: the enable flag, the
 *  select-entry index, the GTE matrix built from the entry angles, and the parts
 *  work that holds the model's part list and eye position. */
typedef struct SelectEntryWork {
    s32 beFlag;           /* 0x00: non-zero enables the entry */
    u8 entryIndex;        /* 0x04: index into the select entry table */
    u8 pad05[0x1F];        /* 0x05 */
    Matrix3x3 matrix;     /* 0x24: rotation matrix; t[0] at 0x38 is the position */
    u8 pad44[0x154];      /* 0x44 */
    s32 *pParts;          /* 0x198: parts work (part list, eye position at +0x5C) */
} SelectEntryWork;

/** Render work that sits 0x1AE4 bytes before gMotionWork.  Each frame it mirrors
 *  the entry being drawn so the GTE and the parts renderer read one block. */
typedef struct SelectRenderWork {
    SelectEntryWork *pWork;  /* 0x00: entry currently being drawn */
    u8 pad04[0x18E8];        /* 0x04 */
    Matrix3x3 matrix;        /* 0x18EC: copy of the entry matrix */
    u8 pad190C[0x154];       /* 0x190C */
    s32 *pParts;             /* 0x1A60: copy of the entry parts pointer */
} SelectRenderWork;

extern SelectEntryWork *gMotionWork[];

void refreshSelectEntry(SelectEntryWork *work);
void updateSelectEntryPose(SelectEntryWork *work);
void setStackToSpad(void);
void resetStackFromSpad(void);
void drawSelectEntryModel(SelectEntryWork *work, s32 *pParts, s32 beFlag, s32 *pPos);
void updateSelectScreenCursor(void);

/**
 * Draws the four character models on the select screen.  For each entry it
 * refreshes the entry (position, colour matrix), mirrors the matrix and parts
 * into the render work, updates the pose, then draws the model on the
 * scratchpad stack.  The cursor is updated once after all four entries.
 */
void drawSelectScreenModels(void) {
    SelectEntryWork *p;
    SelectRenderWork *b;
    u32 i;

    p = gMotionWork[0];
    i = 0;
    b = (SelectRenderWork *)((u8 *)gMotionWork - 0x1AE4);
    for (; i < 4; i++) {
        b->pWork = p;
        refreshSelectEntry(p);
        b->pParts = p->pParts;
        b->matrix = p->matrix;
        updateSelectEntryPose(p);
        setStackToSpad();
        drawSelectEntryModel(p, p->pParts, p->beFlag, &p->matrix.t[0]);
        resetStackFromSpad();
        p = (SelectEntryWork *)((u8 *)p + 0x248);
    }
    updateSelectScreenCursor();
}
