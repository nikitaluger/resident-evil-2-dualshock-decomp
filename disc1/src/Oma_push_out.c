typedef struct {
    unsigned int Be_flg;
    unsigned char pad[0x34];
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
} WORK;

int abs(int);

/**
 * Pushes pEm out of pOm's axis-aligned attack box along X and Z by at most
 * Spd units, moving both the entity position and its attack-box origin.
 * Does nothing when pEm is flagged (Be_flg 0x40), pOm is not an obstacle
 * (Be_flg 2), or the boxes do not overlap.
 */
void Oma_push_out(WORK *pEm, WORK *pOm, unsigned int Id, unsigned int Spd) {
    int dx;
    int dz;
    int halfW;
    int halfD;
    int pushFlg;
    unsigned int pushX;
    unsigned int overlap;

    if ((pEm->Be_flg & 0x40) != 0) {
        return;
    }
    if ((pOm->Be_flg & 2) != 0) {
        return;
    }
    dx = pOm->AtX - pEm->AtX;
    dz = pOm->AtZ - pEm->AtZ;
    halfD = -(int) (pEm->AtW >> 1);
    halfW = halfD + pOm->AtW;
    halfD += pOm->AtD;
    pushFlg = (unsigned int) (dx + halfW) > (unsigned int) (halfW * 2);
    if ((unsigned int) (dz + halfD) > (unsigned int) (halfD * 2)) {
        pushFlg |= 2;
    }
    if (pushFlg == 0) {
        return;
    }
    if ((pushFlg & 1) != 0) {
        pushX = Spd;
        overlap = abs(dx) - halfW;
        if (overlap < Spd) {
            pushX = overlap;
        }
        dx = (dx < 0) ? pushX : -pushX;
        pEm->Pos_x -= dx;
        pEm->AtX -= dx;
    }
    if ((pushFlg & 2) != 0) {
        overlap = abs(dz) - halfD;
        if (overlap < Spd) {
            Spd = overlap;
        }
        dz = (dz < 0) ? Spd : -Spd;
        pEm->Pos_z -= dz;
        pEm->AtZ -= dz;
    }
}
