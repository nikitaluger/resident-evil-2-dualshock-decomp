typedef struct {
    s32 pad0[2];
    s32 (*func)(s32, s32 *, s32, s32);
    s32 pad0C[3];
    s32 f18;
} S_disp;

extern S_disp *gGpuJumpTable;
extern s32 D_800125D8;
extern s32 g_moveImageSrcXY;
extern s32 gpuMoveImageDstXY;
extern s32 g_moveImagePacketWH;

void checkRect(s32 *arg0, void *arg1);

typedef struct { s16 x; s16 y; s16 w; s16 h; } RECT;

typedef struct { u8 pad00[0x14]; s32 f14; s32 f18; s32 xy0; s32 xy1; s32 xy2; } WORK;
extern WORK gpuScreenHeights;

/**
 * Issues a GPU MoveImage command to copy a screen rectangle to the given destination coordinates.
 * Returns -1 for an invalid or empty rectangle.
 */
s32 moveImageRect(RECT *rect, s32 dstX, s32 dstY) {
    checkRect(&D_800125D8, rect);
    if (rect->w == 0) {
        return -1;
    }
    if (rect->h != 0) {
        gpuScreenHeights.xy0 = *(s32 *)rect;
        gpuScreenHeights.xy1 = (dstY << 16) | (dstX & 0xFFFF);
        gpuScreenHeights.xy2 = *(s32 *)&rect->w;
        return gGpuJumpTable->func(gGpuJumpTable->f18, &gpuScreenHeights.f14, 0x14, 0);
    }
    return -1;
}
