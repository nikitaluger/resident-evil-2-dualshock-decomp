typedef struct {
    s32 X;
    s32 Y;
    s32 Z;
    u16 W;
    u16 D;
    u8 pad10[4];
    s16 Ofs_y;
    u8 pad16[4];
    u16 At_h;
    u8 pad1C[4];
} AT_DATA;

typedef struct {
    u32 Be_flg;
    u8 pad4[0x34];
    s32 Pos_x;
    s32 Pos_y;
    s32 Pos_z;
    u8 pad44[2];
    s16 Old_y;
    u8 pad48[0x3C];
    AT_DATA Atd[1];
} OBJ_MODEL_WORK;

int abs(int);

/**
 * Resolves an overlap between two object models.
 *
 * Fast-rejects when either object is flagged as non-colliding, then tests the
 * XZ bounding circles and the Y attack-height ranges. When the objects overlap
 * it pushes `other` out along the axis of least penetration (X, Z or Y) and
 * updates its position, returning 1. Returns 0 when there is nothing to resolve.
 */
u32 resolveObjectOverlap(OBJ_MODEL_WORK *self, OBJ_MODEL_WORK *other) {
    u8 __repair_frame[16];
    s32 dx;
    s32 dz;
    s32 widthSum;
    s32 depthSum;
    s32 dy;
    s32 heightSum;
    s32 oldDy;
    u32 hit;
    u32 hitOld;
    s32 oldPos;

    if (((self->Be_flg | other->Be_flg) & 0x40) != 0) {
        return 0;
    }
    if ((self->Be_flg & other->Be_flg & 0x200000) != 0) {
        return 0;
    }

    dx = other->Atd[0].X - self->Atd[0].X;
    dz = other->Atd[0].Z - self->Atd[0].Z;
    widthSum = self->Atd[0].W + other->Atd[0].W;
    depthSum = self->Atd[0].D + other->Atd[0].D;
    if ((u32) (dx + widthSum) > (u32) (widthSum * 2)) {
        return 0;
    }
    if ((u32) (dz + depthSum) > (u32) (depthSum * 2)) {
        return 0;
    }

    dy = other->Atd[0].Y - self->Atd[0].Y;
    heightSum = self->Atd[0].At_h + other->Atd[0].At_h;
    hit = (u32) (dy + heightSum) <= (u32) (heightSum * 2);
    if (!hit) {
        return 0;
    }

    oldDy = (other->Old_y + other->Atd[0].Ofs_y) - (self->Old_y + self->Atd[0].Ofs_y);

    hitOld = (u32) (oldDy + heightSum) <= (u32) (heightSum * 2);
    hitOld = (hitOld ^ hit) & hit;
    if (hitOld != 0) {
        other->Pos_y = self->Pos_y + self->Atd[0].Ofs_y - other->Atd[0].Ofs_y + (dy < 0 ? -1 - heightSum : 1 + heightSum);
    } else {
        if (abs(dx * depthSum) > abs(dz * widthSum)) {
            oldPos = other->Pos_x;
            other->Pos_x = self->Pos_x + (dx < 0 ? -1 - widthSum : 1 + widthSum);
            other->Atd[0].X += other->Pos_x - oldPos;
        } else {
            oldPos = other->Pos_z;
            other->Pos_z = self->Pos_z + (dz < 0 ? -1 - depthSum : 1 + depthSum);
            other->Atd[0].Z += other->Pos_z - oldPos;
        }
    }

    return 1;
}
