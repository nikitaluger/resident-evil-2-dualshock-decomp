/* identical to updateEspBurstSpawn in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

extern ESP_WORK *gEspWork;
s32 randByte(void);
void spawnEsp(s32, s16, s32, void *);

/**
 * Runs one frame of an ESP effect emitter. Depending on the effect state it spawns one or two
 * particles (direction from the work's DirY plus a random spread, magnitude/colour from Mag, the owner
 * matrix and the hot-spot vector), and in the final state it also clears the effect's routine and flag
 * so the slot can be recycled; the state counter advances every frame.
 */
void updateEspBurstSpawn(void) {
    ESP_WORK *pEsp;

    switch (gEspWork->Free0) {
    case 0:
        spawnEsp(gEspWork->Mag | 0x02060000, (s16) (gEspWork->DirY + (randByte() % 30) * 400), (s32) gEspWork->pMat, &gEspWork->Hot_x);
        break;
    case 1:
    case 3:
        spawnEsp(gEspWork->Mag | 0x02060000, (s16) (gEspWork->DirY + (randByte() % 30) * 400), (s32) gEspWork->pMat, &gEspWork->Hot_x);
        spawnEsp(gEspWork->Mag | 0x02060000, (s16) (gEspWork->DirY + (randByte() % 30) * 400), (s32) gEspWork->pMat, &gEspWork->Hot_x);
        break;
    case 6:
        spawnEsp(gEspWork->Mag | 0x02060000, (s16) (gEspWork->DirY + (randByte() % 30) * 400), (s32) gEspWork->pMat, &gEspWork->Hot_x);
        pEsp = gEspWork;
        pEsp->Routine1 = 0;
        pEsp->Routine0 = 0;
        pEsp->Be_flg = 0;
        break;
    case 2:
    case 4:
    case 5:
    default:
        break;
    }
    gEspWork->Free0++;
}
