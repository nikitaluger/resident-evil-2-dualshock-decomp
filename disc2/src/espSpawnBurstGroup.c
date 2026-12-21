/* Spawns a burst group of ESP (effect sprite) children from the current work
 * entry: every fourth pass it spawns a child with the parent's spawn bits,
 * direction and hot-spot, pre-steps the child's motion, then tests it against
 * the floor height and the collision data.  It stops once a child ends up
 * above the floor (resetting that child's motion) or when no free slot is
 * left, and finally switches the parent to the burst routine (0x55) with the
 * active flag set. */

typedef struct { s16 m[3][3]; s16 pad; s32 t[3]; } MATRIX;
typedef struct { s16 vx, vy, vz, pad; } SVECTOR;

/* ESP work entry (Bio2 ESP.H ESP_WORK), only the fields this function touches. */
typedef struct {
    u8 Routine0;        /* 0x00: motion routine index */
    u8 Routine1;        /* 0x01: motion routine index */
    u8 pad02[4];
    u16 Transy;         /* 0x06: sprite Y translation */
    u8 pad08;
    u8 Add_y;           /* 0x09: Y speed delta per frame */
    u8 pad0A[4];
    u16 Speed_y;        /* 0x0E: Y speed */
    u8 pad10[2];
    u16 nextBe_flg;     /* 0x12: state bits that espAdvanceFrame copies into Be_flg */
    u8 pad14[4];
    u16 Be_flg;         /* 0x18: ESP_BE_* state flags */
    u8 pad1A[7];
    u8 Anm_cnt;         /* 0x21: animation frame index */
    s16 DirY;           /* 0x22: Y direction angle */
    u8 pad24[8];
    s16 Hot_x;          /* 0x2C: hot-spot offset and CLUT handed to spawnEsp */
    s16 Hot_y;          /* 0x2E */
    s16 Hot_z;          /* 0x30 */
    u16 Clut;           /* 0x32 */
    s16 Pos_x;          /* 0x34: world position */
    s16 Pos_y;          /* 0x36 */
    s16 Pos_z;          /* 0x38 */
    u16 Mag;            /* 0x3A: low half of the spawn bit word */
    u8 pad3C[0x40];
} ESP_WORK;

extern ESP_WORK gEspWorkArray[];
extern ESP_WORK *gEspWork;
extern MATRIX gIdentityMatrix;

s32 spawnEsp(s32 spawnBits, s16 dirY, MATRIX *pMat, SVECTOR *pHot);
void stepEspWorkMotion(s32 runRoutine0);
void espAdvanceFrame(void);
s32 scaCheckCollision(s32 *pPos, s32 radius, s32 hitAttr, s32 flg);
s32 getGroundHeight(s16 x, s16 z);

void espSpawnBurstGroup(void) {
    s32 pos[3];
    s32 stepsLeft;
    s32 groundY;
    s32 collY;
    s32 aboveFloor;
    s32 stepCount;
    s32 anmFrame;
    u32 slot;
    ESP_WORK *parent;
    ESP_WORK *child;

    espAdvanceFrame();
    stepCount = 1;
    anmFrame = 10;
    parent = gEspWork;
    do {
        stepCount += 1;
        if (!(stepCount & 3)) {
            /* effect id 0x1C, type 2; the low half comes from the parent */
            slot = spawnEsp(parent->Mag | 0x1C020000, parent->DirY, &gIdentityMatrix, (SVECTOR *)&parent->Hot_x) & 0xFF;
            if (slot < 0xFF) {
                gEspWork = &gEspWorkArray[slot];
                stepsLeft = stepCount;
                do {
                    stepEspWorkMotion(1);
                    stepsLeft -= 1;
                    gEspWork->nextBe_flg = 0;
                } while (stepsLeft != 0);
                gEspWork->Be_flg = 0xB003;
                gEspWork->nextBe_flg = 6;
                gEspWork->Routine0 = 0;
                gEspWork->Routine1 = 0x44;
                pos[0] = gEspWork->Pos_x;
                pos[1] = gEspWork->Pos_y;
                pos[2] = gEspWork->Pos_z;
                groundY = getGroundHeight(gEspWork->Pos_x, gEspWork->Pos_z);
                collY = scaCheckCollision(pos, 2, 0x2000, 1);
                if (groundY != 0) {
                    child = gEspWork;
                    aboveFloor = groundY < child->Pos_y;
                } else {
                    child = gEspWork;
                    aboveFloor = collY < child->Pos_y;
                }
                if (aboveFloor != 0) {
                    ESP_WORK *childA;
                    ESP_WORK *childB;

                    child->Anm_cnt = anmFrame;
                    stepCount = 0;
                    childA = gEspWork;
                    childA->Routine1 = 0;
                    childA->Routine0 = 0;
                    childA->Transy = 0x1000;
                    childB = gEspWork;
                    childB->Speed_y = 0;
                    childB->Add_y = 0;
                }
            } else {
                stepCount = 0;
            }
        }
    } while (stepCount != 0);
    gEspWork = parent;
    parent->Routine0 = 0x55;
    parent->Be_flg = 0x8000;
    gEspWork->Routine1 = 0;
}
