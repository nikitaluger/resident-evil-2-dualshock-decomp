s32 Rnd(void);
typedef struct {
    char pad0[0xC];
    s16 mC;
    s16 mE;
    s16 m10;
    u16 m12;
    char pad14[0x2E];
    union { s8 b42; s16 w42; };
    char pad44[0x6];
    s16 m4A;
} Obj;

extern Obj *gEspCurrent;

void func_80020364(void) {
    s16 temp_v0;
    s8 temp_a0;

    if (gEspCurrent->m12 != 0) {
        if (gEspCurrent->mE < gEspCurrent->m4A) {
            gEspCurrent->mC = (s16)(gEspCurrent->b42 * ((Rnd() % 70) + 0x32));
            gEspCurrent->m10 = (s16)((temp_a0 = gEspCurrent->b42) * (Rnd() % 50));
            temp_v0 = (s16)((Rnd() % 20) + 0x28);
            gEspCurrent->m12 = 0;
            gEspCurrent->mE = temp_v0;
            gEspCurrent->w42 = (s8)(gEspCurrent->b42 * -1);
            gEspCurrent->m4A = (s16)(-(temp_v0 * 3) / 10);
        }
    } else if (gEspCurrent->mE <= 0) {
        gEspCurrent->m12 = 1;
    }
}
