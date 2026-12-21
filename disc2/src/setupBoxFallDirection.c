/* identical to func_80036C5C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    unsigned char pad[0x38];
    int Pos_x;
    int Pos_y;
    int Pos_z;
    unsigned char pad2[0x74 - 0x44];
    short Cdir_x;
    short Cdir_y;
    short Cdir_z;
} OBJ_MODEL_WORK;

extern int doorSoundPos;
extern int D_800CFBF0;
extern short D_800DCB50;
extern short D_800DCB5A;
extern short D_800D75F0;
extern short D_800D75FA;

/**
 * Chooses the fall-slide axis and direction for a box object relative to the door sound position, and
 * stores its rotation for the fall sequence.
 */
void setupBoxFallDirection(OBJ_MODEL_WORK *pOm) {
    short deltaX;
    short deltaZ;

    deltaX = (short) (pOm->Pos_x - doorSoundPos);
    deltaZ = (short) (pOm->Pos_z - D_800CFBF0);
    if (((deltaX >= 0) ? deltaX : -deltaX) < 900) {
        D_800DCB50 = 0;
        D_800DCB5A = (deltaZ >> 15) | 1;
    } else {
        D_800DCB5A = 0;
        D_800DCB50 = (deltaX >> 15) | 1;
    }
    D_800D75F0 = pOm->Cdir_x;
    D_800D75FA = pOm->Cdir_z;
}
