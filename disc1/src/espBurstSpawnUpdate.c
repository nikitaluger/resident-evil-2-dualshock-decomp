typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;

typedef struct {
    u8 Routine0;
    u8 Routine1;
    u8 Free0;
    u8 unk03;
    s16 Transx;
    s16 Transy;
    u8 Add_x;
    u8 Add_y;
    u8 pad0A[2];
    s16 Speed_x;
    s16 Speed_y;
    u8 pad10[8];
    s16 Be_flg;
    u8 pad1A;
    u8 Padd0;
    u8 unk1C;
    u8 pad1D[3];
    u8 Anm_time;
    u8 Anm_cnt;
    s16 DirY;
    s16 Mov_x;
    s16 Mov_y;
    s16 Mov_z;
    u8 pad2A[2];
    SVECTOR Hot_x;
    s16 Pos_x;
    s16 Pos_y;
    s16 Pos_z;
    u16 Mag;
    u8 pad3C[8];
    s16 Cdir_x;
    s16 Cdir_y;
    s16 Cdir_z;
    u8 pad4A[0x22];
    void *pMat;
} ESP_WORK;

extern ESP_WORK *gEspCurrent;
s32 Rnd(void);
void spawnEspEffect(s32, s16, s32, void *);

/**
 * Steps an ESP effect's spawn schedule. On successive frames it spawns one or two child effects (with
 * a random angular spread) from the current slot's data, and at the last step clears the slot's
 * routines and active flag so the effect ends; the step counter advances every call.
 */
void espBurstSpawnUpdate(void) {
    ESP_WORK *pSlot;

    switch (gEspCurrent->Free0) {
    case 0:
        spawnEspEffect(gEspCurrent->Mag | 0x02060000, (s16) (gEspCurrent->DirY + (Rnd() % 30) * 400), (s32) gEspCurrent->pMat, &gEspCurrent->Hot_x);
        break;
    case 1:
    case 3:
        spawnEspEffect(gEspCurrent->Mag | 0x02060000, (s16) (gEspCurrent->DirY + (Rnd() % 30) * 400), (s32) gEspCurrent->pMat, &gEspCurrent->Hot_x);
        spawnEspEffect(gEspCurrent->Mag | 0x02060000, (s16) (gEspCurrent->DirY + (Rnd() % 30) * 400), (s32) gEspCurrent->pMat, &gEspCurrent->Hot_x);
        break;
    case 6:
        spawnEspEffect(gEspCurrent->Mag | 0x02060000, (s16) (gEspCurrent->DirY + (Rnd() % 30) * 400), (s32) gEspCurrent->pMat, &gEspCurrent->Hot_x);
        pSlot = gEspCurrent;
        pSlot->Routine1 = 0;
        pSlot->Routine0 = 0;
        pSlot->Be_flg = 0;
        break;
    case 2:
    case 4:
    case 5:
    default:
        break;
    }
    gEspCurrent->Free0++;
}
