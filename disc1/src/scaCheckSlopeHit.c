/* hit box ("atari"), layout from Bio2/def/BYTECODE.H (tagAT_DATA) */
typedef struct {
    s32 X;
    s32 Y;
    s32 Z;
    u16 W;
    u16 D;
    s16 Ofs_x;
    s16 Ofs_z;
    s16 Ofs_y;
    u16 At_w;
    u16 At_d;
    u16 At_h;
    s16 Atw_x;
    s16 Atw_z;
} SAtd;

typedef struct {
    u8 pad00[0x84];
    SAtd Atd[1];
    u8 padA4[0x74];
    s16 Sca_old_x;
    s16 Sca_old_z;
} SEm;

/* layout from Bio2/prog/SCA.H (tagSCA_DATA) */
typedef struct {
    s16 X;
    s16 Z;
    u16 W;
    u16 D;
} SData;

int abs(int);

/* Slope hit test: finds which side of the sloped XZ rectangle the actor lies on, derives a slide vector to push the actor off the slope (clamping extreme slides), then confirms the actor is inside the slope's diamond region; returns 1 when the collision is handled (sliding or restoring the old position) and 0 on a clean miss. */ u32 scaCheckSlopeHit(SEm *em, s32 radius, SData *tri) {
    register s32 reachZ;
    register s32 reachX;
    register s32 side;
    register s32 slideX;
    register s32 slideZ;
    register s32 x1;
    register s32 x0;
    register s32 y1;
    register s32 y0;
    register s16 maxX;
    register s16 maxZ;
    register s16 centerX;
    register s16 centerZ;
    u32 zside;
    u32 xside;

    maxX = tri->W + tri->X;
    maxZ = tri->D + tri->Z;

    centerX = tri->X + (tri->W >> 1);
    centerZ = tri->Z + (tri->D >> 1);

    zside = ((u32)(em->Atd[0].Z - centerZ) >> 30) & 2;
    xside = (u32)(em->Atd[0].X - centerX) >> 31;

    switch ((s32)(zside | xside)) {
    case 0:
        reachZ = (centerZ - (maxZ + radius)) * (em->Atd[0].X + em->Atd[0].Atw_x - centerX);
        reachZ /= maxX + radius - centerX;

        if (em->Atd[0].Z + em->Atd[0].Atw_z - (maxZ + radius) >= reachZ) {
            return 0;
        }

        reachZ = em->Atd[0].Z + em->Atd[0].Atw_z - (maxZ + radius) - reachZ;
        reachX = (maxX + radius - centerX) * reachZ / (maxZ + radius - centerZ);

        slideX = (reachX * reachZ * reachZ) / (reachX * reachX + reachZ * reachZ);
        slideZ = (reachX * reachX * reachZ) / (reachX * reachX + reachZ * reachZ);

        if (abs(slideX) > 400) {
            goto old;
        }
        if (abs(slideZ) > 400) {
            goto old;
        }

        em->Atd[0].X -= slideX;
        em->Atd[0].Z -= slideZ;

        x0 = (s16)(centerX / 18);
        y0 = (s16)(maxZ / 18);
        x1 = (s16)(maxX / 18);
        y1 = (s16)(centerZ / 18);
        side = ((em->Atd[0].X + em->Atd[0].Atw_x) / 18 - x0) * (y1 - y0) -
              ((em->Atd[0].Z + em->Atd[0].Atw_z) / 18 - y0) * (x1 - x0);

        if (side > 0) {
            goto old;
        }
        return 1;

    case 1:
        reachZ = (maxZ + radius - centerZ) * (em->Atd[0].X + em->Atd[0].Atw_x - (tri->X - radius));
        reachZ /= centerX - (tri->X - radius);

        if (em->Atd[0].Z + em->Atd[0].Atw_z - centerZ >= reachZ) {
            return 0;
        }
        reachZ = em->Atd[0].Z + em->Atd[0].Atw_z - centerZ - reachZ;
        reachX = (centerX - (tri->X - radius)) * reachZ / (maxZ + radius - centerZ);

        slideX = (reachX * reachZ * reachZ) / (reachX * reachX + reachZ * reachZ);
        slideZ = (reachX * reachX * reachZ) / (reachX * reachX + reachZ * reachZ);

        if (abs(slideX) > 400) {
            goto old;
        }
        if (abs(slideZ) > 400) {
            goto old;
        }

        em->Atd[0].X += slideX;
        em->Atd[0].Z -= slideZ;

        x0 = (s16)(tri->X / 18);
        y0 = (s16)(centerZ / 18);
        x1 = (s16)(centerX / 18);
        y1 = (s16)(maxZ / 18);
        side = ((em->Atd[0].X + em->Atd[0].Atw_x) / 18 - x0) * (y1 - y0) -
              ((em->Atd[0].Z + em->Atd[0].Atw_z) / 18 - y0) * (x1 - x0);

        if (side > 0) {
            goto old;
        }
        return 1;

    case 2:
        reachZ = (centerZ - (tri->Z - radius)) * (em->Atd[0].X + em->Atd[0].Atw_x - centerX);
        reachZ /= maxX + radius - centerX;

        if (reachZ >= em->Atd[0].Z + em->Atd[0].Atw_z - (tri->Z - radius)) {
            return 0;
        }
        reachZ = em->Atd[0].Z + em->Atd[0].Atw_z - (tri->Z - radius) - reachZ;

        reachX = (maxX + radius - centerX) * reachZ / (centerZ - (tri->Z - radius));

        slideX = (reachX * reachZ * reachZ) / (reachX * reachX + reachZ * reachZ);
        slideZ = (reachX * reachX * reachZ) / (reachX * reachX + reachZ * reachZ);

        if (abs(slideX) > 400) {
            goto old;
        }
        if (abs(slideZ) > 400) {
            goto old;
        }

        em->Atd[0].X += slideX;
        em->Atd[0].Z -= slideZ;

        x0 = (s16)(centerX / 18);
        y0 = (s16)(tri->Z / 18);
        x1 = (s16)(maxX / 18);
        y1 = (s16)(centerZ / 18);
        side = ((em->Atd[0].X + em->Atd[0].Atw_x) / 18 - x0) * (y1 - y0) -
              ((em->Atd[0].Z + em->Atd[0].Atw_z) / 18 - y0) * (x1 - x0);

        if (side >= 0) {
            return 1;
        }
        goto old;

    case 3:
        reachZ = (tri->Z - radius - centerZ) * (em->Atd[0].X + em->Atd[0].Atw_x - (tri->X - radius));
        reachZ /= centerX - (tri->X - radius);

        if (reachZ >= em->Atd[0].Z + em->Atd[0].Atw_z - centerZ) {
            goto hishi_no_hit;
        }
        reachZ = em->Atd[0].Z + em->Atd[0].Atw_z - centerZ - reachZ;

        reachX = (centerX - (tri->X - radius)) * reachZ / (centerZ - (tri->Z - radius));

        slideX = (reachX * reachZ * reachZ) / (reachX * reachX + reachZ * reachZ);
        slideZ = (reachX * reachX * reachZ) / (reachX * reachX + reachZ * reachZ);

        if (abs(slideX) > 400) {
            goto old;
        }
        if (abs(slideZ) > 400) {
            goto old;
        }

        em->Atd[0].X -= slideX;
        em->Atd[0].Z -= slideZ;

        x0 = (s16)(tri->X / 18);
        y0 = (s16)(centerZ / 18);
        x1 = (s16)(centerX / 18);
        y1 = (s16)(tri->Z / 18);
        side = ((em->Atd[0].X + em->Atd[0].Atw_x) / 18 - x0) * (y1 - y0) -
              ((em->Atd[0].Z + em->Atd[0].Atw_z) / 18 - y0) * (x1 - x0);

        if (side >= 0) {
            return 1;
        }
    }

old:
    em->Atd[0].X = em->Sca_old_x;
    em->Atd[0].Z = em->Sca_old_z;
    return 1;

hishi_no_hit:
    switch (0) {
    default:
        return 0;
    }
}
