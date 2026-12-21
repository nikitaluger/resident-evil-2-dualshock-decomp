extern s32 scaResolveRectAxisCollision(ScaCollisionWork *actor, s32 radius, ScaRect *rect);
int abs(int);

/**
 * Corner collision check for a SCA collision actor against an axis-aligned rectangle.
 * The actor is a circle of radius `radius` at (unk_84, unk_8C); when it is in the corner region
 * on one side of a rectangle diagonal, the position is projected back onto the edge and stored,
 * unless the push exceeds 400 units or lands on the wrong side of the diagonal, in which case
 * the actor's center (unk_118, unk_11A) is restored. If the actor is inside the rectangle the
 * axis resolver scaResolveRectAxisCollision is used instead.
 * Returns 0 when the actor is outside this corner region, 1 when the position was handled.
 */
s32 scaResolveRectCornerCollision(ScaCollisionWork *actor, s32 radius, ScaRect *rect) {
    register s32 diagZ;
    register s32 side;
    register s32 cellRight;
    register s32 cellLeft;
    register s32 cellBottom;
    register s32 cellTop;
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

    diagZ = (rectBottom + radius - rect->unk_02) * (posX - (rect->unk_00 - radius));
    diagZ /= rectRight - (rect->unk_00 - radius);

    if (posZ - rect->unk_02 < diagZ) {
        cellLeft = (s16)(rect->unk_00 / 18);
        cellTop = (s16)(rect->unk_02 / 18);
        cellRight = (s16)(rectRight / 18);
        cellBottom = (s16)(rectBottom / 18);

        side = (cellBottom - cellTop) * (actor->unk_118 / 18) - (cellRight - cellLeft) * (actor->unk_11A / 18) -
               cellLeft * cellBottom + cellRight * cellTop;

        if (side > 0) {
            if ((u32)(posX - rect->unk_00) < rect->unk_04 + radius &&
                (u32)(posZ - (rect->unk_02 - radius)) < rect->unk_06 + radius) {
                return scaResolveRectAxisCollision(actor, radius, rect);
            }

            return 1;
        }

        diagZ = posZ - rect->unk_02 - diagZ;
        scale = (rectRight - (rect->unk_00 - radius)) * diagZ / (rectBottom + radius - rect->unk_02);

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

        if (side > 0) {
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
