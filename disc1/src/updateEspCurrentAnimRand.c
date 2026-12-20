s32 Rnd();
typedef struct {
    char pad0[2];
    u8 variantBase;
    char pad03[8];
    u8 frameStep;
    char pad0C[6];
    u16 animId;
    u16 animFlags;
    u16 variantCount;
    u16 prevAnimId;
    char pad1A[5];
    u8 frameIndex;
    u8 spriteId;
    u8 variantIndex;
    char pad22[8];
    u16 flags;
    char pad2C[0x44];
    u8 *variantTable;
    s32 pad74;
    u8 *frameTable;
} Obj;

typedef struct { u8 b[24]; } EspAnimHeader;

extern Obj *gEspCurrent;

/**
 * Advances the current ESP effect's animation: saves the frame's animation id,
 * merges its flag bits into the persistent flags, picks a random variant of the
 * frame (updating the sprite id from the variant table), advances the frame
 * index by the frame step and copies the next 24-byte animation header in.
 */
void updateEspCurrentAnimRand(void) {
    u8 *entry;

    gEspCurrent->prevAnimId = gEspCurrent->animId;
    gEspCurrent->flags |= gEspCurrent->animFlags;
    gEspCurrent->variantIndex = gEspCurrent->variantBase + (Rnd() % (gEspCurrent->variantCount + 1));
    entry = gEspCurrent->variantTable + gEspCurrent->variantIndex * 8;
    gEspCurrent->spriteId = entry[2];
    gEspCurrent->frameIndex += gEspCurrent->frameStep;
    *(EspAnimHeader *)gEspCurrent = *(EspAnimHeader *)(gEspCurrent->frameTable + gEspCurrent->frameIndex * 24);
}
