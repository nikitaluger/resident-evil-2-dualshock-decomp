/* identical to func_800501BC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
struct PosVec {
    s32 X;
    s32 Y;
    s32 Z;
};

extern s32 D_8001113C[];

s32 scaGetLowestFloorY(void *arg0);
int scaGetFloorY(void *pSca_dat);
u32 getMatrixAxis(s32 *pM);
u32 getMatrixAxisYaw(s32 *arg0);
s32 getRectRegionCode(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);

/**
 * Checks where a position lies relative to an SCA floor rectangle along the dominant matrix axis.
 * Chooses the axis pair from the full six-way axis or the yaw-only axis, then returns the
 * getRectRegionCode side code (0-3) for that pair; yaw axes outside 0-2 return 2.
 */
s32 scaCheckRectAxis(struct PosVec *pPos, ScaArea *pSca, s32 *pMatrix, s32 fullAxis) {
    s32 scaX;
    s32 scaZ;
    u16 scaW;
    u16 scaD;
    s32 floorY;
    s32 floorDiff;
    s32 result;

    scaX = pSca->x;
    floorY = scaGetFloorY(pSca);
    scaZ = pSca->z;
    scaW = pSca->w;
    floorDiff = scaGetLowestFloorY(pSca) - floorY;
    scaD = pSca->d;
    if (fullAxis != 0) {
        switch (getMatrixAxis(pMatrix)) {
        case 0:
            return getRectRegionCode(pPos->X, pPos->Z, scaX, scaZ, scaW, scaD) & 0xFFFF;
        case 1:
            return (-(getRectRegionCode(pPos->X, pPos->Z, scaX, scaZ, scaW, scaD) & 0xFFFF)) & 3;
        case 2:
            return getRectRegionCode(pPos->Z, pPos->Y, scaZ, floorY, scaD, floorDiff) & 0xFFFF;
        case 3:
            return (-(getRectRegionCode(pPos->Z, pPos->Y, scaZ, floorY, scaD, floorDiff) & 0xFFFF)) & 3;
        case 4:
            return getRectRegionCode(pPos->Y, pPos->X, floorY, scaX, floorDiff, scaW) & 0xFFFF;
        case 5:
            return (-(getRectRegionCode(pPos->Y, pPos->X, floorY, scaX, floorDiff, scaW) & 0xFFFF)) & 3;
        }
    } else {
        switch (getMatrixAxisYaw(pMatrix)) {
        case 0:
            return getRectRegionCode(pPos->X, pPos->Z, scaX, scaZ, scaW, scaD) & 0xFFFF;
        case 1:
            return getRectRegionCode(pPos->Z, pPos->Y, scaZ, floorY, scaD, floorDiff) & 0xFFFF;
        case 2:
            result = getRectRegionCode(pPos->Y, pPos->X, floorY, scaX, floorDiff, scaW) & 0xFFFF;
            break;
        default:
            return 2;
        }
        return result;
    }
}
