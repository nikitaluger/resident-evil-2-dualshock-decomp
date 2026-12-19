/* identical to func_80046F98 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
struct SVECTOR {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
};
s16 func_80047008(s32 arg0, s32 arg1);
u32 func_8008D2AC(s32 arg0);

void func_80046F70(struct SVECTOR *pTs, struct SVECTOR *pRot) {
    s16 rot_y;
    s16 rot_x;
    s32 Vx;

    rot_y = func_80047008(pTs->vx, pTs->vz);
    Vx = func_8008D2AC(pTs->vx * pTs->vx + pTs->vz * pTs->vz);
    rot_x = func_80047008(Vx, -pTs->vy);
    pRot->vx = 0;
    pRot->vy = rot_y;
    pRot->vz = (rot_x - 0x400) & 0xFFF;
}
