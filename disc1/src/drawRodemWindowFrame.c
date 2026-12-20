extern u8 gCbufId[];
extern s32 *gRodemWorkBuf;
void initLineF2(void *);
void addPrimToList(void *, void *);

typedef struct {
    u32 tag;
    u8 r0;
    u8 g0;
    u8 b0;
    u8 code;
    s16 x0;
    s16 y0;
    s16 x1;
    s16 y1;
} LINE_F2;

typedef struct {
    u8 pad0[0x5360];
    LINE_F2 lines[2][4];
} COM_WORK;

/**
 * Draws the frame of the Rodem terminal window as four white LINE_F2 primitives
 * (top, bottom, left, right) for the rectangle (left, top)-(right, bottom).
 * It fills the line buffer for the current double-buffer id, initializes each
 * primitive and links it into the ordering table.
 */
void drawRodemWindowFrame(s16 left, s16 top, s16 right, s16 bottom) {
    COM_WORK *com;
    u32 bufId;
    s32 i;
    LINE_F2 *line;

    com = (COM_WORK *) gRodemWorkBuf;
    bufId = gCbufId[0];
    line = com->lines[bufId];
    for (i = 0; i < 4; i++) {
        *(u32 *) &line[i].r0 = 0x00FFFFFF;
    }
    line[0].x0 = left;
    line[0].x1 = right;
    line[1].x0 = left;
    line[1].x1 = right;
    line[2].x0 = left;
    line[2].x1 = left;
    line[3].x0 = right;
    line[3].x1 = right;
    line[0].y0 = top;
    line[0].y1 = top;
    line[1].y0 = bottom;
    line[1].y1 = bottom;
    line[2].y0 = top;
    line[2].y1 = bottom;
    line[3].y0 = top;
    line[3].y1 = bottom;
    for (i = 3; i >= 0; i--) {
        initLineF2(&com->lines[gCbufId[0]][i]);
        addPrimToList((void *) ((u8 *) gCbufId - 0x23B4 + (gCbufId[0] << 12)), &com->lines[gCbufId[0]][i]);
    }
}
