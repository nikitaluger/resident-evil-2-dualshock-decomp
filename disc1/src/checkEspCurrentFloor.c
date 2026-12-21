typedef struct {
    unsigned char state0;
    unsigned char pad1[0x17];
    short flags18;
    unsigned char pad1A[0x1A];
    short posX;
    short posY;
    short posZ;
} EspWork;

extern EspWork *gEspCurrent;
extern int gScaCollisionFlags;
void scaCheckFloor(int *, int, int, int);

/**
 * Checks the floor under the current ESP effect (gEspCurrent): builds a
 * position from its X/Y/Z, runs an SCA floor query with radius 2 and
 * attribute mask 0x2000, and when the query reports a collision it
 * deactivates the effect by clearing its state and flags.
 */
void checkEspCurrentFloor(void) {
    int pos[3];
    EspWork *cur;

    pos[0] = gEspCurrent->posX;
    pos[1] = gEspCurrent->posY;
    pos[2] = gEspCurrent->posZ;
    scaCheckFloor(pos, 2, 0x2000, 0);
    if (gScaCollisionFlags != 0) {
        cur = gEspCurrent;
        cur->state0 = 0;
        cur->flags18 = 0;
    }
}
