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

extern W24818 *gEspCurrent;
s32 Rnd(W24818 *arg0);
s32 spawnEspEffect(u32 arg0, s16 arg1, void *arg2, void *arg3);

/**
 * ESP spark burst effect: fans out spark particles across five routine states with random direction
 * jitter and magnitude decay.
 */
void espSparkBurstUpdate(void) {
    s32 dirBits;
    W24818 *cur;
    W24818 *self2;

    dirBits = gEspCurrent->f1E & 0xF8;
    switch (gEspCurrent->Routine2) {
    case 0:
        cur = gEspCurrent;
        cur->Routine2 = 1;
        cur->Be_flg = 0x8002;
        gEspCurrent->f12 = gEspCurrent->f2E;
        spawnEspEffect(0x1A000000 | ((dirBits | 1) << 16) | gEspCurrent->Mag * 180 / 100, (s16)(gEspCurrent->DirY + (Rnd(gEspCurrent) % 30) * 400), (void *)gEspCurrent->f6C, &gEspCurrent->f2C);
        gEspCurrent->f2E = gEspCurrent->f2E - gEspCurrent->Mag * 300 / 4096;
        spawnEspEffect(0x1A000000 | ((dirBits | 1) << 16) | gEspCurrent->Mag * 150 / 100, (s16)(gEspCurrent->DirY + (Rnd(gEspCurrent) % 30) * 400), (void *)gEspCurrent->f6C, &gEspCurrent->f2C);
        gEspCurrent->f2E = gEspCurrent->f2E - gEspCurrent->Mag * 290 / 4096;
        spawnEspEffect(0x1A000000 | ((dirBits | 1) << 16) | gEspCurrent->Mag * 120 / 100, (s16)(gEspCurrent->DirY + (Rnd(gEspCurrent) % 30) * 400), (void *)gEspCurrent->f6C, &gEspCurrent->f2C);
        break;
    case 1:
        gEspCurrent->Routine2 = 2;
        gEspCurrent->f2E = gEspCurrent->f2E - gEspCurrent->Mag * 260 / 4096;
        spawnEspEffect(0x1A000000 | ((dirBits | 1) << 16) | gEspCurrent->Mag * 115 / 100, (s16)(gEspCurrent->DirY + (Rnd(gEspCurrent) % 30) * 400), (void *)gEspCurrent->f6C, &gEspCurrent->f2C);
        gEspCurrent->f2E = gEspCurrent->f2E - gEspCurrent->Mag * 230 / 4096;
        spawnEspEffect(0x1A000000 | ((dirBits | 1) << 16) | gEspCurrent->Mag, (s16)(gEspCurrent->DirY + (Rnd(gEspCurrent) % 30) * 400), (void *)gEspCurrent->f6C, &gEspCurrent->f2C);
        break;
    case 2:
        gEspCurrent->Routine2 = 3;
        gEspCurrent->f2E = gEspCurrent->f2E - gEspCurrent->Mag * 190 / 4096;
        spawnEspEffect(0x1A000000 | ((dirBits | 1) << 16) | gEspCurrent->Mag * 90 / 100, (s16)(gEspCurrent->DirY + (Rnd(gEspCurrent) % 30) * 400), (void *)gEspCurrent->f6C, &gEspCurrent->f2C);
        break;
    case 3:
        gEspCurrent->Routine2 = 4;
        gEspCurrent->f2E = gEspCurrent->f2E + gEspCurrent->Mag * 190 / 4096;
        spawnEspEffect(0x1A000000 | ((dirBits | 1) << 16) | gEspCurrent->Mag * 90 / 100, (s16)(gEspCurrent->DirY + (Rnd(gEspCurrent) % 30) * 400), (void *)gEspCurrent->f6C, &gEspCurrent->f2C);
        gEspCurrent->f2E = gEspCurrent->f2E + gEspCurrent->Mag * 230 / 4096;
        spawnEspEffect(0x1A000000 | ((dirBits | 1) << 16) | gEspCurrent->Mag * 105 / 100, (s16)(gEspCurrent->DirY + (Rnd(gEspCurrent) % 30) * 400), (void *)gEspCurrent->f6C, &gEspCurrent->f2C);
        break;
    case 4:
        {
            u8 var4;

            var4 = (u8)dirBits;
            gEspCurrent->f2E = gEspCurrent->f2E + gEspCurrent->Mag * 260 / 4096;
            spawnEspEffect(0x1A000000 | ((var4 + 1) << 16) | gEspCurrent->Mag * 110 / 100, (s16)(gEspCurrent->DirY + (Rnd(gEspCurrent) % 30) * 400), (void *)gEspCurrent->f6C, &gEspCurrent->f2C);
            gEspCurrent->f2E = gEspCurrent->f2E + gEspCurrent->Mag * 290 / 4096;
            spawnEspEffect(0x1A000000 | ((var4 + 1) << 16) | gEspCurrent->Mag * 140 / 100, (s16)(gEspCurrent->DirY + (Rnd(gEspCurrent) % 30) * 400), (void *)gEspCurrent->f6C, &gEspCurrent->f2C);
            gEspCurrent->f2E = gEspCurrent->f2E + gEspCurrent->Mag * 300 / 4096;
            spawnEspEffect(0x1A000000 | ((var4 + 1) << 16) | gEspCurrent->Mag * 170 / 100, (s16)(gEspCurrent->DirY + (Rnd(gEspCurrent) % 30) * 400), (void *)gEspCurrent->f6C, &gEspCurrent->f2C);
            spawnEspEffect(0x1A000000 | ((var4 + 4) << 16) | gEspCurrent->Mag, (s16)gEspCurrent->DirY, (void *)gEspCurrent->f6C, &gEspCurrent->f2C);
            self2 = gEspCurrent;
            self2->Routine1 = 0;
            self2->Routine0 = 0;
            self2->Be_flg = 0;
        }
        break;
    }
}
