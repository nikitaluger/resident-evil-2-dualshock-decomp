/* identical to func_8004ED84 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
u32 isqrt(s32 arg0);

/**
 * Checks whether a circular test area overlaps a square SCA collision entry.
 * Returns non-zero when the distance between centres is less than the combined radius.
 */
u32 scaCheckCircle(s32 *pos, s32 radius, ScaArea *area) {
    s32 halfSize;
    s32 deltaX;
    s32 deltaZ;
    s32 dist;
    s32 limit;

    halfSize = area->w >> 1;
    deltaX = pos[0] - (area->x + halfSize);
    deltaZ = pos[2] - (area->z + halfSize);
    limit = halfSize + radius;
    dist = isqrt(deltaX * deltaX + deltaZ * deltaZ);
    return 0 < limit - dist;
}
