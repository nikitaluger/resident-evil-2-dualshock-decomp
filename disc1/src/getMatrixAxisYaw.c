struct SVECTOR {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
};
extern struct SVECTOR D_80011154;
void transformVecByYawMatrix(s32 arg0, s32 arg1, struct SVECTOR *arg2, struct SVECTOR *arg3);

int abs(int);
u32 getMatrixAxisYaw(s32 *pM) {
    struct SVECTOR Sv;
    s32 Ax;
    s32 Az;
    u32 Axis;
    u32 Axis_b1;

    Sv = D_80011154;
    transformVecByYawMatrix(0, (s32)pM, &Sv, &Sv);
    Az = Sv.vz;
    Ax = (Sv.vx < 0) ? -Sv.vx : Sv.vx;
    Axis = Ax <= 0x4000;
    Az = abs(Az);
    Axis ^= 1;
    if (Az <= 0x4000) {
        return Axis;
    }
    Axis_b1 = 2;
    return Axis_b1;
}
