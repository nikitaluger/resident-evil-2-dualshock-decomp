extern s32 scaResolveRectAxisCollision(S_func_8004C858_arg0 *arg0, s32 arg1, S_func_8004C858_arg2 *arg2);
int abs(int);

/**
 * Resolves a collision between an actor and an axis-aligned rectangle in the XZ plane along the
 * diagonal to a rectangle corner: when the actor is inside it pushes the actor out (clamped to 400
 * units) and otherwise restores the last valid position. Returns 1 when a resolution happened and 0
 * when the actor is outside the rectangle.
 */
s32 scaResolveRectDiagonalCollision(ScaCollisionWork *pActor, s32 radius, ScaRect *pRect) {
    s32 diag;
    s32 cornerX1;
    s32 cornerX0;
    s32 cornerZ1;
    s32 cornerZ0;
    s32 cross;
    s32 emX;
    s32 emZ;
    s32 pushX;
    s32 pushZ;
    s32 tX;

    emX = pActor->unk_84;
    emZ = pActor->unk_8C;
    diag = (-(radius * 2) - pRect->unk_06) * (emX - (pRect->unk_00 - radius));
    diag /= pRect->unk_04 + radius * 2;

    if (diag < emZ - (pRect->unk_06 + pRect->unk_02)) {
        cornerX0 = (s16)(pRect->unk_00 / 18);
        cornerZ0 = (pRect->unk_06 + pRect->unk_02) / 18;
        cornerX1 = (pRect->unk_04 + pRect->unk_00) / 18;
        cornerZ1 = (s16)(pRect->unk_02 / 18);

        cross = (cornerZ1 - cornerZ0) * (pActor->unk_118 / 18) - (cornerX1 - cornerX0) * (pActor->unk_11A / 18) - cornerX0 * cornerZ1 + cornerX1 * cornerZ0;

        if (cross < 0) {
            if ((u32)(emX - pRect->unk_00) < pRect->unk_04 + radius &&
                (u32)(emZ - pRect->unk_02) < pRect->unk_06 + radius) {
                return scaResolveRectAxisCollision(pActor, radius, pRect);
            }

            return 1;
        }

        diag = emZ - (pRect->unk_06 + pRect->unk_02) - diag;
        tX = (pRect->unk_04 + radius) * diag / (pRect->unk_06 + radius);

        pushX = (tX * diag * diag) / (tX * tX + diag * diag);
        pushZ = (tX * tX * diag) / (tX * tX + diag * diag);

        if (abs(pushX) > 400) {
            goto old2;
        }
        if (abs(pushZ) > 400) {
            goto old2;
        }

        pActor->unk_84 = emX - pushX;
        pActor->unk_8C -= pushZ;

        cross = (emX / 18 - cornerX0) * (cornerZ1 - cornerZ0) - (emZ / 18 - cornerZ0) * (cornerX1 - cornerX0);

        if (cross < 0) {
            goto old2;
        }
        return 1;

old2:
        pActor->unk_84 = (s32)pActor->unk_118;
        pActor->unk_8C = (s32)pActor->unk_11A;
        return 1;
    }

    return 0;
}
