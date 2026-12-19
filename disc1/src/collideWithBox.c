extern s32 scaResolveRectAxisCollision(S_func_8004C858_arg0 *arg0, s32 arg1, S_func_8004C858_arg2 *arg2);
int abs(int);

/**
 * Collision test for an entity position against an axis-aligned box (x, z, width, depth) with radius
 * R. When the entity crosses the box edge it projects the position back onto the boundary and writes
 * it to pEm; returns 0 if there is no overlap, 1 if a collision was handled, or the result of
 * scaResolveRectAxisCollision when the entity is inside the box.
 */
s32 collideWithBox(S_func_8004C858_arg0 *pEm, s32 R, S_func_8004C858_arg2 *pT_xz) {
    register s32 dist;
    register s32 cross;
    register s32 X1;
    register s32 X0;
    register s32 Y1;
    register s32 Y0;
    register s32 Pos_x;
    register s32 Pos_z;
    register s16 Wx;
    register s16 Dz;
    register s32 Px;
    register s32 Pz;
    register s32 Tx;

    Pos_x = pEm->unk_84;
    Pos_z = pEm->unk_8C;
    Wx = pT_xz->unk_04 + pT_xz->unk_00;
    Dz = pT_xz->unk_06 + pT_xz->unk_02;

    dist = (Dz + R - pT_xz->unk_02) * (Pos_x - (pT_xz->unk_00 - R));
    dist /= Wx - (pT_xz->unk_00 - R);

    if (Pos_z - pT_xz->unk_02 < dist) {
        X0 = (s16)(pT_xz->unk_00 / 18);
        Y0 = (s16)(pT_xz->unk_02 / 18);
        X1 = (s16)(Wx / 18);
        Y1 = (s16)(Dz / 18);

        cross = (Y1 - Y0) * (pEm->unk_118 / 18) - (X1 - X0) * (pEm->unk_11A / 18) - X0 * Y1 + X1 * Y0;

        if (cross > 0) {
            if ((u32)(Pos_x - pT_xz->unk_00) < pT_xz->unk_04 + R &&
                (u32)(Pos_z - (pT_xz->unk_02 - R)) < pT_xz->unk_06 + R) {
                return scaResolveRectAxisCollision(pEm, R, pT_xz);
            }

            return 1;
        }

        dist = Pos_z - pT_xz->unk_02 - dist;
        Tx = (Wx - (pT_xz->unk_00 - R)) * dist / (Dz + R - pT_xz->unk_02);

        Px = (Tx * dist * dist) / (Tx * Tx + dist * dist);
        Pz = (Tx * Tx * dist) / (Tx * Tx + dist * dist);

        if (abs(Px) > 400) {
            goto old2;
        }
        if (abs(Pz) > 400) {
            goto old2;
        }

        pEm->unk_84 = Pos_x + Px;
        pEm->unk_8C -= Pz;

        cross = (Pos_x / 18 - X0) * (Y1 - Y0) - (Pos_z / 18 - Y0) * (X1 - X0);

        if (cross > 0) {
            goto old2;
        }
        return 1;
old2:
        pEm->unk_84 = (s32)pEm->unk_118;
        pEm->unk_8C = (s32)pEm->unk_11A;
        return 1;
    }

    return 0;
}
