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

extern ESP_WORK *gEspCurrent;

/**
 * Resets the current ESP effect: clears its routine word, motion increments and speeds, sets the
 * animation counter to sequence 6 and copies that sequence's duration into Anm_time. Be_flg keeps only
 * the bits in 0xA001.
 */
void resetEspCurrentEffect(void) {
    SSEQUENCE *pAnm;

    *(unsigned int *) &gEspCurrent->Routine0 = 0;
    {
        ESP_WORK *pEsp;
        pEsp = gEspCurrent;
        pEsp->Add_y = 0;
        pEsp->Add_x = 0;
    }
    {
        ESP_WORK *pEsp;
        pEsp = gEspCurrent;
        pEsp->Anm_cnt = 6;
        pEsp->Speed_y = 0;
        pEsp->Speed_x = 0;
    }
    pAnm = gEspCurrent->pAnmseq + gEspCurrent->Anm_cnt;
    gEspCurrent->Anm_time = pAnm->Time;
    gEspCurrent->Be_flg &= 0xA001;
}
