typedef unsigned long u_long;
typedef unsigned char u_char;
struct GpuScreenInfo { u_char version; u_char b1; u_char level; u_char reverse; short w; short h; };
extern u_char gGpuScreenInfo;
#define screenInfo (*(struct GpuScreenInfo *)&gGpuScreenInfo)
#define CLAMP(value, low, high) value < low ? low : (value > high ? high : value)
/**
 * Builds the GPU command that sets the bottom-right corner of the drawing/clip area:
 * clamps x and y to the screen, then encodes them in the 12-bit coordinate fields for
 * GPU versions 1-2 or the 11-bit fields otherwise. Returns the 0xE4 command word.
 */
u_long makeClipEnd(short x, short y) {
    x = CLAMP(x, 0, screenInfo.w - 1);
    y = CLAMP(y, 0, screenInfo.h - 1);
    if (screenInfo.version == 1 || screenInfo.version == 2) {
        return 0xE4000000 | ((y & 0xFFF) << 12) | (x & 0xFFF);
    } else {
        return 0xE4000000 | ((y & 0x3FF) << 10) | (x & 0x3FF);
    }
}
