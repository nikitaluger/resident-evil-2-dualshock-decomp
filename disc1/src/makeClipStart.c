typedef unsigned long u_long;
typedef unsigned char u_char;
struct GpuScreenInfo { u_char version; u_char b1; u_char level; u_char reverse; short w; short h; };
extern u_char gGpuScreenInfo;
#define info (*(struct GpuScreenInfo *)&gGpuScreenInfo)
#define CLAMP(value, low, high) value < low ? low : (value > high ? high : value)
/**
 * Builds a GPU clip-start drawing command from screen coordinates, clamping them to the screen size.
 */
u_long makeClipStart(short x, short y) {
    x = CLAMP(x, 0, info.w - 1);
    y = CLAMP(y, 0, info.h - 1);
    if (info.version == 1 || info.version == 2) {
        return 0xE3000000 | ((y & 0xFFF) << 12) | (x & 0xFFF);
    } else {
        return 0xE3000000 | ((y & 0x3FF) << 10) | (x & 0x3FF);
    }
}
