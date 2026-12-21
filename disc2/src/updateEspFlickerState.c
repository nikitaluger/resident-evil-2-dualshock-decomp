/* identical to func_80020298 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    unsigned char pad[2];
    unsigned char Time;
    unsigned char pad2[5];
} SSEQUENCE;

typedef struct {
    unsigned char Routine0;
    unsigned char Routine1;
    unsigned char pad2;
    unsigned char Free1;
    unsigned char pad4[0x14];
    unsigned short Be_flg;
    unsigned char pad1A[6];
    unsigned char Anm_time;
    unsigned char Anm_cnt;
    unsigned char pad22[0x70 - 0x22];
    SSEQUENCE *pAnmseq;
} ESP_WORK;

extern ESP_WORK *gEspWork;

int randByte(void);

/**
 * Updates an ESP effect's flicker/timer state, toggling its active flags and animation frame when the delay expires or a specific frame is reached.
 */
void updateEspFlickerState(void) {

    if (gEspWork->Free1 != 0) {
        gEspWork->Free1--;
        if (gEspWork->Anm_cnt == 0x12) {
do {
            gEspWork->Be_flg = 0x8000;
            gEspWork->Anm_cnt = 0x0B;
            { SSEQUENCE *pAnm = gEspWork->pAnmseq + gEspWork->Anm_cnt; gEspWork->Anm_time = pAnm->Time; }
} while (0);
}
    } else {
        gEspWork->Be_flg = 0xB803;
        gEspWork->Free1 = (unsigned char) (randByte() % 30 + 60);
    }
}
