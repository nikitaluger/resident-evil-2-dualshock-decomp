extern void resetCallback(void);
extern void memset(s8 *arg0, s8 arg1, s32 arg2);
extern s8 initGpuMode(s32 arg0);
extern void func_8009565C(s32 arg0);
extern void biosPrintf(void *arg0, void *arg1, void *arg2);

extern u8 D_800124C0[];
extern u8 D_800124E0[];
extern u8 gpuJumpTable[];
extern void *gGpuJumpTable;
extern void (*g_gpuDebugPrintf)(void *, s32);
extern u8 gGpuEnv[];
extern u8 gGraphQueueMode;
extern u8 gDebugLevel;
extern s16 g_screenWidth;
extern s16 g_screenHeight;
extern s32 gpuScreenWidths[];
extern s32 gpuScreenHeights[];

typedef struct {
    u8 pad[0x34];
    s32 (*fn)(s32);
} D_800B26F8_t;

/**
 * Psy-Q GPU library ResetGraph.  For the reset modes (0, 3 and 5) it clears
 * and reinitializes the GPU environment, programs the GPU and DMA for the
 * display mode, records the selected video mode and its screen dimensions and
 * returns that mode; any other mode is forwarded to the GPU jump table.
 */
int resetGraph(s32 mode) {
    s32 tmp;
    u8 videoMode;

    tmp = mode & 7;
    if (tmp == 3) goto block_6;
    if (tmp >= 4) goto block_4;
    if (tmp == 0) goto block_6;
    goto block_8;
block_4:
    if (tmp == 5) goto block_7;
    goto block_8;
block_6:
    biosPrintf(&D_800124C0, &gpuJumpTable, &gGpuEnv);
block_7:
    memset(&gGpuEnv[0], 0, 0x80);
    resetCallback();
    func_8009565C((s32)gGpuJumpTable & 0xFFFFFF);
    videoMode = initGpuMode(mode);
    gGpuEnv[0] = videoMode;
    gGraphQueueMode = 1;
    tmp = *(s32 *)((u8 *)gpuScreenWidths + (videoMode << 2));
    g_screenWidth = tmp;
    g_screenHeight = *(s32 *)((u8 *)gpuScreenHeights + (videoMode << 2));
    memset(&gGpuEnv[0x10], -1, 0x5C);
    memset(&gGpuEnv[0x6C], -1, 0x14);
    return gGpuEnv[0];
block_8:
    if (gDebugLevel >= 2) {
        g_gpuDebugPrintf(&D_800124E0, mode);
    }
    return ((D_800B26F8_t *)gGpuJumpTable)->fn(1);
}
