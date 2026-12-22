/* identical to func_80020660 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    unsigned char pad[2];
    unsigned char Time;
    unsigned char pad2[5];
} SSEQUENCE;

typedef struct {
    unsigned char Routine0;
    unsigned char Routine1;
    unsigned char pad2[6];
    unsigned char Add_x;
    unsigned char Add_y;
    unsigned char padA[2];
    short Speed_x;
    short Speed_y;
    unsigned char pad10[8];
    unsigned short Be_flg;
    unsigned char pad1A[6];
    unsigned char Anm_time;
    unsigned char Anm_cnt;
    unsigned char pad22[0x4E];
    SSEQUENCE *pAnmseq;
} ESP_WORK;

extern ESP_WORK *gEspWork;

/**
 * Resets one ESP effect work entry: clears the routine words, add offsets,
 * speeds and animation counter, loads the animation time from the current
 * animation sequence, and masks Be_flg down to its persistent bits (0xA001).
 */
void resetEspEffectAnim(void) {
    SSEQUENCE *pAnm;

    *(unsigned int *) &gEspWork->Routine0 = 0;
    {
        ESP_WORK *pEsp;
        pEsp = gEspWork;
        pEsp->Add_y = 0;
        pEsp->Add_x = 0;
    }
    {
        ESP_WORK *pEsp;
        pEsp = gEspWork;
        pEsp->Anm_cnt = 6;
        pEsp->Speed_y = 0;
        pEsp->Speed_x = 0;
    }
    pAnm = gEspWork->pAnmseq + gEspWork->Anm_cnt;
    gEspWork->Anm_time = pAnm->Time;
    gEspWork->Be_flg &= 0xA001;
}
