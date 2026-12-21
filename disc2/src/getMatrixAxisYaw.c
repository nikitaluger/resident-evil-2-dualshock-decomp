/* identical to func_80050454 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
struct SVECTOR {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
};
extern struct SVECTOR gVecNegY;
void applyMatrixByDir(s32 arg0, s32 arg1, struct SVECTOR *arg2, struct SVECTOR *arg3);

int abs(int);
/* Returns which world axis the matrix's local Y axis points along after a direction rotation: 0 = +X, 1 = +Z, 2 = -X, 3 = -Z (encoded as axis bits). */ u32 getMatrixAxisYaw(s32 *matrix) {
    struct SVECTOR vec;
    s32 axAbs;
    s32 azAbs;
    u32 axis;
    u32 axisNeg;

    vec = gVecNegY;
    applyMatrixByDir(0, (s32)matrix, &vec, &vec);
    azAbs = vec.vz;
    axAbs = (vec.vx < 0) ? -vec.vx : vec.vx;
    axis = axAbs <= 0x4000;
    azAbs = abs(azAbs);
    axis ^= 1;
    if (azAbs <= 0x4000) {
        return axis;
    }
    axisNeg = 2;
    return axisNeg;
}
