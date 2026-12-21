typedef struct {
    unsigned char pad[0x1C];
    unsigned char *Data;
} SCE_TASK;

typedef struct {
    short Kido;             /* 0x00: fade value; bit 15 is the status flag */
    unsigned char pad[0x4A];
} FADE;

extern FADE gFades[];

void fadeSet(int, short, unsigned char, int);
void fadeAdjust(unsigned char, int, int, RectS16 *);

/**
 * SCE fade opcode.  Starts a fade whose id is the low byte of operand 1 plus the
 * high byte of operand 2, with the signed step from operand 4 and the mode from
 * operand 3, adjusts the full-screen fade rectangle, and seeds the fade slot's
 * value from the step (0 when the step is positive, 0x8000 - |step| when it is
 * negative).  Consumes six bytes of bytecode and returns 1.
 */
int sceFade(SCE_TASK *pSce) {
    unsigned char *pInstr;
    unsigned int fadeIdx;
    short step;
    unsigned short stepBits;
    short *pFadeValue;
    RectS16 Rc;

    pInstr = pSce->Data;
    fadeIdx = pInstr[1];
    step = *(short *) (pInstr + 4);
    stepBits = (unsigned short) step;
    Rc.w = 0x140;
    Rc.x = 0;
    Rc.y = 0;
    Rc.h = 0xF0;
    fadeSet((unsigned short) (fadeIdx | (pInstr[2] << 8)), step, pInstr[3], 7);
    fadeAdjust(pInstr[1], 0, 0, &Rc);
    pFadeValue = &gFades[fadeIdx].Kido;
    if (step != 0) {
        if (step < 1) {
            *pFadeValue = (short) (stepBits - 0x8000);
        } else {
            *pFadeValue = 0;
        }
    }
    pSce->Data = pInstr + 6;
    return 1;
}
