typedef struct {
    s32 beFlg;
    u8 _pad4[0x58];
    s32 posX;
    s32 posY;
    s32 posZ;
    u8 _pad68[0x30];
    u16 rotY;
    u16 rotYVel;
    u16 speed;
    u16 rotYAcc;
    u16 timer;
    u8 _padA2[2];
    u16 speedAcc;
} PartsWork;

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVec;

void RotMatrix(SVec *r, void *m, u16 arg2);
void ApplyMatrixSV(void *m, SVec *in, SVec *out);

/**
 * Updates a rotating parts-work motion: advances its timer, applies Y rotation/speed, and moves XZ position.
 * When the timer reaches the limit, the part is deactivated.
 */
void updateRotatingPartMotion(PartsWork *part) {
    u8 sp10[0x20];
    SVec inVec;
    SVec outVec;
    u16 temp;
    s32 temp98;

    if ((part->timer & 0x7FFF) >= 0x1D) {
        part->beFlg = 0;
    } else {
        part->timer = part->timer + 1;
    }
    temp = part->rotYVel + part->rotYAcc;
    part->rotYVel = temp;
    part->posY += (s16)temp;
    temp98 = part->rotY;
    inVec.vy = temp98;
    inVec.vz = 0;
    inVec.vx = 0;
    RotMatrix(&inVec, sp10, temp98);
    temp = part->speed + part->speedAcc;
    part->speed = temp;
    if ((s16)temp < 0) {
        part->speed = 0;
    }
    inVec.vx = part->speed;
    inVec.vy = 0;
    ApplyMatrixSV(sp10, &inVec, &outVec);
    part->posX += outVec.vx;
    part->posZ += outVec.vz;
}
