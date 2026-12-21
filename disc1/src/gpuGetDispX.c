typedef unsigned long u_long; typedef unsigned char u_char;
typedef struct { short x,y,w,h; } RECT;
typedef struct { RECT disp; RECT screen; u_char isinter, isrgb24, pad0, pad1; } DISPENV;

/* Debug display settings at gGpuScreenInfo: layout version, an unknown byte,
   verbosity level, horizontal-flip flag and the virtual screen size. */
typedef struct {
    u_char version;
    u_char b1;
    u_char level;
    u_char reverse;
    short w;
    short h;
} GpuScreenInfo;
extern u_char gGpuScreenInfo;
#define gpuInfo (*(GpuScreenInfo *)&gGpuScreenInfo)

/**
 * Returns the display X origin of a DISPENV adjusted for the debug screen
 * layout: version 1 uses the raw origin (or mirrors it around 0x400 when the
 * screen is flipped), version 2 halves it, and any other version returns it
 * unchanged.
 */
u_long gpuGetDispX(DISPENV* dispEnv) {
    switch (gpuInfo.version) {
    case 1:
        return gpuInfo.reverse ? 0x400 - dispEnv->disp.x - dispEnv->disp.w : dispEnv->disp.x;
    case 2:
        return gpuInfo.reverse ? 0x400 - dispEnv->disp.x - (dispEnv->disp.w / 2) : dispEnv->disp.x / 2;
    default:
        return dispEnv->disp.x;
    }
}
