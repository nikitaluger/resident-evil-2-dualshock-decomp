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
extern int gPlayerPosZ;
extern short gObjModelFallDirX;
extern short gObjFallDirZ;
extern short gObjModelCdirX;
extern short gObjModelCdirZ;

/**
 * Chooses the fall-slide axis and direction for a box object relative to the door sound position, and
 * stores its rotation for the fall sequence.
 */
void setupBoxFallDirection(OBJ_MODEL_WORK *pOm) {
    short deltaX;
    short deltaZ;

    deltaX = (short) (pOm->Pos_x - doorSoundPos);
    deltaZ = (short) (pOm->Pos_z - gPlayerPosZ);
    if (((deltaX >= 0) ? deltaX : -deltaX) < 900) {
        gObjModelFallDirX = 0;
        gObjFallDirZ = (deltaZ >> 15) | 1;
    } else {
        gObjFallDirZ = 0;
        gObjModelFallDirX = (deltaX >> 15) | 1;
    }
    gObjModelCdirX = pOm->Cdir_x;
    gObjModelCdirZ = pOm->Cdir_z;
}
