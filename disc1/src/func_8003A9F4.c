typedef struct {
    u8 Id;
    u8 Num;
    u8 Size;
    u8 pad;
} ITEM_WORK;

u32 updateRodemWindow(void);
void renderRodemText(s32 arg0);
void flushRodemText(u32 arg0);
s32 updateRodemInput(u32 arg0, u32 arg1);
u32 printRodemMessage(u32 arg0, u8 *arg1, u32 *arg2);
void openRodemTerminal(s32 arg0, s32 arg1);
void clearRodemConsole(void);
void closeRodemTerminal(u32 arg0);
int findItemSlotById(unsigned int id);
void removeInventoryItem(void);
s32 mojiSetMessage(u16 arg0, s16 arg1, s32 arg2, s32 arg3);
void TaskSleep(s32 arg0);
void stageSoundEffect(u32 arg0, s32 arg1);
void setFlagBit(s32 arg0, u32 arg1);
s32 Check_event_flg(s32 arg0, u32 arg1);

extern u8 D_80010BCC[];
extern u8 D_80010C00[];
extern u8 D_80010C24[];
extern u8 D_80010C48[];
extern u8 D_80010C78[];
extern u8 D_80010C7C[];
extern u8 D_80010CA8[];
extern u8 D_80010CCC[];
extern u8 D_800A3DC8[];
extern u16 D_800A3E68;
extern u16 D_800A3E6A;
extern u16 D_800A3E6C;
extern u16 D_800A3E6E;
extern u16 D_800A3E70;
extern u16 D_800A3E72;
extern u16 D_800A3E74;
extern u16 D_800A3E76;
extern u16 D_800A3E78;
extern u16 D_800A3E7A;
extern s32 D_800A3E7C;
extern s32 D_800A3E80;
extern u8 D_800A3E84;
extern u8 D_800C3B48;
extern s32 D_800C3B50;
extern s32 D_800C3B54;
extern u16 gKeyPressed;
extern s32 gKeyHeld;
extern s32 gRodemBufPtr[];
extern u8 D_800CFB7C;
extern s32 gStatusFlags;
extern u8 D_800CFBF2;
extern u8 gRodemTerminalState;
extern u8 gRodemTerminalSubstep;
extern s16 Cut_no[];
extern u8 Common_flg[];
extern ITEM_WORK D_800D4A3C[];
extern u8 D_800E873C[];
extern u8 gMessItemId;
extern u8 D_800DFC1B;
extern void *gRodemWorkBuf;

void func_8003A9F4(void) {
    void *pCom;
    u32 var_s3;
    s32 var_s2;
    s32 var_s0;
    s32 temp_v0;
    s32 temp;
    s32 temp_a2;
    s32 *temp_v1;
    u8 *temp_s0;
    u8 *temp_a0;

    pCom = gRodemWorkBuf;
    if (updateRodemWindow() == 0) {
        switch (D_800A3E84) {
        case 0:
            if ((D_800A3E80 != 0) && ((gKeyHeld & 0x1000) != 0)) {
                D_800A3E7C = 1;
            }
            break;
        case 1:
            if (D_800A3E80 != 0) {
                if ((gKeyPressed & 0xF0) != 0) {
                    D_800A3E7C = D_800A3E84;
                }
                if ((gKeyPressed & 0xF) != 0) {
                    D_800A3E7C = D_800A3E84;
                }
            }
            break;
        }
        if (D_800A3E7C != 0) {
            D_800C3B54 = 0;
            D_800C3B50 = 0;
        }
        var_s3 = gRodemTerminalState;
        switch (var_s3) {
        case 0:
            temp_v1 = gRodemBufPtr;
            temp = *temp_v1;
            temp_a2 = temp + 0x53E0;
            pCom = (void *) temp;
            gRodemWorkBuf = pCom;
            *temp_v1 = temp_a2;
            openRodemTerminal(D_800CFB7C >> 4, 1);
            temp_v0 = findItemSlotById(0x35);
            D_800C3B48 = temp_v0;
            if ((s8) temp_v0 < 0) {
                temp_v0 = findItemSlotById(0x35);
                D_800C3B48 = temp_v0;
            }
            D_800A3E80 = 0;
            D_800A3E7C = 0;
            gRodemTerminalState = 1;
        case 1:
            D_800C3B54 = (s32) (D_800A3DC8 + D_800A3E68);
            printRodemMessage(1, D_80010BCC, (u32 *) &D_800A3E80);
            if ((D_800A3E80 & D_800A3E7C) != 0) {
                gRodemTerminalState = 2;
            }
            break;
        case 2:
            if (Check_event_flg((s32) Common_flg, 0x46) != 0) {
                D_800C3B50 = (s32) (D_800A3DC8 + D_800A3E6A);
                D_800C3B54 = (s32) (D_800A3DC8 + D_800A3E6C);
                printRodemMessage(1, D_80010C00, (u32 *) &D_800A3E80);
                if ((D_800A3E80 & D_800A3E7C) != 0) {
                    gRodemTerminalState = 0xB;
                }
            } else {
                D_800C3B50 = (s32) (D_800A3DC8 + D_800A3E6E);
                D_800C3B54 = (s32) (D_800A3DC8 + D_800A3E70);
                printRodemMessage(1, D_80010C24, (u32 *) &D_800A3E80);
                if ((D_800A3E80 & D_800A3E7C) != 0) {
                    gRodemTerminalState = 3;
                }
            }
            break;
        case 3:
            D_800C3B50 = (s32) (D_800A3DC8 + D_800A3E72);
            D_800C3B54 = (s32) (D_800A3DC8 + D_800A3E74);
            printRodemMessage(1, D_80010C48, (u32 *) &D_800A3E80);
            if ((D_800A3E80 & D_800A3E7C) != 0) {
                if (Check_event_flg((s32) Common_flg, 0x46) != 0) {
                    gRodemTerminalState = 0xB;
                } else {
                    gRodemTerminalState = 4;
                }
            }
            break;
        case 4:
            temp_v0 = findItemSlotById(0x35);
            if (temp_v0 >= 0) {
                gMessItemId = 0x35;
                mojiSetMessage(0, 0x100, 7, (s32) 0xFF000000U);
            } else {
                gRodemTerminalState = 0xB;
            }
            gRodemTerminalState = 5;
            break;
        case 5:
            temp_s0 = D_800E873C;
            if ((temp_s0[0] & 0x80) == 0) {
                if (findItemSlotById(0x35) >= 0) {
                    if ((temp_s0[0] & 1) == 0) {
                        setFlagBit((s32) Common_flg, 0x46);
                        temp_v0 = findItemSlotById(0x35);
                        D_800D4A3C[temp_v0].Id = 0;
                        D_800D4A3C[temp_v0].Num = 0;
                        D_800D4A3C[temp_v0].Size = 0;
                        removeInventoryItem();
                        gRodemTerminalState = 6;
                    } else {
                        printRodemMessage(0, D_80010C78, (u32 *) &D_800A3E80);
                        clearRodemConsole();
                        gRodemTerminalState = 0xB;
                    }
                } else {
                    gRodemTerminalState = 0xB;
                    printRodemMessage(0, D_80010C78, (u32 *) &D_800A3E80);
                }
            }
            break;
        case 6:
            D_800C3B54 = (s32) (D_800A3DC8 + D_800A3E76);
            printRodemMessage(1, D_80010C7C, (u32 *) &D_800A3E80);
            if (D_800A3E80 != 0) {
                gRodemTerminalState = 7;
            }
            break;
        case 7:
            temp_a0 = (u8 *) Cut_no;
            var_s2 = *(s16 *) temp_a0;
            if (((gStatusFlags & 0x40000000) == 0) || (Check_event_flg((s32) (temp_a0 + 0x214), 0x11) == 0)) {
                D_800CFBF2 = 9;
                D_800DFC1B = 1;
                for (var_s0 = 0; var_s0 < 60; var_s0++) {
                    TaskSleep(1);
                }
                stageSoundEffect(0x02120000U, 0);
                for (var_s0 = 0; var_s0 < 60; var_s0++) {
                    TaskSleep(1);
                }
            }
            D_800CFBF2 = 2;
            D_800DFC1B = 1;
            for (var_s0 = 0; var_s0 < 60; var_s0++) {
                TaskSleep(1);
            }
            stageSoundEffect(0x02120000U, 0);
            for (var_s0 = 0; var_s0 < 60; var_s0++) {
                TaskSleep(1);
            }
            if ((gStatusFlags & 0x40000000) != 0) {
                D_800CFBF2 = 0xC;
                D_800DFC1B = 1;
                for (var_s0 = 0; var_s0 < 60; var_s0++) {
                    TaskSleep(1);
                }
                stageSoundEffect(0x02120000U, 0);
                for (var_s0 = 0; var_s0 < 60; var_s0++) {
                    TaskSleep(1);
                }
            }
            D_800DFC1B = 1;
            D_800CFBF2 = var_s2;
            gRodemTerminalState = 8;
            break;
        case 8:
            D_800C3B54 = (s32) (D_800A3DC8 + D_800A3E78);
            printRodemMessage(1, D_80010CA8, (u32 *) &D_800A3E80);
            if ((D_800A3E80 & D_800A3E7C) != 0) {
                gRodemTerminalState = 0xB;
            }
            break;
        case 9:
            D_800C3B54 = (s32) (D_800A3DC8 + D_800A3E7A);
            printRodemMessage(1, D_80010CCC, (u32 *) &D_800A3E80);
            D_800A3E84 = 1;
            if ((D_800A3E80 & D_800A3E7C) != 0) {
                clearRodemConsole();
                gRodemTerminalState = 0xB;
                D_800A3E84 = 0;
            }
            break;
        case 10:
            if (updateRodemInput(0, 2) != 0) {
                clearRodemConsole();
                gRodemTerminalSubstep = 2;
                gRodemTerminalState = 0xB;
            }
            break;
        case 11:
            closeRodemTerminal(1);
            return;
        default:
            break;
        }
        if (*(u8 *) ((u8 *) pCom + 0x2D9) == 1) {
            *(u8 *) ((u8 *) pCom + 0x2D9) = 0;
            gRodemTerminalState = 0xB;
        }
    }
    if (((D_800A3E7C & D_800A3E80) != 0) || (var_s3 != gRodemTerminalState)) {
        D_800A3E80 = 0;
        D_800A3E7C = 0;
        D_800C3B54 = 0;
        D_800C3B50 = 0;
    }
    renderRodemText(1);
    flushRodemText(0x16C);
}
