typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
} VECTOR;

/* ESP (spark burst) emitter work. */
typedef struct {
    u8 Routine0;      /* 0x00: effect routine */
    u8 Routine1;      /* 0x01: routine sub-state */
    u8 pad2[2];       /* 0x02 */
    u16 Transx;       /* 0x04: transition scale X (fixed point) */
    u16 Transy;       /* 0x06: transition scale Y (fixed point) */
    u8 pad8;          /* 0x08 */
    u8 Add_y;         /* 0x09: vertical acceleration */
    u8 padA[4];       /* 0x0A */
    s16 Speed_y;      /* 0x0E: vertical speed */
    u8 pad10[0x34 - 0x10]; /* 0x10 */
    s16 Pos_x;        /* 0x34: world position */
    s16 Pos_y;        /* 0x36 */
    s16 Pos_z;        /* 0x38 */
    u16 Mag;          /* 0x3A: effect magnitude */
} ESP_WORK;

extern ESP_WORK *gEspWork;

s32 getGroundHeight(s16 Pos_x, s16 Pos_z);
s32 scaCheckCollision(VECTOR *pVec, s32 Kind, s32 Floor, s32 Flg);
void emitEspBurst(void);

/** Per-frame update of the ESP spark emitter.  Clamps its Y position to the
 *  ground and to the floor found by collision, then either decays its
 *  transition scale while it is high above the floor, or grows its magnitude
 *  and emits a burst once it is low. */
void espMotionUpdate(void) {
    VECTOR pos;
    u16 curMag;
    register s32 hitY;
    register s32 groundY;
    s32 transX;

    groundY = getGroundHeight(gEspWork->Pos_x, gEspWork->Pos_z);
    if (groundY != 0 && groundY < gEspWork->Pos_y) {
        gEspWork->Add_y = 0;
        gEspWork->Speed_y = 0;
        gEspWork->Pos_y = (s16)groundY;
    }
    pos.vx = gEspWork->Pos_x;
    pos.vy = gEspWork->Pos_y;
    pos.vz = gEspWork->Pos_z;
    hitY = scaCheckCollision(&pos, 2, 0x2000, 0);
    if (hitY < pos.vy) {
        gEspWork->Add_y = 0;
        gEspWork->Speed_y = 0;
    }
    if (gEspWork->Transy > 0x1000) {
        gEspWork->Routine0 = 0;
        gEspWork->Routine1 = 0x39;
        transX = gEspWork->Transx & 0xFFFF;
        gEspWork->Transx = (u16)(gEspWork->Transx + transX / 10);
        gEspWork->Transy = (u16)(gEspWork->Transy - (gEspWork->Transy * 300) / 1000);
    } else {
        curMag = gEspWork->Mag;
        gEspWork->Transx = 0x1100;
        gEspWork->Transy = 0xA00;
        gEspWork->Mag = (u16)(curMag + (curMag * 0x1E) / 100);
        emitEspBurst();
    }
}
