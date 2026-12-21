typedef struct {
    s32 x;
    s32 y;
    s32 z;
} VEC;

typedef struct {
    u8 pad0[4];
    u8 idx;
} ARG;

typedef struct {
    /* 0x00 */ s32 f0;
    /* 0x04 */ u8 u4;
    /* 0x05 */ u8 colR;
    /* 0x06 */ u8 colG;
    /* 0x07 */ u8 colB;
    /* 0x08 */ s16 x;
    /* 0x0A */ s16 y;
    /* 0x0C */ s16 z;
    /* 0x0E */ u16 radius;
} ENTRY;

extern u8 gAttenuatedMarkerTable[];

void setupAttenuatedMarkerDraw(s32 arg0, s32 arg1, u8 *arg2);
s32 SquareRoot0(s32 arg0);
void Set_back_color(s32 arg0, s32 arg1, s32 arg2);

/**
 * Draws one distance-attenuated marker.
 *
 * Looks up the marker entry for arg->idx, computes the 2D offset of pos from
 * the entry's world position and its planar distance, then fades the entry's
 * colour by how much of the entry's radius is left. The offset and colour are
 * passed to setupAttenuatedMarkerDraw and the background is set to mid grey.
 */
void drawAttenuatedMarker(VEC *pos, ARG *arg) {
    ENTRY *entry;
    s32 delta[3];
    s8 color[3];
    s32 dx;
    s32 dy;
    s32 dz;
    s32 remain;
    u16 unused;

    entry = (ENTRY *)(gAttenuatedMarkerTable + arg->idx * 0x10);
    dx = (pos->x - entry->x) >> 4;
    delta[0] = dx;
    dy = (pos->y - entry->y) >> 4;
    delta[1] = dy;
    dz = (pos->z - entry->z) >> 4;
    delta[2] = dz;
    remain = (entry->radius >> 4) - SquareRoot0(dx * dx + dz * dz);
    if (remain < 0) {
        remain = 0;
    }
    if (entry->radius != 0) {
        color[0] = (s8)((s32)entry->colR * remain / (s32)(entry->radius >> 4));
        color[1] = (s8)((s32)entry->colG * remain / (s32)(entry->radius >> 4));
        color[2] = (s8)((s32)entry->colB * remain / (s32)(entry->radius >> 4));
    } else {
        *(s32 *)color = 0;
    }
    setupAttenuatedMarkerDraw(arg->idx, (s32)delta, (u8 *)color);
    Set_back_color(0x40, 0x40, 0x40);
}
