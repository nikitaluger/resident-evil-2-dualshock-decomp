/* identical to updateRotatingPartMotion in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    s32 f0;
    u8 _pad4[0x58];
    s32 f5C;
    s32 f60;
    s32 f64;
    u8 _pad68[0x30];
    u16 f98;
    u16 f9A;
    u16 f9C;
    u16 f9E;
    u16 fA0;
    u8 _padA2[2];
    u16 fA4;
} Actor;

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} Vec;

void RotMatrix(Vec *, void *, u16);
void ApplyMatrix(void *, Vec *, Vec *);

/**
 * Animates a rotating enemy part: ages the part (clearing its flags word once the 15-bit counter
 * reaches 29), accumulates the Y swing angle into the part's Y position and the X/Z swing angle
 * (clamped at 0), builds the rotation matrix, rotates the accumulated offset and adds it to the part's
 * local translation.
 */
void updateRotatingPartMotion(Actor *part) {
    u8 rotMatrix[0x20];
    Vec rotVec;
    Vec offsetVec;
    u16 angle;
    s32 baseAngle;

    if ((part->fA0 & 0x7FFF) >= 0x1D) {
        part->f0 = 0;
    } else {
        part->fA0 = part->fA0 + 1;
    }
    angle = part->f9A + part->f9E;
    part->f9A = angle;
    part->f60 += (s16)angle;
    baseAngle = part->f98;
    rotVec.vy = baseAngle;
    rotVec.vz = 0;
    rotVec.vx = 0;
    RotMatrix(&rotVec, rotMatrix, baseAngle);
    angle = part->f9C + part->fA4;
    part->f9C = angle;
    if ((s16)angle < 0) {
        part->f9C = 0;
    }
    rotVec.vx = part->f9C;
    rotVec.vy = 0;
    ApplyMatrix(rotMatrix, &rotVec, &offsetVec);
    part->f5C += offsetVec.vx;
    part->f64 += offsetVec.vz;
}
