/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
/**
 * Classifies a 2D point against a rectangle: computes where the main diagonal sits in B at the point's
 * A coordinate and compares the point with both diagonals, returning 0..3 for the bottom, right, top
 * or left region.
 */
s32 getRectRegionCode(s32 pointA, s32 pointB, s32 rectA, s32 rectB, s32 sizeA, s32 sizeB) {
    s32 diagB;
    s32 region;

    diagB = (s32) (sizeB * (pointA - rectA)) / sizeA;
    region = 0;
    if (diagB < (pointB - rectB)) {
        region = 2;
        if (-diagB < (pointB - (rectB + sizeB))) {
            region = 3;
        }
    } else if (-diagB > (pointB - (rectB + sizeB))) {
        region = 1;
    }
    return region;
}


