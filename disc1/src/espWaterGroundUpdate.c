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

s32 scaCheckWaterHeight(s16 Pos_x, s16 Pos_z);
s32 scaCheckFloor(VECTOR *pVec, s32 Kind, s32 Floor, s32 Flg);
void espSpawnWaterSplash(void);

/**
 * Per-frame update for the current ESP effect: clamps its Y to the water surface or floor under it
 * (clearing Y velocity on contact), then either shrinks its X/Y scale factors or resets them and grows
 * its magnification while spawning the water splash.
 */
void espWaterGroundUpdate(void) {
    VECTOR vec;
    u16 curMag;
    register s32 groundY;
    register s32 waterY;
    s32 transX;

    waterY = scaCheckWaterHeight(gEspCurrent->Pos_x, gEspCurrent->Pos_z);
    if (waterY != 0 && waterY < gEspCurrent->Pos_y) {
        gEspCurrent->Add_y = 0;
        gEspCurrent->Speed_y = 0;
        gEspCurrent->Pos_y = (s16)waterY;
    }
    vec.vx = gEspCurrent->Pos_x;
    vec.vy = gEspCurrent->Pos_y;
    vec.vz = gEspCurrent->Pos_z;
    groundY = scaCheckFloor(&vec, 2, 0x2000, 0);
    if (groundY < vec.vy) {
        gEspCurrent->Add_y = 0;
        gEspCurrent->Speed_y = 0;
    }
    if (gEspCurrent->Transy > 0x1000) {
        gEspCurrent->Routine0 = 0;
        gEspCurrent->Routine1 = 0x39;
        transX = gEspCurrent->Transx & 0xFFFF;
        gEspCurrent->Transx = (u16)(gEspCurrent->Transx + transX / 10);
        gEspCurrent->Transy = (u16)(gEspCurrent->Transy - (gEspCurrent->Transy * 300) / 1000);
    } else {
        curMag = gEspCurrent->Mag;
        gEspCurrent->Transx = 0x1100;
        gEspCurrent->Transy = 0xA00;
        gEspCurrent->Mag = (u16)(curMag + (curMag * 0x1E) / 100);
        espSpawnWaterSplash();
    }
}
