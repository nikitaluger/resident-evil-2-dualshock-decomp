/* identical to func_8001FBD0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    unsigned char Routine0;
    unsigned char Routine1;
    unsigned char unk02;
    unsigned char unk03;
    unsigned char pad04[4];
    unsigned char Add_x;
    unsigned char pad09[3];
    short Speed_x;
    unsigned char pad0E[6];
    unsigned char *unk14;
    short Be_flg;
    unsigned char pad1A[2];
    unsigned char unk1C;
    unsigned char pad1D[0x17];
    short Pos_x;
    short Pos_y;
    short Pos_z;
    unsigned short unk3A;
} ESP_WORK;

extern ESP_WORK *D_800DCB88;
extern s32 D_800DCB80;
extern void (*D_8009D824[])(void);

extern s32 func_8004FB78(s32 *, s32, s32, s32);
extern s32 func_8005278C(short, short);

void func_8001FBD0(void) {
    s32 sp10[3];
    s32 ground;
    s32 temp_v1;
    unsigned char idx;
    ESP_WORK *pEsp;

    ground = func_8005278C(D_800DCB88->Pos_x, D_800DCB88->Pos_z);
    if ((ground != 0) && (ground < D_800DCB88->Pos_y)) {
        pEsp = D_800DCB88;
        pEsp->Routine0 = 0;
        pEsp->Be_flg = 0;
    }
    pEsp = D_800DCB88;
    if (pEsp->Speed_x < 0) {
        pEsp->Add_x = 0;
        pEsp->Speed_x = 0;
    }
    pEsp = D_800DCB88;
    sp10[0] = pEsp->Pos_x;
    sp10[1] = pEsp->Pos_y - 900;
    sp10[2] = pEsp->Pos_z;
    ground = func_8004FB78(sp10, 2, 0x2000, 0);
    temp_v1 = sp10[1] + 900;
    sp10[1] = temp_v1;
    if (ground < temp_v1) {
        D_8009D824[D_800DCB88->unk02]();
        return;
    }
    if (D_800DCB80 != 0) {
        idx = (ground != (s32) D_800DCB88->unk14) ? D_800DCB88->unk02 : D_800DCB88->unk03;
        D_8009D824[idx]();
    }
    D_800DCB88->unk14 = (unsigned char *) ground;
}
