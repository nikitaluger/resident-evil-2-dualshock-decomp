s32 isEventFlagSet(s32 arg0, u32 arg1);
void stageSoundEffect(s32 arg0, s32 arg1);
u32 CdRead(u32 arg0, u32 *arg1, u32 arg2, u8 *arg3);
void LoadImage(s16 *arg0, s32 arg1);
void DrawSync(s32 arg0);
void initMapScreenSprtBlocks(void);
void mapScreenDrawMap(void);
s32 getRoomBgmId(u32 arg0, u32 room);
void mapScreenDrawGrid(void);
extern u8 gStatus;
extern u8 gStatus_Sub_rtn1;
extern u8 gStatusExitFlg;
extern u8 gGame[];
extern s32 gSystemFlg[];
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
extern s16 Save_stage_no;
extern s16 Room_no;

/**
 * Map screen state machine: state 0 loads the map TIM from CD and sets up the draw environment, states
 * 1 and 2 animate the map window in and out, state 3 handles map-page and exit input while drawing the
 * map, and state 4 reloads the TIM after a page change.
 */
void mapScreenMain(void) {
    u8 *pBF0;
    u8 *pCC;
    s32 *pCF;
    u8 temp_s2;
    u8 temp_a1;
    s32 temp_v1_0;
    s32 temp_v1_4;
    s32 temp_a2_0;
    s32 temp_a2_4;
    s32 temp_v0;
    struct {
        s16 f0;
        s16 f2;
        s16 f4;
        s16 f6;
    } sp;

    pBF0 = &gStatus;
    pCC = gGame;
    gStatusExitFlg = 0;
    switch (gStatus_Sub_rtn1) {
    case 0:
        temp_a1 = getRoomBgmId(Save_stage_no, Room_no);
        *(pBF0 + 0x1A) = temp_a1;
        temp_a2_0 = *(u16 *)(gMapStageLoadTbl + (*(pBF0 + 0x1A) << 3)) * 8;
        temp_v1_0 = (gMapSectionSectorHi << 0x10) + gMapSectionSectorLo;
        Cd_file_no = 0xAB;
        Cd_Fsector = temp_v1_0;
        Cd_Fsize = *(s32 *)(D_800A9414 + temp_a2_0);
        Cd_Fsum = *(D_800A941B + temp_a2_0);
        Cd_Fsector = temp_v1_0 + ((*(D_800A941A + temp_a2_0) << 0x10) + *(u16 *)(D_800A9418 + temp_a2_0));
        CdRead(0xAB, (u32 *)0x801A0000, 2, cdMsgMapFile);
        sp.f0 = 0x1C0;
        sp.f2 = 0x100;
        sp.f4 = 0x40;
        sp.f6 = 0x100;
        LoadImage(&sp, 0x801A0000);
        DrawSync(0);
        *(pBF0 + 2) = 1;
        *(pBF0 + 3) = 0;
        *(s16 *)(pBF0 + 0x58) = 0;
        *(s16 *)(pBF0 + 0x5A) = 0;
        initMapScreenSprtBlocks();
        break;
    case 1:
        if ((*(pBF0 + 3))++ >= 0xD) {
            *(pBF0 + 2) = 3;
            *(pBF0 + 3) = 0;
            stageSoundEffect(0x04090000, 0);
        }
        *(u16 *)(pBF0 + 0x3C) -= 0x16;
        *(u16 *)(pBF0 + 0x46) -= 0x13;
        *(u16 *)(pBF0 + 0x34) += 0x15;
        *(u16 *)(pBF0 + 0x3A) += 0x15;
        break;
    case 2:
        if ((*(pBF0 + 3))++ >= 0xD) {
            *(pBF0 + 1) = 2;
            *(pBF0 + 2) = 0;
            *(pBF0 + 3) = 0;
        }
        *(u16 *)(pBF0 + 0x3C) += 0x16;
        *(u16 *)(pBF0 + 0x46) += 0x13;
        *(u16 *)(pBF0 + 0x34) -= 0x15;
        *(u16 *)(pBF0 + 0x3A) -= 0x15;
        break;
    case 3:
        temp_s2 = *(pBF0 + 0x1A);
        if (*(pBF0 + 0x29) != 0) {
            if (*(pBF0 + 0x28) < 0xA) {
                *(pBF0 + 0x29) = 0;
            }
            *(pBF0 + 0x28) -= 2;
        } else {
            if (*(pBF0 + 0x28) >= 0x51) {
                *(pBF0 + 0x29) = 1;
            }
            *(pBF0 + 0x28) += 2;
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
                *(pBF0 + 2) = 4;
                stageSoundEffect(0x04040000, 0);
            }
        }
        if (*(s32 *)(pCC + 0x2128) & 0x2000) {
            *(pBF0 + 2) = 2;
            stageSoundEffect(0x04050000, 0);
        }
        if (*(pBF0 + 2) == 3) {
            mapScreenDrawMap();
        }
        break;
    case 4:
        temp_a2_4 = *(u16 *)(gMapStageLoadTbl + (*(pBF0 + 0x1A) << 3));
        temp_a2_4 <<= 3;
        temp_v1_4 = (gMapSectionSectorHi << 0x10) + gMapSectionSectorLo;
        Cd_file_no = 0xAB;
        Cd_Fsector = temp_v1_4;
        Cd_Fsize = *(s32 *)(D_800A9414 + temp_a2_4);
        Cd_Fsum = *(D_800A941B + temp_a2_4);
        Cd_Fsector = temp_v1_4 + ((*(D_800A941A + temp_a2_4) << 0x10) + *(u16 *)(D_800A9418 + temp_a2_4));
        CdRead(0xAB, (u32 *)0x801A0000, 2, cdMsgMapFile);
        sp.f0 = 0x1C0;
        sp.f2 = 0x100;
        sp.f4 = 0x40;
        sp.f6 = 0x100;
        LoadImage(&sp, 0x801A0000);
        DrawSync(0);
        initMapScreenSprtBlocks();
        *(pBF0 + 0x28) = 2;
        *(pBF0 + 0x29) = 0;
        *(pBF0 + 0x2) = 3;
        break;
    }
    mapScreenDrawGrid();
}
