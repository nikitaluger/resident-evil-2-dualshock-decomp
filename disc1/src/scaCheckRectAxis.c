struct ScaPoint3 {
    s32 x;
    s32 y;
    s32 z;
};

struct ScaData {
    s16 X;
    s16 Z;
    u16 W;
    u16 D;
    u16 Id;
    u16 Type;
    s32 Floor;
};

extern s32 D_8001113C[];

s32 scaGetFloorLowY(void *arg0);
int scaGetTypeHeight(void *pSca_dat);
u32 getMatrixAxis(s32 *pM);
u32 getMatrixAxisYaw(s32 *arg0);
s32 getRectRegionCode(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);

/**
 * Tests a 3D point against one SCA rectangle, choosing the coordinate plane from a matrix axis.
 * The rectangle is read as (X, Z, W, D), with its ceiling Y taken from the Type field and its
 * height from the lowest Floor bit; the axis (full 3D or yaw-only, per axisMode) selects which
 * pair of point coordinates and rect extents are compared. Returns the 0..3 side/inside code
 * from getRectRegionCode, or 2 for an unknown yaw axis.
 */
s32 scaCheckRectAxis(struct ScaPoint3 *pPos, struct ScaData *pSca, s32 *pM, s32 axisMode) {
    s32 X;
    s32 Z;
    u16 W;
    u16 D;
    s32 CeilY;
    s32 Height;
    s32 result;

    X = pSca->X;
    CeilY = scaGetTypeHeight(pSca);
    Z = pSca->Z;
    W = pSca->W;
    Height = scaGetFloorLowY(pSca) - CeilY;
    D = pSca->D;
    if (axisMode != 0) {
        switch (getMatrixAxis(pM)) {
        case 0:
            return getRectRegionCode(pPos->x, pPos->z, X, Z, W, D) & 0xFFFF;
        case 1:
            return (-(getRectRegionCode(pPos->x, pPos->z, X, Z, W, D) & 0xFFFF)) & 3;
        case 2:
            return getRectRegionCode(pPos->z, pPos->y, Z, CeilY, D, Height) & 0xFFFF;
        case 3:
            return (-(getRectRegionCode(pPos->z, pPos->y, Z, CeilY, D, Height) & 0xFFFF)) & 3;
        case 4:
            return getRectRegionCode(pPos->y, pPos->x, CeilY, X, Height, W) & 0xFFFF;
        case 5:
            return (-(getRectRegionCode(pPos->y, pPos->x, CeilY, X, Height, W) & 0xFFFF)) & 3;
        }
    } else {
        switch (getMatrixAxisYaw(pM)) {
        case 0:
            return getRectRegionCode(pPos->x, pPos->z, X, Z, W, D) & 0xFFFF;
        case 1:
            return getRectRegionCode(pPos->z, pPos->y, Z, CeilY, D, Height) & 0xFFFF;
        case 2:
            result = getRectRegionCode(pPos->y, pPos->x, CeilY, X, Height, W) & 0xFFFF;
            break;
        default:
            return 2;
        }
        return result;
    }
}
