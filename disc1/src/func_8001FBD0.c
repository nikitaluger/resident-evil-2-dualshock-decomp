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

extern ESP_WORK *gEspCurrent;
extern s32 gScaCollisionFlags;
extern void (*gEspRoutines[])(void);

extern s32 scaCheckFloor(s32 *, s32, s32, s32);
extern s32 scaCheckWaterHeight(short, short);

void func_8001FBD0(void) {
    s32 sp10[3];
    s32 ground;
    s32 temp_v1;
    unsigned char idx;
    ESP_WORK *pEsp;

    ground = scaCheckWaterHeight(gEspCurrent->Pos_x, gEspCurrent->Pos_z);
    if ((ground != 0) && (ground < gEspCurrent->Pos_y)) {
        pEsp = gEspCurrent;
        pEsp->Routine0 = 0;
        pEsp->Be_flg = 0;
    }
    pEsp = gEspCurrent;
    if (pEsp->Speed_x < 0) {
        pEsp->Add_x = 0;
        pEsp->Speed_x = 0;
    }
    pEsp = gEspCurrent;
    sp10[0] = pEsp->Pos_x;
    sp10[1] = pEsp->Pos_y - 900;
    sp10[2] = pEsp->Pos_z;
    ground = scaCheckFloor(sp10, 2, 0x2000, 0);
    temp_v1 = sp10[1] + 900;
    sp10[1] = temp_v1;
    if (ground < temp_v1) {
        gEspRoutines[gEspCurrent->unk02]();
        return;
    }
    if (gScaCollisionFlags != 0) {
        idx = (ground != (s32) gEspCurrent->unk14) ? gEspCurrent->unk02 : gEspCurrent->unk03;
        gEspRoutines[idx]();
    }
    gEspCurrent->unk14 = (unsigned char *) ground;
}
