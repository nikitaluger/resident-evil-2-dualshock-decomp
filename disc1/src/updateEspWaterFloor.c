typedef struct {
    int vx;
    int vy;
    int vz;
} VECTOR;

typedef struct {
    unsigned char pad[2];
    unsigned char Time;
    unsigned char pad2[5];
} SSEQUENCE;

typedef struct {
    unsigned char state0;
    unsigned char state1;
    unsigned char pad2[6];
    unsigned char Add_x;
    unsigned char Add_y;
    unsigned char padA[2];
    short Speed_x;
    short speedY;
    unsigned char pad10[8];
    unsigned short flags;
    unsigned char pad1A[6];
    unsigned char animTime;
    unsigned char animFrame;
    unsigned char pad22[0x12];
    short posX;
    short posY;
    short posZ;
    unsigned char pad3A[0x36];
    SSEQUENCE *pAnimSeq;
} ESP_WORK;

extern ESP_WORK *gEspCurrent;

int scaCheckWaterHeight(short, short);
int scaCheckFloor(int *, int, int, int);

/**
 * Keeps the current ESP effect (gEspCurrent) on the ground. If the effect is under
 * the water surface it snaps it to the surface; otherwise it probes the floor and
 * snaps it there when it has sunk below. In either case it restarts the effect's
 * animation at frame 8, clears its routine state and vertical motion, and fixes
 * its Y position to the height it hit.
 */
void updateEspWaterFloor(void) {
    VECTOR pos;
    int height;
    SSEQUENCE *pSeq;

    height = scaCheckWaterHeight(gEspCurrent->posX, gEspCurrent->posZ);
    if (height != 0 && height < gEspCurrent->posY) {
        gEspCurrent->animFrame = 8;
        pSeq = &gEspCurrent->pAnimSeq[gEspCurrent->animFrame];
        gEspCurrent->animTime = pSeq->Time;
        gEspCurrent->state0 = gEspCurrent->state1 = 0;
        gEspCurrent->speedY = gEspCurrent->Add_y = 0;
        gEspCurrent->posY = (short) height;
    } else {
        pos.vx = gEspCurrent->posX;
        pos.vy = gEspCurrent->posY;
        pos.vz = gEspCurrent->posZ;
        height = scaCheckFloor((int *) &pos, 2, 0x2000, 1);
        if (height < gEspCurrent->posY) {
            gEspCurrent->animFrame = 8;
            pSeq = &gEspCurrent->pAnimSeq[gEspCurrent->animFrame];
            gEspCurrent->animTime = pSeq->Time;
            gEspCurrent->state0 = gEspCurrent->state1 = 0;
            gEspCurrent->speedY = gEspCurrent->Add_y = 0;
            gEspCurrent->posY = (short) height;
        }
    }
}
