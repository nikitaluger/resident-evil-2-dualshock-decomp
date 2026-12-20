/**
 * Classifies a 2D point against an axis-aligned rectangle using the rectangle's two diagonals, then
 * writes the edge coordinate (X or Z) of the matching side through outX/outZ. scaClipPositionToRect
 * uses it to push a position out of an SCA collision rectangle.
 */
u16 scaClipPointToRect(s32 pointX, s32 pointZ, s32 rectX, s32 rectZ, s32 rectW, s32 rectD, s32 *outX, s32 *outZ) {
    s32 slope;
    s32 edge;

    slope = rectD * (pointX - rectX) / rectW;
    edge = 0;
    if (slope < pointZ - rectZ) {
        edge = 2;
        if (-slope < pointZ - (rectZ + rectD)) {
            edge = 3;
        }
    } else if (-slope > pointZ - (rectZ + rectD)) {
        edge = 1;
    }
    switch (edge) {
    case 0:
        *outX = rectX + rectW;
        break;
    case 1:
        *outZ = rectZ;
        break;
    case 2:
        *outX = rectX;
        break;
    case 3:
        *outZ = rectZ + rectD;
        break;
    }
}
