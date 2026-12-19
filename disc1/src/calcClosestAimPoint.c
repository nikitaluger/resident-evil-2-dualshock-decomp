struct Big20 {
    u8 pad[0x20];
};

struct Vec3 {
    s16 x;
    s16 y;
    s16 z;
};

struct Out {
    u16 x;
    u16 pad2;
    u16 y;
    u16 pad6;
};

struct Obj {
    u8 pad0[0x38];
    s32 f38;
    u8 pad3C[4];
    s32 f40;
};

extern struct Obj *D_800CE330;
extern s32 Player_Pos_x;
extern s32 Player_Pos_z;
extern u16 Player_Cdir_y;

void RotMatrix(struct Vec3 *arg0, struct Big20 *arg1);
void ApplyMatrixSV(struct Big20 *arg0, struct Vec3 *arg1, struct Out *arg2);
u32 SquareRoot0(s32 arg0, struct Obj *arg1, s32 arg2);

/**
 * Builds a rotation matrix from the player heading offset by an angle, projects a forward offset
 * through it, and measures how far the resulting point is from the target object's position. It does
 * this for two angle offsets and writes the closer point's x/z into outPos, returning the smaller
 * distance.
 */
u32 calcClosestAimPoint(s16 arg0, s32 arg1, s32 arg2, void *arg3) {
    struct Big20 mtx;
    struct Vec3 rot;
    struct Vec3 offset;
    struct Out pos1;
    struct Out pos2;
    s32 dx;
    s32 dy;
    u32 dist1;
    u32 dist2;

    rot.z = 0;
    rot.x = 0;
    rot.y = Player_Cdir_y + arg1;
    RotMatrix(&rot, &mtx);
    offset.x = arg0;
    offset.z = 0;
    offset.y = 0;
    ApplyMatrixSV(&mtx, &offset, &pos1);
    dx = (s16) (D_800CE330->f38 - (pos1.x + Player_Pos_x));
    dy = (s16) (D_800CE330->f40 - (pos1.y + Player_Pos_z));
    dist1 = SquareRoot0(dx * dx + dy * dy, D_800CE330, dx * dx);
    rot.y = Player_Cdir_y + arg2;
    RotMatrix(&rot, &mtx);
    ApplyMatrixSV(&mtx, &offset, &pos2);
    dx = (s16) (D_800CE330->f38 - (pos2.x + Player_Pos_x));
    dy = (s16) (D_800CE330->f40 - (pos2.y + Player_Pos_z));
    dist2 = SquareRoot0(dx * dx + dy * dy, D_800CE330, dx * dx);
    *(s16 *) arg3 = pos1.x + Player_Pos_x;
    *(s16 *) ((s8 *) arg3 + 4) = pos1.y + Player_Pos_z;
    if (dist2 < dist1) {
        *(s16 *) arg3 = pos2.x + Player_Pos_x;
        dist1 = dist2;
        *(s16 *) ((s8 *) arg3 + 4) = pos2.y + Player_Pos_z;
    }
    return dist1;
}
