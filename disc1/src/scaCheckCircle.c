u32 SquareRoot0(s32 arg0);

/**
 * Tests whether a 2D point lies inside a circle of radius `radius` centred on a square collision cell:
 * the cell's X/Z origin is the corner and its width gives the half extent, so the circle centre is the
 * cell centre. Returns 1 when the point is within the combined radius, else 0.
 */
u32 scaCheckCircle(s32 *pPos, s32 radius, u8 *pCell) {
    s32 halfW;
    s32 dx;
    s32 dz;
    s32 dist;
    s32 limit;

    halfW = *(u16 *)(pCell + 4) >> 1;
    dx = pPos[0] - (*(s16 *)(pCell + 0) + halfW);
    dz = pPos[2] - (*(s16 *)(pCell + 2) + halfW);
    limit = halfW + radius;
    dist = SquareRoot0(dx * dx + dz * dz);
    return 0 < limit - dist;
}
