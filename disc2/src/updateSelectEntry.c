typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec3;

typedef struct {
    u8 pad0[4];
    u8 idx;
} SelectArg;

typedef struct {
    /* 0x00 */ s32 callbackIndex;
    /* 0x04 */ u8 scale;
    /* 0x05 */ u8 colorR;
    /* 0x06 */ u8 colorG;
    /* 0x07 */ u8 colorB;
    /* 0x08 */ s16 x;
    /* 0x0A */ s16 y;
    /* 0x0C */ s16 z;
    /* 0x0E */ u16 radius;
} SelectEntry;

extern u8 gSaveScreenWork[];

void buildSelectEntryMatrices(s32 arg0, s32 arg1, u8 *arg2);
s32 isqrt(s32 arg0);
void setGteBackColor(s32 arg0, s32 arg1, s32 arg2);

/**
 * Updates one select-screen entry from a reference position: computes the
 * entry-relative offset, fades the entry's base colour by its horizontal
 * distance (clamped to the entry radius), hands the offset and colour to
 * buildSelectEntryMatrices to build the entry's matrix, and resets the GTE background
 * colour.
 */
void updateSelectEntry(Vec3 *pos, SelectArg *arg) {
    SelectEntry *entry;
    s32 offset[3];
    s8 color[3];
    s32 dx;
    s32 dy;
    s32 dz;
    s32 range;

    entry = (SelectEntry *)(gSaveScreenWork + arg->idx * 0x10);
    dx = (pos->x - entry->x) >> 4;
    offset[0] = dx;
    dy = (pos->y - entry->y) >> 4;
    offset[1] = dy;
    dz = (pos->z - entry->z) >> 4;
    offset[2] = dz;
    range = (entry->radius >> 4) - isqrt(dx * dx + dz * dz);
    if (range < 0) {
        range = 0;
    }
    if (entry->radius != 0) {
        color[0] = (s8)((s32)entry->colorR * range / (s32)(entry->radius >> 4));
        color[1] = (s8)((s32)entry->colorG * range / (s32)(entry->radius >> 4));
        color[2] = (s8)((s32)entry->colorB * range / (s32)(entry->radius >> 4));
    } else {
        *(s32 *)color = 0;
    }
    buildSelectEntryMatrices(arg->idx, (s32)offset, (u8 *)color);
    setGteBackColor(0x40, 0x40, 0x40);
}
