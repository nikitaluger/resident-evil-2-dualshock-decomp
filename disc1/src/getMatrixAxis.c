struct SVECTOR {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
};
extern struct SVECTOR D_8001115C;
void transformVecByYawMatrix(s32 arg0, s32 arg1, struct SVECTOR *arg2, struct SVECTOR *arg3);

u32 getMatrixAxis(s32 *pM) {
    struct SVECTOR Sv;
    u32 Axis;

    Sv = D_8001115C;
    transformVecByYawMatrix(0, (s32)pM, &Sv, &Sv);
    Axis = (Sv.vy < -0x4000) ? 1 : 0;
    if (Sv.vx > 0x4000) {
        Axis = 2;
    }
    if (Sv.vx < -0x4000) {
        Axis = 3;
    }
    if (Sv.vz > 0x4000) {
        Axis = 4;
    }
    if (Sv.vz < -0x4000) {
        Axis = 5;
    }
    return Axis;
}
