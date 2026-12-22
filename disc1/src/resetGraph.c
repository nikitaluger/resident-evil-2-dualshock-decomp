extern void ResetCallback(void);
extern void fillBytes(s8 *arg0, s8 arg1, s32 arg2);
extern s8 setGpuMode(s32 arg0);
extern void GPU_cw(s32 arg0);
extern void biosA0Printf(void *arg0, void *arg1, void *arg2);

extern u8 resetGraphInfoFormat[];
extern u8 resetGraphModeFormat[];
extern u8 gpuJumpTable[];
extern void *pGpuDevice;
extern void (*gGpuPrintf)(void *, s32);
extern u8 gGpuScreenInfo[];
extern u8 gGrapQue;
extern u8 gDebugPrintLevel;
extern s16 gGpuScreenW;
extern s16 gGpuScreenH;
extern s32 gGpuScreenWidthTable[];
extern s32 gGpuWorkArea[];

typedef struct {
    u8 pad[0x34];
    s32 (*fn)(s32);
} GpuJumpTable;

/** Resets the GPU for a video mode: logs the reset for modes 0 and 3, reinitialises the
 *  graphics environment and screen tables, and falls back to the default GPU driver
 *  entry for unsupported modes. Returns the resulting screen mode index. */
int resetGraph(s32 mode) {
    s32 temp_v1;
    u8 modeIndex;

    temp_v1 = mode & 7;
    if (temp_v1 == 3) goto block_6;
    if (temp_v1 >= 4) goto block_4;
    if (temp_v1 == 0) goto block_6;
    goto block_8;
block_4:
    if (temp_v1 == 5) goto block_7;
    goto block_8;
block_6:
    biosA0Printf(&resetGraphInfoFormat, &gpuJumpTable, &gGpuScreenInfo);
block_7:
    fillBytes(&gGpuScreenInfo[0], 0, 0x80);
    ResetCallback();
    GPU_cw((s32)pGpuDevice & 0xFFFFFF);
    modeIndex = setGpuMode(mode);
    gGpuScreenInfo[0] = modeIndex;
    gGrapQue = 1;
    temp_v1 = *(s32 *)((u8 *)gGpuScreenWidthTable + (modeIndex << 2));
    gGpuScreenW = temp_v1;
    gGpuScreenH = *(s32 *)((u8 *)gGpuWorkArea + (modeIndex << 2));
    fillBytes(&gGpuScreenInfo[0x10], -1, 0x5C);
    fillBytes(&gGpuScreenInfo[0x6C], -1, 0x14);
    return gGpuScreenInfo[0];
block_8:
    if (gDebugPrintLevel >= 2) {
        gGpuPrintf(&resetGraphModeFormat, mode);
    }
    return ((GpuJumpTable *)pGpuDevice)->fn(1);
}
