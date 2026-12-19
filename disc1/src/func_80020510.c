s32 Rnd();
typedef struct {
    char pad0[0xC];
    s16 mC;
    s16 mE;
    s16 m10;
    char pad12[0x22];
    s32 m34;
    u16 m38;
    char pad3A[0x2];
    s32 m3C;
    u16 m40;
    union { s8 b42; s16 w42; };
    char pad44[0x6];
    s16 m4A;
} Obj;

extern Obj *gEspCurrent;

void func_80020510(void) {
    s16 temp_v0;
    s8 temp_a0;

    gEspCurrent->mC = (s16)(gEspCurrent->b42 * ((Rnd() % 70) + 0x32));
    gEspCurrent->m10 = (s16)((temp_a0 = gEspCurrent->b42) * (Rnd() % 50));
    temp_v0 = (s16)((Rnd() % 20) + 0x28);
    gEspCurrent->mE = temp_v0;
    gEspCurrent->w42 = (s8)(gEspCurrent->b42 * -1);
    gEspCurrent->m34 = gEspCurrent->m3C;
    gEspCurrent->m38 = gEspCurrent->m40;
    gEspCurrent->m4A = (s16)(-(temp_v0 * 3) / 10);
}
