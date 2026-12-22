/* identical to updateEspBurstSpread in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    u8 Routine0;
    u8 Routine1;
    u8 Routine2;
    u8 pad03[0x0F];
    u16 f12;
    u8 pad14[4];
    u16 Be_flg;
    u8 pad1A[2];
    u8 f1C;
    u8 pad1D;
    u8 f1E;
    u8 pad1F[3];
    s16 DirY;
    u8 pad24[8];
    s16 f2C;
    u16 f2E;
    u8 pad30[0x0A];
    u16 Mag;
    u8 pad3C[0x30];
    s32 f6C;
} W24818;

extern W24818 *gEspWork;
s32 randByte(W24818 *arg0);
s32 spawnEsp(u32 arg0, s16 arg1, void *arg2, void *arg3);

/**
 * Spawns a multi-step spread of ESP burst particles around the current effect, then clears the effect
 * work when the sequence finishes.
 */
void updateEspBurstSpread(void) {
    s32 typeMask;
    W24818 *self;
    W24818 *self2;

    typeMask = gEspWork->f1E & 0xF8;
    switch (gEspWork->Routine2) {
    case 0:
        self = gEspWork;
        self->Routine2 = 1;
        self->Be_flg = 0x8002;
        gEspWork->f12 = gEspWork->f2E;
        spawnEsp(0x1A000000 | ((typeMask | 1) << 16) | gEspWork->Mag * 180 / 100, (s16)(gEspWork->DirY + (randByte(gEspWork) % 30) * 400), (void *)gEspWork->f6C, &gEspWork->f2C);
        gEspWork->f2E = gEspWork->f2E - gEspWork->Mag * 300 / 4096;
        spawnEsp(0x1A000000 | ((typeMask | 1) << 16) | gEspWork->Mag * 150 / 100, (s16)(gEspWork->DirY + (randByte(gEspWork) % 30) * 400), (void *)gEspWork->f6C, &gEspWork->f2C);
        gEspWork->f2E = gEspWork->f2E - gEspWork->Mag * 290 / 4096;
        spawnEsp(0x1A000000 | ((typeMask | 1) << 16) | gEspWork->Mag * 120 / 100, (s16)(gEspWork->DirY + (randByte(gEspWork) % 30) * 400), (void *)gEspWork->f6C, &gEspWork->f2C);
        break;
    case 1:
        gEspWork->Routine2 = 2;
        gEspWork->f2E = gEspWork->f2E - gEspWork->Mag * 260 / 4096;
        spawnEsp(0x1A000000 | ((typeMask | 1) << 16) | gEspWork->Mag * 115 / 100, (s16)(gEspWork->DirY + (randByte(gEspWork) % 30) * 400), (void *)gEspWork->f6C, &gEspWork->f2C);
        gEspWork->f2E = gEspWork->f2E - gEspWork->Mag * 230 / 4096;
        spawnEsp(0x1A000000 | ((typeMask | 1) << 16) | gEspWork->Mag, (s16)(gEspWork->DirY + (randByte(gEspWork) % 30) * 400), (void *)gEspWork->f6C, &gEspWork->f2C);
        break;
    case 2:
        gEspWork->Routine2 = 3;
        gEspWork->f2E = gEspWork->f2E - gEspWork->Mag * 190 / 4096;
        spawnEsp(0x1A000000 | ((typeMask | 1) << 16) | gEspWork->Mag * 90 / 100, (s16)(gEspWork->DirY + (randByte(gEspWork) % 30) * 400), (void *)gEspWork->f6C, &gEspWork->f2C);
        break;
    case 3:
        gEspWork->Routine2 = 4;
        gEspWork->f2E = gEspWork->f2E + gEspWork->Mag * 190 / 4096;
        spawnEsp(0x1A000000 | ((typeMask | 1) << 16) | gEspWork->Mag * 90 / 100, (s16)(gEspWork->DirY + (randByte(gEspWork) % 30) * 400), (void *)gEspWork->f6C, &gEspWork->f2C);
        gEspWork->f2E = gEspWork->f2E + gEspWork->Mag * 230 / 4096;
        spawnEsp(0x1A000000 | ((typeMask | 1) << 16) | gEspWork->Mag * 105 / 100, (s16)(gEspWork->DirY + (randByte(gEspWork) % 30) * 400), (void *)gEspWork->f6C, &gEspWork->f2C);
        break;
    case 4:
        {
            u8 typeMaskByte;

            typeMaskByte = (u8)typeMask;
            gEspWork->f2E = gEspWork->f2E + gEspWork->Mag * 260 / 4096;
            spawnEsp(0x1A000000 | ((typeMaskByte + 1) << 16) | gEspWork->Mag * 110 / 100, (s16)(gEspWork->DirY + (randByte(gEspWork) % 30) * 400), (void *)gEspWork->f6C, &gEspWork->f2C);
            gEspWork->f2E = gEspWork->f2E + gEspWork->Mag * 290 / 4096;
            spawnEsp(0x1A000000 | ((typeMaskByte + 1) << 16) | gEspWork->Mag * 140 / 100, (s16)(gEspWork->DirY + (randByte(gEspWork) % 30) * 400), (void *)gEspWork->f6C, &gEspWork->f2C);
            gEspWork->f2E = gEspWork->f2E + gEspWork->Mag * 300 / 4096;
            spawnEsp(0x1A000000 | ((typeMaskByte + 1) << 16) | gEspWork->Mag * 170 / 100, (s16)(gEspWork->DirY + (randByte(gEspWork) % 30) * 400), (void *)gEspWork->f6C, &gEspWork->f2C);
            spawnEsp(0x1A000000 | ((typeMaskByte + 4) << 16) | gEspWork->Mag, (s16)gEspWork->DirY, (void *)gEspWork->f6C, &gEspWork->f2C);
            self2 = gEspWork;
            self2->Routine1 = 0;
            self2->Routine0 = 0;
            self2->Be_flg = 0;
        }
        break;
    }
}
