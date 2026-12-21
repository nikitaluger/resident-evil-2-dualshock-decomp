extern s32 scaResolveRectAxisCollision(S_func_8004C858_arg0 *arg0, s32 arg1, S_func_8004C858_arg2 *arg2);
int abs(int);

/**
 * Resolves entity collision against the far corner of an expanded SCA box.
 * Projects the entity back onto the box boundary when needed, restores the previous position if the
 * projection is too large, and falls back to scaResolveRectAxisCollision when the entity is inside the box.
 */
s32 resolveEntityBoxFarCornerCollision(S_func_8004C858_arg0 *entity, s32 R, S_func_8004C858_arg2 *box) {
    register s32 Diag_z;
    register s32 Cx_near;
    register s32 Cx1;
    register s32 Cz_near;
    register s32 Cz_far;
    register s32 cross;
    register s32 Em_x;
    register s32 Em_z;
    register s16 X1;
    register s16 Z1;
    register s32 Qx;
    register s32 Qz;
    register s32 Qa;

    Em_x = entity->unk_84;
    Em_z = entity->unk_8C;
    X1 = box->unk_04 + box->unk_00;
    Z1 = box->unk_06 + box->unk_02;

    Diag_z = (box->unk_02 - (Z1 + R)) * (Em_x - box->unk_00);
    Diag_z /= X1 + R - box->unk_00;

    if (Em_z - (Z1 + R) < Diag_z) {
        Cx_near = (s16)(box->unk_00 / 18);
        Cz_far = (s16)(Z1 / 18);
        Cx1 = (s16)(X1 / 18);
        Cz_near = (s16)(box->unk_02 / 18);

        cross = (Cz_near - Cz_far) * (entity->unk_118 / 18) - (Cx1 - Cx_near) * (entity->unk_11A / 18) -
              Cx_near * Cz_near + Cx1 * Cz_far;

        if (cross > 0) {
            if ((u32)(Em_x - (box->unk_00 - R)) < box->unk_04 + R &&
                (u32)(Em_z - (box->unk_02 - R)) < box->unk_06 + R) {
                return scaResolveRectAxisCollision(entity, R, box);
            }
            return 1;
        }

        Diag_z = Em_z - (Z1 + R) - Diag_z;
        Qa = (X1 + R - box->unk_00) * Diag_z / (Z1 + R - box->unk_02);

        Qx = (Qa * Diag_z * Diag_z) / (Qa * Qa + Diag_z * Diag_z);
        Qz = (Qa * Qa * Diag_z) / (Qa * Qa + Diag_z * Diag_z);

        if (abs(Qx) <= 400 && abs(Qz) <= 400) {
            entity->unk_84 = Em_x - Qx;
            entity->unk_8C -= Qz;

            cross = (Em_x / 18 - Cx_near) * (Cz_near - Cz_far) - (Em_z / 18 - Cz_far) * (Cx1 - Cx_near);
            if (cross <= 0) {
                return 1;
            }
        }
        entity->unk_84 = (s32)entity->unk_118;
        entity->unk_8C = (s32)entity->unk_11A;
        return 1;
    }

    return 0;
}
