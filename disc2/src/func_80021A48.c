/* identical to func_80021A48 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

extern ESP_WORK *D_800DCB88;
extern unsigned char D_8009DB00;

void func_8005BA00(int, int *);
int func_8001CBE8(int, int, void *, void *);

void func_80021A48(void) {
    int tvec[3];

    tvec[0] = D_800DCB88->Pos_x;
    tvec[1] = D_800DCB88->Pos_y;
    tvec[2] = D_800DCB88->Pos_z;
    func_8005BA00(0x03040001, tvec);
    D_800DCB88->Anm_cnt = 0x0D;
    D_800DCB88->Anm_time = 2;
    func_8001CBE8(0x030F2800, 0, (void *) &D_8009DB00, (void *) &D_800DCB88->Pos_x);
    {
        ESP_WORK *pEsp;
        pEsp = D_800DCB88;
        pEsp->Add_y = 0;
        pEsp->Add_x = 0;
    }
    {
        ESP_WORK *pEsp;
        pEsp = D_800DCB88;
        pEsp->Speed_y = 0;
        pEsp->Speed_x = 0;
        pEsp->Be_flg = 0xB001;
        *(unsigned int *) &pEsp->Routine0 = 0;
    }
}
