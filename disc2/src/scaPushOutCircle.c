s32 isqrt(s32 value);

/**
 * Pushes an entity's collision point out of a circular obstacle.  The point at
 * pEm + 0x84/0x8C is measured against the circle's centre (pCircle->x/z plus
 * half its width); when it is closer than the circle radius plus `radius` it is
 * moved radially outward by the overlap.  Returns 1 if it moved the point, 0 if
 * the point was already clear.
 */
s32 scaPushOutCircle(void *pEm, s32 radius, ScaCircle *pCircle) {
    s32 dxSq;
    s32 overlap;
    s32 dz;
    s32 dx;
    s32 dist;
    u32 circleRadius;

    circleRadius = pCircle->w >> 1;
    dx = *(s32 *)((s8 *)pEm + 0x84) - (pCircle->x + circleRadius);
    dxSq = dx * dx;
    dz = *(s32 *)((s8 *)pEm + 0x8C) - (pCircle->z + circleRadius);
    overlap = circleRadius + radius;
    dist = isqrt(dxSq + (dz * dz));
    overlap -= dist;
    if (overlap <= 0) {
        return 0;
    }
    *(s32 *)((s8 *)pEm + 0x84) = *(s32 *)((s8 *)pEm + 0x84) + (((dx + 8) * overlap) / dist);
    *(s32 *)((s8 *)pEm + 0x8C) = *(s32 *)((s8 *)pEm + 0x8C) + (((dz + 8) * overlap) / dist);
    return 1;
}
