struct SVECTOR {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
};
s16 func_80047030(s32 arg0, s32 arg1);
u32 SquareRoot0(s32 arg0);

void func_80046F98(struct SVECTOR *pTs, struct SVECTOR *pRot) {
    s16 rot_y;
    s16 rot_x;
    s32 Vx;

    rot_y = func_80047030(pTs->vx, pTs->vz);
    Vx = SquareRoot0(pTs->vx * pTs->vx + pTs->vz * pTs->vz);
    rot_x = func_80047030(Vx, -pTs->vy);
    pRot->vx = 0;
    pRot->vy = rot_y;
    pRot->vz = (rot_x - 0x400) & 0xFFF;
}
