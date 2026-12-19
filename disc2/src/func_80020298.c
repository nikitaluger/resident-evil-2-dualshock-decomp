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

extern ESP_WORK *D_800DCB88;

int func_80015FE8(void);

void func_80020298(void) {

    if (D_800DCB88->Free1 != 0) {
        D_800DCB88->Free1--;
        if (D_800DCB88->Anm_cnt == 0x12) {
do {
            D_800DCB88->Be_flg = 0x8000;
            D_800DCB88->Anm_cnt = 0x0B;
            { SSEQUENCE *pAnm = D_800DCB88->pAnmseq + D_800DCB88->Anm_cnt; D_800DCB88->Anm_time = pAnm->Time; }
} while (0);
}
    } else {
        D_800DCB88->Be_flg = 0xB803;
        D_800DCB88->Free1 = (unsigned char) (func_80015FE8() % 30 + 60);
    }
}
