typedef struct {
    int vx;
    int vy;
    int vz;
} VECTOR;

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
    unsigned char pad22[0x12];
    short Pos_x;
    short Pos_y;
    short Pos_z;
    unsigned char pad3A[0x36];
    SSEQUENCE *pAnmseq;
} ESP_WORK;

extern ESP_WORK *gEspCurrent;

int scaCheckWaterHeight(short, short);
int scaCheckFloor(int *, int, int, int);

void func_8002563C(void) {
    VECTOR tvec;
    int level;
    SSEQUENCE *pAnm;

    level = scaCheckWaterHeight(gEspCurrent->Pos_x, gEspCurrent->Pos_z);
    if (level != 0 && level < gEspCurrent->Pos_y) {
        gEspCurrent->Anm_cnt = 8;
        pAnm = &gEspCurrent->pAnmseq[gEspCurrent->Anm_cnt];
        gEspCurrent->Anm_time = pAnm->Time;
        gEspCurrent->Routine0 = gEspCurrent->Routine1 = 0;
        gEspCurrent->Speed_y = gEspCurrent->Add_y = 0;
        gEspCurrent->Pos_y = (short) level;
    } else {
        tvec.vx = gEspCurrent->Pos_x;
        tvec.vy = gEspCurrent->Pos_y;
        tvec.vz = gEspCurrent->Pos_z;
        level = scaCheckFloor((int *) &tvec, 2, 0x2000, 1);
        if (level < gEspCurrent->Pos_y) {
            gEspCurrent->Anm_cnt = 8;
            pAnm = &gEspCurrent->pAnmseq[gEspCurrent->Anm_cnt];
            gEspCurrent->Anm_time = pAnm->Time;
            gEspCurrent->Routine0 = gEspCurrent->Routine1 = 0;
            gEspCurrent->Speed_y = gEspCurrent->Add_y = 0;
            gEspCurrent->Pos_y = (short) level;
        }
    }
}
