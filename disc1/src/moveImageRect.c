extern s32 gMoveImageName;
typedef struct {
    s32 pad0[2];
    s32 (*func)(s32, s32 *, s32, s32);
    s32 pad0C[3];
    s32 driverArg;
} GpuDriverEntry;

extern GpuDriverEntry *pGpuJumpTable;
/* Aliases of gGpuWorkArea.srcXY/dstXY/wh, kept from the original layout. */
extern s32 D_800B27B0;
extern s32 D_800B27B4;
extern s32 D_800B27B8;

void checkRect(s32 *name, void *rect);

typedef struct { s16 x; s16 y; s16 w; s16 h; } RECT;

typedef struct {
    u8 pad00[0x14];
    s32 cmd0;
    s32 cmd1;
    s32 srcXY;
    s32 dstXY;
    s32 wh;
} GpuImageWork;
extern GpuImageWork gGpuWorkArea;

/**
 * Queues a GPU image transfer for a RECT: validates the rectangle, packs the source
 * x/y and width/height plus the destination x/y into the GPU work area, and dispatches
 * it through the GPU driver jump table. Returns the driver result, or -1 when the
 * rectangle is empty.
 */
s32 moveImageRect(RECT *rect, s32 dstX, s32 dstY) {
    checkRect(&gMoveImageName, rect);
    if (rect->w == 0) {
        return -1;
    }
    if (rect->h != 0) {
        gGpuWorkArea.srcXY = *(s32 *)rect;
        gGpuWorkArea.dstXY = (dstY << 16) | (dstX & 0xFFFF);
        gGpuWorkArea.wh = *(s32 *)&rect->w;
        return pGpuJumpTable->func(pGpuJumpTable->driverArg, &gGpuWorkArea.cmd0, 0x14, 0);
    }
    return -1;
}
