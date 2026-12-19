struct SVECTOR {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
};
struct VECTOR {
    s32 vx;
    s32 vy;
    s32 vz;
};
u32 SquareRoot0(s32 arg0);
void ApplyMatrix(s32 *arg0, struct SVECTOR *arg1, struct VECTOR *arg2);

s32 func_80015834(s32 *arg0, s32 *arg1, u32 arg2, struct SVECTOR *arg3) {
    s32 Dz;
    u32 Dist;
    s32 Dx;
    struct SVECTOR Sv;
    struct VECTOR V;

    if (arg3 == NULL) {
        *(s32 *)&Sv.vx = 0;
        Sv.vz = 0;
    } else {
        *(s32 *)&Sv.vx = *(s32 *)&arg3->vx;
        Sv.vz = arg3->vz;
    }
    ApplyMatrix(arg0, &Sv, &V);
    V.vx += arg0[5];
    V.vy += arg0[6];
    V.vz += arg0[7];
    Dx = V.vx - arg1[0];
    Dz = V.vz - arg1[2];
    Dist = SquareRoot0(Dx * Dx + Dz * Dz);
    return Dist < arg2;
}
