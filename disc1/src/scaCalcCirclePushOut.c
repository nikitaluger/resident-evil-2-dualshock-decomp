s32 SquareRoot0(s32);

/**
 * Pushes an actor out of an SCA circle in the XZ plane. The circle radius is half the rect width plus
 * the given radius, centred on the rect's x/y; when the actor's fixed-point X/Z lies inside it, the
 * actor is moved outward along the centre-to-actor vector. Returns 1 when pushed, 0 when already
 * outside.
 */
s32 scaCalcCirclePushOut(void *actor, s32 radius, void *circle) {
    s32 dx2;
    s32 push;
    s32 dz;
    s32 dx;
    s32 dist;
    u32 halfW;

    halfW = *(u16 *)((s8 *)circle + 4) >> 1;
    dx = *(s32 *)((s8 *)actor + 0x84) - (*(s16 *)((s8 *)circle + 0) + halfW);
    dx2 = dx * dx;
    dz = *(s32 *)((s8 *)actor + 0x8C) - (*(s16 *)((s8 *)circle + 2) + halfW);
    push = halfW + radius;
    dist = SquareRoot0(dx2 + (dz * dz));
    push -= dist;
    if (push <= 0) {
        return 0;
    }
    *(s32 *)((s8 *)actor + 0x84) = *(s32 *)((s8 *)actor + 0x84) + (((dx + 8) * push) / dist);
    *(s32 *)((s8 *)actor + 0x8C) = *(s32 *)((s8 *)actor + 0x8C) + (((dz + 8) * push) / dist);
    return 1;
}
