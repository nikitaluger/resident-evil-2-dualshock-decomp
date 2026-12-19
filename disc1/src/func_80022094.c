typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
} VECTOR;

typedef struct {
    u8 Routine0;
    u8 Routine1;
    u8 pad2[2];
    u16 Transx;
    u16 Transy;
    u8 pad8;
    u8 Add_y;
    u8 padA[4];
    s16 Speed_y;
    u8 pad10[0x34 - 0x10];
    s16 Pos_x;
    s16 Pos_y;
    s16 Pos_z;
    u16 Mag;
} ESP_WORK;

extern ESP_WORK *gEspCurrent;

s32 func_800527B4(s16 Pos_x, s16 Pos_z);
s32 scaCheckFloor(VECTOR *pVec, s32 Kind, s32 Floor, s32 Flg);
void func_80021A48(void);

void func_80022094(void) {
    VECTOR tvec;
    u16 mag;
    register s32 ground;
    register s32 water;
    s32 trans_x;

    water = func_800527B4(gEspCurrent->Pos_x, gEspCurrent->Pos_z);
    if (water != 0 && water < gEspCurrent->Pos_y) {
        gEspCurrent->Add_y = 0;
        gEspCurrent->Speed_y = 0;
        gEspCurrent->Pos_y = (s16)water;
    }
    tvec.vx = gEspCurrent->Pos_x;
    tvec.vy = gEspCurrent->Pos_y;
    tvec.vz = gEspCurrent->Pos_z;
    ground = scaCheckFloor(&tvec, 2, 0x2000, 0);
    if (ground < tvec.vy) {
        gEspCurrent->Add_y = 0;
        gEspCurrent->Speed_y = 0;
    }
    if (gEspCurrent->Transy > 0x1000) {
        gEspCurrent->Routine0 = 0;
        gEspCurrent->Routine1 = 0x39;
        trans_x = gEspCurrent->Transx & 0xFFFF;
        gEspCurrent->Transx = (u16)(gEspCurrent->Transx + trans_x / 10);
        gEspCurrent->Transy = (u16)(gEspCurrent->Transy - (gEspCurrent->Transy * 300) / 1000);
    } else {
        mag = gEspCurrent->Mag;
        gEspCurrent->Transx = 0x1100;
        gEspCurrent->Transy = 0xA00;
        gEspCurrent->Mag = (u16)(mag + (mag * 0x1E) / 100);
        func_80021A48();
    }
}
