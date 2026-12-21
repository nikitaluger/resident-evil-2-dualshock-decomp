extern s32 scaResolveRectAxisCollision(S_func_8004C858_arg0 *arg0, s32 arg1, S_func_8004C858_arg2 *arg2);
int abs(int);

/**
 * Resolves collision between a SCA collision actor and a rectangle along one diagonal corner region.
 * Pushes the actor out diagonally when inside that region, falls back to the axis collision resolver
 * when overlapping the rect body, or restores the actor's previous position if the correction is too
 * large. Returns 1 when handled, 0 when the actor is outside this diagonal region.
 */
s32 scaCheckDiagonalRectCollision(ScaCollisionWork *actor, s32 radius, ScaRect *rect) {
    register s32 diagZ;
    register s32 cellRight;
    register s32 cellLeft;
    register s32 cellBottom;
    register s32 cellTop;
    register s32 side;
    register s32 posX;
    register s32 posZ;
    register s16 rectRight;
    register s16 rectBottom;
    register s32 pushX;
    register s32 pushZ;
    register s32 scale;

    posX = actor->unk_84;
    posZ = actor->unk_8C;
    rectRight = rect->unk_04 + rect->unk_00;
    rectBottom = rect->unk_06 + rect->unk_02;

    diagZ = (rectBottom - (rect->unk_02 - radius)) * (posX - rect->unk_00);
    diagZ /= rectRight + radius - rect->unk_00;

    if (diagZ < posZ - (rect->unk_02 - radius)) {
        cellLeft = (s16)(rect->unk_00 / 18);
        cellTop = (s16)(rect->unk_02 / 18);
        cellRight = (s16)(rectRight / 18);
        cellBottom = (s16)(rectBottom / 18);

        side = (cellBottom - cellTop) * (actor->unk_118 / 18) - (cellRight - cellLeft) * (actor->unk_11A / 18) -
              cellLeft * cellBottom + cellRight * cellTop;

        if (side < 0) {
            if ((u32)(posX - (rect->unk_00 - radius)) < rect->unk_04 + radius &&
                (u32)(posZ - rect->unk_02) < rect->unk_06 + radius) {
                return scaResolveRectAxisCollision(actor, radius, rect);
            }

            return 1;
        }

        diagZ = posZ - (rect->unk_02 - radius) - diagZ;
        scale = (rectRight + radius - rect->unk_00) * diagZ / (rectBottom - (rect->unk_02 - radius));

        pushX = (scale * diagZ * diagZ) / (scale * scale + diagZ * diagZ);
        pushZ = (scale * scale * diagZ) / (scale * scale + diagZ * diagZ);

        if (abs(pushX) > 400) {
            goto old2;
        }
        if (abs(pushZ) > 400) {
            goto old2;
        }

        actor->unk_84 = posX + pushX;
        actor->unk_8C -= pushZ;

        side = (posX / 18 - cellLeft) * (cellBottom - cellTop) - (posZ / 18 - cellTop) * (cellRight - cellLeft);

        if (side < 0) {
            goto old2;
        }
        return 1;
old2:
        actor->unk_84 = (s32)actor->unk_118;
        actor->unk_8C = (s32)actor->unk_11A;
        return 1;
    }

    return 0;
}
