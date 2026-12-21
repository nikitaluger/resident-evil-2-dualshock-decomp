s32 randByte();
typedef struct {
    char pad0[2];
    u8 randBase;        /* 0x02: base added to the random frame index */
    char pad03[8];
    u8 frameStep;       /* 0x0B: per-step increment of the animation frame */
    char pad0C[6];
    u16 f12;            /* 0x12: copied to Be_flg */
    u16 f14;            /* 0x14: OR'd into f2A */
    u16 randMax;        /* 0x16: highest random frame index offset */
    u16 Be_flg;         /* 0x18: ESP bevel/active flags */
    char pad1A[5];
    u8 frameIndex;      /* 0x1F: current animation frame, indexes 24-byte headers */
    u8 frameId;         /* 0x20: id read from the selected frame entry */
    u8 randIndex;       /* 0x21: selected frame entry index */
    char pad22[8];
    u16 f2A;            /* 0x2A: extra flags */
    char pad2C[0x44];
    u8 *frameEntryTable; /* 0x70: 8-byte frame entries */
    s32 pad74;
    u8 *animHeaderTable; /* 0x78: 24-byte animation headers */
} Obj;

/* 24-byte animation header copied over the start of the ESP work. */
typedef struct { char bytes[24]; } EspAnimHeader;

extern Obj *gEspWork;

/**
 * Steps one ESP work's animation.  It applies the work's pending bevel and flag
 * bits, picks a random entry from the frame table, records that entry's id,
 * advances the animation frame and copies the matching 24-byte animation header
 * over the start of the work.
 */
void stepEspAnim(void) {
    u8 *entry;

    gEspWork->Be_flg = gEspWork->f12;
    gEspWork->f2A |= gEspWork->f14;
    gEspWork->randIndex = gEspWork->randBase + (randByte() % (gEspWork->randMax + 1));
    entry = gEspWork->frameEntryTable + gEspWork->randIndex * 8;
    gEspWork->frameId = entry[2];
    gEspWork->frameIndex += gEspWork->frameStep;
    *(EspAnimHeader *)gEspWork = *(EspAnimHeader *)(gEspWork->animHeaderTable + gEspWork->frameIndex * 24);
}
