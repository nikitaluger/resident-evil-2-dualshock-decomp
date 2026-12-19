/* SCA area entry (SCA.H tagSCA_DATA): XZ origin, extents and collision attributes. */
typedef struct {
    s16 X;
    s16 Z;
    u16 W;
    u16 D;
    u16 Id;
    u16 Type;
    u32 Floor;
} SData;

/* World position (XZ plane is used here; vy is ignored). */
typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
} Vec3;

/**
 * Point-in-octagon test for SCA collision area type 5. The area is the bounding rectangle
 * [X, X+W] x [Z, Z+D] expanded by the radius, with each corner cut by a diagonal through
 * the two mid-edge points, so eight edges remain. Returns nonzero when the XZ position lies
 * inside that octagon, which makes the entry a floor candidate.
 */
u32 scaCheckOctagon(Vec3 *pPos, s32 radius, SData *pArea) {
    s16 maxX;
    s16 maxZ;
    s16 centerX;
    s16 centerZ;
    s16 quadrant;
    s32 diagZ;

    maxX = pArea->W + pArea->X;
    maxZ = pArea->D + pArea->Z;

    centerX = pArea->X + (pArea->W >> 1);
    centerZ = pArea->Z + (pArea->D >> 1);

    quadrant = ((u32) (pPos->vz - centerZ) >> 30) & 2;
    quadrant |= (u32) (pPos->vx - centerX) >> 31;

    switch (quadrant) {
    case 0:
        diagZ = (centerZ - (maxZ + radius)) * (pPos->vx - centerX);
        diagZ /= maxX + radius - centerX;
        if (pPos->vz - (maxZ + radius) < diagZ) {
            return 1;
        }
        break;
    case 1:
        diagZ = (maxZ + radius - centerZ) * (pPos->vx - (pArea->X - radius));
        diagZ /= centerX - (pArea->X - radius);
        if (pPos->vz - centerZ < diagZ) {
            return 1;
        }
        break;
    case 2:
        diagZ = (centerZ - (pArea->Z - radius)) * (pPos->vx - centerX);
        diagZ /= maxX + radius - centerX;
        if (diagZ < pPos->vz - (pArea->Z - radius)) {
            return 1;
        }
        break;
    case 3:
        diagZ = (pArea->Z - radius - centerZ) * (pPos->vx - (pArea->X - radius));
        diagZ /= centerX - (pArea->X - radius);
        if (diagZ < pPos->vz - centerZ) {
            return 1;
        }
        break;
    }
    return 0;
}
