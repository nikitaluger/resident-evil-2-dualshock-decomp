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

extern int Player_Pos_x;
extern int Player_Pos_z;
extern short Om_fall_dir_x;
extern short Om_fall_dir_z;
extern short Om_fall_cdir_x;
extern short Om_fall_cdir_z;

/**
 * Chooses the direction a box falls when it starts dropping: compares the object's X/Z position with
 * the player's and, if the X distance is under 900 units, falls along Z, otherwise along X. Also
 * latches the object's model direction into the fall-direction globals.
 */
void checkObjectFallDir(OBJ_MODEL_WORK *pOm) {
    short Dx;
    short Dz;

    Dx = (short) (pOm->Pos_x - Player_Pos_x);
    Dz = (short) (pOm->Pos_z - Player_Pos_z);
    if (((Dx >= 0) ? Dx : -Dx) < 900) {
        Om_fall_dir_x = 0;
        Om_fall_dir_z = (Dz >> 15) | 1;
    } else {
        Om_fall_dir_z = 0;
        Om_fall_dir_x = (Dx >> 15) | 1;
    }
    Om_fall_cdir_x = pOm->Cdir_x;
    Om_fall_cdir_z = pOm->Cdir_z;
}
