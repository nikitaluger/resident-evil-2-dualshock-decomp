/* identical to func_800168B4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
struct SVECTOR {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
};
void func_8008DB5C(s32 *arg0, struct SVECTOR *arg1, struct SVECTOR *arg2);
void func_8008E86C(s16 arg0, s32 *arg1);

void func_800168B4(u8 *pKw, s16 Grand, s16 Dir_y, u32 Flg) {
    s32 Rot_m[8];
    struct SVECTOR Off_sv;
    struct SVECTOR Rot_sv;
    s32 t;
    s16 vz;

    if ((pKw == 0) || (pKw[0x0E] == 0)) {
        return;
    }
    Rot_m[0] = 0x1000;
    Rot_m[1] = 0;
    Rot_m[2] = 0x1000;
    Rot_m[3] = 0;
    Rot_m[4] = 0x1000;
    func_8008E86C(Dir_y, Rot_m);
    t = *(s16 *)(pKw + 0);
    vz = *(u16 *)(pKw + 2);
    *(s32 *)&Off_sv.vx = t;
    Off_sv.vz = vz;
    func_8008DB5C(Rot_m, &Off_sv, &Rot_sv);
    *(s16 *)(pKw + 0x10) = Dir_y;
    *(s16 *)(pKw + 8) = Rot_sv.vx + *(s32 *)*(u8 **)(pKw + 0x14);
    *(s16 *)(pKw + 0x0A) = Grand;
    *(s16 *)(pKw + 0x0C) = Rot_sv.vz + *(s32 *)(*(u8 **)(pKw + 0x14) + 8);
    pKw[0x0E] |= 4;
    if (Flg) {
        pKw[0x0E] &= ~4;
    }
}
