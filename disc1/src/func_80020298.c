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

extern ESP_WORK *gEspCurrent;

int Rnd(void);

void func_80020298(void) {

    if (gEspCurrent->Free1 != 0) {
        gEspCurrent->Free1--;
        if (gEspCurrent->Anm_cnt == 0x12) {
do {
            gEspCurrent->Be_flg = 0x8000;
            gEspCurrent->Anm_cnt = 0x0B;
            { SSEQUENCE *pAnm = gEspCurrent->pAnmseq + gEspCurrent->Anm_cnt; gEspCurrent->Anm_time = pAnm->Time; }
} while (0);
}
    } else {
        gEspCurrent->Be_flg = 0xB803;
        gEspCurrent->Free1 = (unsigned char) (Rnd() % 30 + 60);
    }
}
