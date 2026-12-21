/* identical to func_80037D48 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    short vx;
    short vy;
    short vz;
    short pad;
} SVECTOR;

typedef struct {
    unsigned char pad[0x38];
    int Pos_x;
    int Pos_y;
    int Pos_z;
    unsigned char pad2[0x32];
    short Cdir_y;
    unsigned char pad3[0xC];
    int AtX;
    int AtY;
    int AtZ;
    unsigned short AtW;
    unsigned short AtD;
    unsigned short Ofs_x;
    unsigned short Ofs_z;
    short Ofs_y;
    unsigned short At_w;
    unsigned short At_d;
    unsigned short At_h;
    short Atw_x;
    short Atw_z;
} WORK;

void rotateVectorByDir(short, SVECTOR *, SVECTOR *);
int abs(int);

/**
 * Tests whether a target actor lies inside the attacker's attack box. It rotates the attacker's reach
 * offset by its facing, then rejects the target if its box is clearly apart on either axis; otherwise
 * it picks the dominant axis and returns whether the probe point and the target box overlap on both
 * axes. Returns 0 when the target is out of range.
 */
int isTargetInAttackBox(WORK *pAttacker, WORK *pTarget) {
    SVECTOR reach;
    int deltaX;
    int deltaZ;
    int absX;
    int absZ;
    int halfW;
    int halfD;

    reach.vx = (short) ((pAttacker->At_w * 0x87) / 100) + 0x80;
    reach.vz = 0;
    rotateVectorByDir(pAttacker->Cdir_y, &reach, &reach);
    reach.vx += pAttacker->Pos_x;
    reach.vz += pAttacker->Pos_z;
    deltaX = pTarget->Pos_x - pAttacker->Pos_x;
    deltaZ = pTarget->Pos_z - pAttacker->Pos_z;
    halfW = pTarget->AtW - 0x80;
    halfD = pTarget->AtD - 0x80;
    if (((unsigned int) (deltaX + halfW) > (unsigned int) (halfW * 2)) && ((unsigned int) (deltaZ + halfD) > (unsigned int) (halfD * 2))) {
        return 0;
    }
    absX = abs(deltaX);
    absZ = abs(deltaZ);
    if (absZ < absX) {
        deltaX = reach.vx - pTarget->AtX;
        deltaZ = pAttacker->Pos_z - pTarget->AtZ;
    } else {
        deltaX = pAttacker->Pos_x - pTarget->AtX;
        deltaZ = reach.vz - pTarget->AtZ;
    }
    if ((unsigned int) (deltaX + halfW) <= (unsigned int) (halfW * 2)) {
        return (unsigned int) (deltaZ + halfD) <= (unsigned int) (halfD * 2);
    }
    return 0;
}
