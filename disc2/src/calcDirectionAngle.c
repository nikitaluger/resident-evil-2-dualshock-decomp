/* identical to func_8005CDA4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
s32 atan12(s32);                             /* extern */

/**
 * Computes the direction angle (in 4096-parts circle units) from one point to another using atan12,
 * handling the dx=0 axis cases.
 */
s32 calcDirectionAngle(s32 x0, s32 y0, s32 x1, s32 y1) {
    s32 dy;
    s32 dx;
    s32 ang;
    s32 axisAng;
    s32 quad;

    dx = x1 - x0;
    dy = y1 - y0;
    if (dx != 0) {
        do {
            ang = atan12((s32) (dy << 0xC) / dx);
        } while (0);
        quad = 0x1000;
        if (dx < 0) {
            quad = 0x800;
        }
        return (quad - ang) & 0xFFF;
    }
    axisAng = 0x400;
    if (dy > 0) {
        axisAng = 0xC00;
    }
    return axisAng;
}


