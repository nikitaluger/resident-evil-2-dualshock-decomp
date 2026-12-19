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
void ApplyMatrixSV(void *, Vec *, Vec *);

void func_80028DAC(Actor *arg0) {
    u8 sp10[0x20];
    Vec inVec;
    Vec outVec;
    u16 temp;
    s32 temp98;

    if ((arg0->fA0 & 0x7FFF) >= 0x1D) {
        arg0->f0 = 0;
    } else {
        arg0->fA0 = arg0->fA0 + 1;
    }
    temp = arg0->f9A + arg0->f9E;
    arg0->f9A = temp;
    arg0->f60 += (s16)temp;
    temp98 = arg0->f98;
    inVec.vy = temp98;
    inVec.vz = 0;
    inVec.vx = 0;
    RotMatrix(&inVec, sp10, temp98);
    temp = arg0->f9C + arg0->fA4;
    arg0->f9C = temp;
    if ((s16)temp < 0) {
        arg0->f9C = 0;
    }
    inVec.vx = arg0->f9C;
    inVec.vy = 0;
    ApplyMatrixSV(sp10, &inVec, &outVec);
    arg0->f5C += outVec.vx;
    arg0->f64 += outVec.vz;
}
