/* identical to emitEspBurst in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

extern ESP_WORK *gEspWork;
extern unsigned char gIdentityMatrix;

void soundEffect(int, int *);
int spawnEsp(int, int, void *, void *);

/* Emits an ESP burst effect: plays a sound at the ESP position, sets the animation counters, spawns a particle effect at the ESP position using the identity matrix, then clears the Add, Speed, Be_flg and Routine fields of the current ESP work slot. */ void emitEspBurst(void) {
    int tvec[3];

    tvec[0] = gEspWork->Pos_x;
    tvec[1] = gEspWork->Pos_y;
    tvec[2] = gEspWork->Pos_z;
    soundEffect(0x03040001, tvec);
    gEspWork->Anm_cnt = 0x0D;
    gEspWork->Anm_time = 2;
    spawnEsp(0x030F2800, 0, (void *) &gIdentityMatrix, (void *) &gEspWork->Pos_x);
    {
        ESP_WORK *pEsp;
        pEsp = gEspWork;
        pEsp->Add_y = 0;
        pEsp->Add_x = 0;
    }
    {
        ESP_WORK *pEsp;
        pEsp = gEspWork;
        pEsp->Speed_y = 0;
        pEsp->Speed_x = 0;
        pEsp->Be_flg = 0xB001;
        *(unsigned int *) &pEsp->Routine0 = 0;
    }
}
