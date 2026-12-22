/* identical to func_8008F31C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s16 g_atanTable[];

/* atan2(y, x) using a fixed-point lookup table; returns angle in 4096-angle units where 0x1000 = 360 degrees. */ s32 ratan2(s32 y, s32 x) {
    s32 var_v0;
    s32 angle;
    s32 ax;
    s32 ay;
    s32 yNeg;
    s32 xNeg;
    s32 yOverX;
    s32 xOverY;

    ax = y;
    ay = x;
    yNeg = 0;
    xNeg = 0;
    if (ay < 0) {
        yNeg = 1;
        ay = -ay;
    }
    if (ax < 0) {
        xNeg = 1;
        ax = -ax;
    }
    if ((ay == 0) && (ax == 0)) {
        return 0;
    }
    if (ax < ay) {
        if (ax & 0x7FE00000) {
            yOverX = ax / (ay >> 0xA);
        } else {
            yOverX = (ax << 0xA) / ay;
        }
        angle = g_atanTable[yOverX];
    } else {
        if (ay & 0x7FE00000) {
            xOverY = ay / (ax >> 0xA);
        } else {
            xOverY = (ay << 0xA) / ax;
        }
        angle = 0x400 - g_atanTable[xOverY];
    }
    if (yNeg != 0) {
        angle = 0x800 - angle;
    }
    if (xNeg != 0) {
        angle = -angle;
    }
    return angle;
}
