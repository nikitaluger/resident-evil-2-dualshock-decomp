/* identical to func_8002563C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

extern ESP_WORK *D_800DCB88;

int func_8005278C(short, short);
int func_8004FB78(int *, int, int, int);

void func_8002563C(void) {
    VECTOR tvec;
    int level;
    SSEQUENCE *pAnm;

    level = func_8005278C(D_800DCB88->Pos_x, D_800DCB88->Pos_z);
    if (level != 0 && level < D_800DCB88->Pos_y) {
        D_800DCB88->Anm_cnt = 8;
        pAnm = &D_800DCB88->pAnmseq[D_800DCB88->Anm_cnt];
        D_800DCB88->Anm_time = pAnm->Time;
        D_800DCB88->Routine0 = D_800DCB88->Routine1 = 0;
        D_800DCB88->Speed_y = D_800DCB88->Add_y = 0;
        D_800DCB88->Pos_y = (short) level;
    } else {
        tvec.vx = D_800DCB88->Pos_x;
        tvec.vy = D_800DCB88->Pos_y;
        tvec.vz = D_800DCB88->Pos_z;
        level = func_8004FB78((int *) &tvec, 2, 0x2000, 1);
        if (level < D_800DCB88->Pos_y) {
            D_800DCB88->Anm_cnt = 8;
            pAnm = &D_800DCB88->pAnmseq[D_800DCB88->Anm_cnt];
            D_800DCB88->Anm_time = pAnm->Time;
            D_800DCB88->Routine0 = D_800DCB88->Routine1 = 0;
            D_800DCB88->Speed_y = D_800DCB88->Add_y = 0;
            D_800DCB88->Pos_y = (short) level;
        }
    }
}
