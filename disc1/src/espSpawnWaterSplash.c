typedef struct {
    unsigned char Routine0;
    unsigned char Routine1;
    unsigned char pad2[6];
    signed char Add_x;
    signed char Add_y;
    unsigned char padA[2];
    short Speed_x;
    short Speed_y;
    unsigned char pad10[8];
    unsigned short Be_flg;
    unsigned char pad1A[6];
    unsigned char Anm_time;
    unsigned char Anm_cnt;
    short DirY;
    unsigned char pad24[0x10];
    short Pos_x;
    short Pos_y;
    short Pos_z;
} ESP_WORK;

extern ESP_WORK *gEspCurrent;
extern unsigned char gIdentityMatrix;

void stageSoundEffect(int, int *);
int spawnEspEffect(int, int, void *, void *);

/**
 * Spawns the water-splash effect at the current ESP work position: stages the splash sound effect
 * there, sets the animation timer/counter, spawns the effect with the identity matrix at that
 * position, then clears the additive offset and speed and re-arms the effect (Be_flg 0xB001, routine
 * word 0).
 */
void espSpawnWaterSplash(void) {
    int tvec[3];

    tvec[0] = gEspCurrent->Pos_x;
    tvec[1] = gEspCurrent->Pos_y;
    tvec[2] = gEspCurrent->Pos_z;
    stageSoundEffect(0x03040001, tvec);
    gEspCurrent->Anm_cnt = 0x0D;
    gEspCurrent->Anm_time = 2;
    spawnEspEffect(0x030F2800, 0, (void *) &gIdentityMatrix, (void *) &gEspCurrent->Pos_x);
    {
        ESP_WORK *pEsp;
        pEsp = gEspCurrent;
        pEsp->Add_y = 0;
        pEsp->Add_x = 0;
    }
    {
        ESP_WORK *pEsp;
        pEsp = gEspCurrent;
        pEsp->Speed_y = 0;
        pEsp->Speed_x = 0;
        pEsp->Be_flg = 0xB001;
        *(unsigned int *) &pEsp->Routine0 = 0;
    }
}
