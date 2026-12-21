/* identical to espGroundSnap in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

extern ESP_WORK *gEspWork;

int getGroundHeight(short, short);
int scaCheckCollision(int *, int, int, int);

/* Snaps an ESP effect to the ground when it hits floor level, resetting its animation and motion state. */ void espGroundSnap(void) {
    VECTOR vec;
    int floorY;
    SSEQUENCE *seq;

    floorY = getGroundHeight(gEspWork->Pos_x, gEspWork->Pos_z);
    if (floorY != 0 && floorY < gEspWork->Pos_y) {
        gEspWork->Anm_cnt = 8;
        seq = &gEspWork->pAnmseq[gEspWork->Anm_cnt];
        gEspWork->Anm_time = seq->Time;
        gEspWork->Routine0 = gEspWork->Routine1 = 0;
        gEspWork->Speed_y = gEspWork->Add_y = 0;
        gEspWork->Pos_y = (short) floorY;
    } else {
        vec.vx = gEspWork->Pos_x;
        vec.vy = gEspWork->Pos_y;
        vec.vz = gEspWork->Pos_z;
        floorY = scaCheckCollision((int *) &vec, 2, 0x2000, 1);
        if (floorY < gEspWork->Pos_y) {
            gEspWork->Anm_cnt = 8;
            seq = &gEspWork->pAnmseq[gEspWork->Anm_cnt];
            gEspWork->Anm_time = seq->Time;
            gEspWork->Routine0 = gEspWork->Routine1 = 0;
            gEspWork->Speed_y = gEspWork->Add_y = 0;
            gEspWork->Pos_y = (short) floorY;
        }
    }
}
