s32 isEventFlagSet(s32 arg0, u32 arg1);
void stageSoundEffect(s32 arg0, s32 arg1);
u32 CdRead(u32 arg0, u32 *arg1, u32 arg2, u8 *arg3);
void LoadImage(s16 *arg0, s32 arg1);
void DrawSync(s32 arg0);
void initMapScreenSprtBlocks(void);
extern u8 gStatus;
extern u8 gStatus_Sub_rtn1;
extern u8 gStatusMapNo;
extern u8 gStatusBlinkTimer;
extern u8 gStatusBlinkSw;
extern u8 gGame[];
extern s32 gSystemFlg;
extern s32 gKeyTrigger;
extern u8 gMapUpFloorTable[];
extern u8 gMapDownFloorTable[];
extern u8 gMapStageLoadTbl[];
extern u8 D_800A9414[];
extern u8 D_800A9418[];
extern u8 D_800A941A[];
extern u8 D_800A941B[];
extern u8 gMapDownFloorFlags;
extern u16 gMapSectionSectorLo;
extern u8 gMapSectionSectorHi;
extern s32 Cd_Fsize;
extern s32 Cd_Fsector;
extern s16 Cd_file_no;
extern u8 Cd_Fsum;
extern u8 cdMsgMapFile[];

/**
 * Handles the map-screen menu state: blinks the cursor, processes left/right selection and cancel
 * input, or loads the selected map image from CD and displays it.
 */
void updateMapScreenMenu(void) {
    u8 *pBF0;
    u8 *pCC;
    s32 *pCF;
    u8 temp_s2;
    u8 temp_a1;
    s32 temp_v1;
    s32 temp_a2;
    struct {
        s16 f0;
        s16 f2;
        s16 f4;
        s16 f6;
    } sp;

    pBF0 = &gStatus;
    pCC = gGame;
    switch (gStatus_Sub_rtn1) {
    case 0:
        temp_s2 = gStatusMapNo;
        if (gStatusBlinkSw != 0) {
            if (gStatusBlinkTimer < 0xA) {
                gStatusBlinkSw = 0;
            }
            gStatusBlinkTimer -= 2;
        } else {
            if (gStatusBlinkTimer >= 0x51) {
                gStatusBlinkSw = 1;
            }
            gStatusBlinkTimer += 2;
        }
        pCF = &gSystemFlg;
        if ((*pCF < 0) && (*(pBF0 + 0x1A) >= 2)) {
            if (*(u16 *)(pCC + 0x211C) & 0x1000) {
                temp_a1 = *(gMapUpFloorTable + *(pBF0 + 0x1A));
                if ((temp_a1 >= 2) && (isEventFlagSet((s32)((u8 *)pCF + 0x4D94), (u32)temp_a1) != 0)) {
                    *(pBF0 + 0x1A) = *(gMapUpFloorTable + *(pBF0 + 0x1A));
                }
            }
            if (*(u16 *)(pCC + 0x211C) & 0x4000) {
                temp_a1 = *(gMapDownFloorTable + *(pBF0 + 0x1A));
                if ((temp_a1 >= 2) && (isEventFlagSet((s32)&gMapDownFloorFlags, (u32)temp_a1) != 0)) {
                    *(pBF0 + 0x1A) = *(gMapDownFloorTable + *(pBF0 + 0x1A));
                }
            }
            if (temp_s2 != *(pBF0 + 0x1A)) {
                *(pBF0 + 2) = 1;
                stageSoundEffect(0x04040000, 0);
                return;
            }
        }
        if ((gKeyTrigger & 0x4000) || (*(s32 *)(pCC + 0x2128) & 0x6000)) {
            stageSoundEffect(0x04050000, 0);
            *(pBF0 + 1) = 0;
        }
        break;
    case 1:
        temp_a2 = *(u16 *)(gMapStageLoadTbl + (gStatusMapNo << 3)) * 8;
        temp_v1 = (gMapSectionSectorHi << 0x10) + gMapSectionSectorLo;
        Cd_file_no = 0xAB;
        Cd_Fsector = temp_v1;
        Cd_Fsize = *(s32 *)(D_800A9414 + temp_a2);
        Cd_Fsum = *(D_800A941B + temp_a2);
        Cd_Fsector = temp_v1 + ((*(D_800A941A + temp_a2) << 0x10) + *(u16 *)(D_800A9418 + temp_a2));
        CdRead(0xAB, (u32 *)0x801A0000, 2, cdMsgMapFile);
        sp.f0 = 0x1C0;
        sp.f2 = 0x100;
        sp.f4 = 0x40;
        sp.f6 = 0x100;
        LoadImage(&sp, 0x801A0000);
        DrawSync(0);
        initMapScreenSprtBlocks();
        gStatusBlinkSw = 0;
        gStatusBlinkTimer = 2;
        gStatus_Sub_rtn1 = 0;
        break;
    }
}
