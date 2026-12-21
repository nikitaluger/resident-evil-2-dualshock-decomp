typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
} VECTOR;

/**
 * SCA shape handler for area type 5 (octagon): tests whether the circle at
 * pPos with radius R overlaps the area rectangle. It picks the quadrant of
 * the point around the rectangle centre and compares the point with the
 * bevel line that cuts that corner, returning 1 on a hit and 0 otherwise.
 */
u32 scaCheckOctagon(VECTOR *pPos, s32 R, ScaArea *pArea) {
    s16 xEnd;
    s16 zEnd;
    s16 centerX;
    s16 centerZ;
    s16 quadrant;
    s32 bevelZ;

    xEnd = pArea->w + pArea->x;
    zEnd = pArea->d + pArea->z;

    centerX = pArea->x + (pArea->w >> 1);
    centerZ = pArea->z + (pArea->d >> 1);

    quadrant = ((u32) (pPos->vz - centerZ) >> 30) & 2;
    quadrant |= (u32) (pPos->vx - centerX) >> 31;

    switch (quadrant) {
    case 0:
        bevelZ = (centerZ - (zEnd + R)) * (pPos->vx - centerX);
        bevelZ /= xEnd + R - centerX;
        if (pPos->vz - (zEnd + R) < bevelZ) {
            return 1;
        }
        break;
    case 1:
        bevelZ = (zEnd + R - centerZ) * (pPos->vx - (pArea->x - R));
        bevelZ /= centerX - (pArea->x - R);
        if (pPos->vz - centerZ < bevelZ) {
            return 1;
        }
        break;
    case 2:
        bevelZ = (centerZ - (pArea->z - R)) * (pPos->vx - centerX);
        bevelZ /= xEnd + R - centerX;
        if (bevelZ < pPos->vz - (pArea->z - R)) {
            return 1;
        }
        break;
    case 3:
        bevelZ = (pArea->z - R - centerZ) * (pPos->vx - (pArea->x - R));
        bevelZ /= centerX - (pArea->x - R);
        if (bevelZ < pPos->vz - centerZ) {
            return 1;
        }
        break;
    }
    return 0;
}
