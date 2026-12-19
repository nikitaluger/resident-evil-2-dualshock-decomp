s32 Rnd();
typedef struct {
    char pad0[2];
    u8 f02;
    char pad03[8];
    u8 f0B;
    char pad0C[6];
    u16 f12;
    u16 f14;
    u16 f16;
    u16 f18;
    char pad1A[5];
    u8 f1F;
    u8 f20;
    u8 f21;
    char pad22[8];
    u16 f2A;
    char pad2C[0x44];
    u8 *f70;
    s32 pad74;
    u8 *f78;
} Obj;

typedef struct { char b[24]; } Copy24;

extern Obj *gEspCurrent;

void updateEspCurrentAnimRand(void) {
    u8 *entry;

    gEspCurrent->f18 = gEspCurrent->f12;
    gEspCurrent->f2A |= gEspCurrent->f14;
    gEspCurrent->f21 = gEspCurrent->f02 + (Rnd() % (gEspCurrent->f16 + 1));
    entry = gEspCurrent->f70 + gEspCurrent->f21 * 8;
    gEspCurrent->f20 = entry[2];
    gEspCurrent->f1F += gEspCurrent->f0B;
    *(Copy24 *)gEspCurrent = *(Copy24 *)(gEspCurrent->f78 + gEspCurrent->f1F * 24);
}
