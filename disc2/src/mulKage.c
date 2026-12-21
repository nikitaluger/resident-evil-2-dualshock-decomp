/* identical to mulKage in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
struct SVECTOR {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
};
void ApplyMatrix(s32 *arg0, struct SVECTOR *arg1, struct SVECTOR *arg2);
void RotMatrixY(s16 arg0, s32 *arg1);

/**
 * Updates a shadow (kage) work entry: rotates the shadow offset by the actor facing, adds it to the
 * actor position, stores the ground height and direction, and flags the shadow active.
 */
void mulKage(u8 *pKage, s16 posY, s16 dirY, u32 flg) {
    s32 Rot_m[8];
    struct SVECTOR Off_sv;
    struct SVECTOR Rot_sv;
    s32 t;
    s16 vz;

    if ((pKage == 0) || (pKage[0x0E] == 0)) {
        return;
    }
    Rot_m[0] = 0x1000;
    Rot_m[1] = 0;
    Rot_m[2] = 0x1000;
    Rot_m[3] = 0;
    Rot_m[4] = 0x1000;
    RotMatrixY(dirY, Rot_m);
    t = *(s16 *)(pKage + 0);
    vz = *(u16 *)(pKage + 2);
    *(s32 *)&Off_sv.vx = t;
    Off_sv.vz = vz;
    ApplyMatrix(Rot_m, &Off_sv, &Rot_sv);
    *(s16 *)(pKage + 0x10) = dirY;
    *(s16 *)(pKage + 8) = Rot_sv.vx + *(s32 *)*(u8 **)(pKage + 0x14);
    *(s16 *)(pKage + 0x0A) = posY;
    *(s16 *)(pKage + 0x0C) = Rot_sv.vz + *(s32 *)(*(u8 **)(pKage + 0x14) + 8);
    pKage[0x0E] |= 4;
    if (flg) {
        pKage[0x0E] &= ~4;
    }
}
