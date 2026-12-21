/* identical to func_800503BC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
/**
 * Classifies which side region a point falls into relative to a rectangle by comparing the two axes
 * with a scaled cross term. Returns a region code 0-3.
 */
s32 getRectRegionCode(s32 posA, s32 posB, s32 rectA, s32 rectB, s32 sizeA, s32 sizeB) {
    s32 scaledA;
    s32 region;

    scaledA = (s32) (sizeB * (posA - rectA)) / sizeA;
    region = 0;
    if (scaledA < (posB - rectB)) {
        region = 2;
        if (-scaledA < (posB - (rectB + sizeB))) {
            region = 3;
        }
    } else if (-scaledA > (posB - (rectB + sizeB))) {
        region = 1;
    }
    return region;
}


