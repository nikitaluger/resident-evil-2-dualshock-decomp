/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
s32 atanFixed(s32);                             /* extern */

/**
 * Returns the direction angle of the 2D vector from (x0,y0) to (x1,y1) in the game's 12-bit angle
 * units (0x1000 = full turn). The atan of the slope is mirrored into the correct quadrant; when dx is
 * zero it returns the straight up/down angle instead.
 */
s32 Snd_se_dir_ck(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 dy;
    s32 dx;
    s32 atan;
    s32 straightBase;
    s32 quadrantBase;

    dx = arg2 - arg0;
    dy = arg3 - arg1;
    if (dx != 0) {
        do {
            atan = atanFixed((s32) (dy << 0xC) / dx);
        } while (0);
        quadrantBase = 0x1000;
        if (dx < 0) {
            quadrantBase = 0x800;
        }
        return (quadrantBase - atan) & 0xFFF;
    }
    straightBase = 0x400;
    if (dy > 0) {
        straightBase = 0xC00;
    }
    return straightBase;
}


