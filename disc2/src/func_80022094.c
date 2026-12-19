/* identical to func_80022094 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

extern ESP_WORK *D_800DCB88;

s32 func_8005278C(s16 Pos_x, s16 Pos_z);
s32 func_8004FB78(VECTOR *pVec, s32 Kind, s32 Floor, s32 Flg);
void func_80021A48(void);

void func_80022094(void) {
    VECTOR tvec;
    u16 mag;
    register s32 ground;
    register s32 water;
    s32 trans_x;

    water = func_8005278C(D_800DCB88->Pos_x, D_800DCB88->Pos_z);
    if (water != 0 && water < D_800DCB88->Pos_y) {
        D_800DCB88->Add_y = 0;
        D_800DCB88->Speed_y = 0;
        D_800DCB88->Pos_y = (s16)water;
    }
    tvec.vx = D_800DCB88->Pos_x;
    tvec.vy = D_800DCB88->Pos_y;
    tvec.vz = D_800DCB88->Pos_z;
    ground = func_8004FB78(&tvec, 2, 0x2000, 0);
    if (ground < tvec.vy) {
        D_800DCB88->Add_y = 0;
        D_800DCB88->Speed_y = 0;
    }
    if (D_800DCB88->Transy > 0x1000) {
        D_800DCB88->Routine0 = 0;
        D_800DCB88->Routine1 = 0x39;
        trans_x = D_800DCB88->Transx & 0xFFFF;
        D_800DCB88->Transx = (u16)(D_800DCB88->Transx + trans_x / 10);
        D_800DCB88->Transy = (u16)(D_800DCB88->Transy - (D_800DCB88->Transy * 300) / 1000);
    } else {
        mag = D_800DCB88->Mag;
        D_800DCB88->Transx = 0x1100;
        D_800DCB88->Transy = 0xA00;
        D_800DCB88->Mag = (u16)(mag + (mag * 0x1E) / 100);
        func_80021A48();
    }
}
