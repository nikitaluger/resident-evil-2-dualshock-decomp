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
s32 isEventFlagSet(s32 arg0, u32 arg1);

extern u8 D_80010BCC[];
extern u8 D_80010C00[];
extern u8 D_80010C24[];
extern u8 D_80010C48[];
extern u8 D_80010C78[];
extern u8 D_80010C7C[];
extern u8 D_80010CA8[];
extern u8 D_80010CCC[];
extern u8 gRodemMessageText[];
extern u16 gRodemMsgOffsets;
extern u16 D_800A3E6A;
extern u16 D_800A3E6C;
extern u16 D_800A3E6E;
extern u16 D_800A3E70;
extern u16 D_800A3E72;
extern u16 D_800A3E74;
extern u16 D_800A3E76;
extern u16 D_800A3E78;
extern u16 D_800A3E7A;
extern s32 gRodemKeyAccepted;
extern s32 gRodemPrintDone;
extern u8 gRodemAnyKeyMode;
extern u8 gRodemIdCardSlot;
extern s32 gRodemMsgLine1Ptr;
extern s32 gRodemMsgLine2Ptr;
extern u16 gPadTrigger1;
extern s32 gKeyHeld;
extern s32 gRodemBufPtr[];
extern u8 gRodemTerminalConfig;
extern s32 gGameStatusFlags;
extern u8 gNextCutNo;
extern u8 gRodemTerminalState;
extern u8 gRodemTerminalSubstep;
extern s16 gCutNo[];
extern u8 Common_flg[];
extern ITEM_WORK Inventory[];
extern u8 gMessageFlags[];
extern u8 gMessItemId;
extern u8 gBgChangeFlag;
extern void *gRodemWorkBuf;

/**
 * Rodem terminal state machine for the RPD hall-door lock service: advances terminal states, shows
 * door-lock / ID-card messages, finds the ID card item slot, and triggers cutscene changes.
 */
void updateRodemTerminal(void) {
    void *workPtr;
    u32 state;
    s32 cutNo;
    s32 i;
    s32 slot;
    s32 bufVal;
    s32 nextBufVal;
    s32 *bufPtr;
    u8 *msgFlags;
    u8 *cutPtr;

    workPtr = gRodemWorkBuf;
    if (updateRodemWindow() == 0) {
        switch (gRodemAnyKeyMode) {
        case 0:
            if ((gRodemPrintDone != 0) && ((gKeyHeld & 0x1000) != 0)) {
                gRodemKeyAccepted = 1;
            }
            break;
        case 1:
            if (gRodemPrintDone != 0) {
                if ((gPadTrigger1 & 0xF0) != 0) {
                    gRodemKeyAccepted = gRodemAnyKeyMode;
                }
                if ((gPadTrigger1 & 0xF) != 0) {
                    gRodemKeyAccepted = gRodemAnyKeyMode;
                }
            }
            break;
        }
        if (gRodemKeyAccepted != 0) {
            gRodemMsgLine2Ptr = 0;
            gRodemMsgLine1Ptr = 0;
        }
        state = gRodemTerminalState;
        switch (state) {
        case 0:
            bufPtr = gRodemBufPtr;
            bufVal = *bufPtr;
            nextBufVal = bufVal + 0x53E0;
            workPtr = (void *) bufVal;
            gRodemWorkBuf = workPtr;
            *bufPtr = nextBufVal;
            openRodemTerminal(gRodemTerminalConfig >> 4, 1);
            slot = findItemSlotById(0x35);
            gRodemIdCardSlot = slot;
            if ((s8) slot < 0) {
                slot = findItemSlotById(0x35);
                gRodemIdCardSlot = slot;
            }
            gRodemPrintDone = 0;
            gRodemKeyAccepted = 0;
            gRodemTerminalState = 1;
        case 1:
            gRodemMsgLine2Ptr = (s32) (gRodemMessageText + gRodemMsgOffsets);
            printRodemMessage(1, D_80010BCC, (u32 *) &gRodemPrintDone);
            if ((gRodemPrintDone & gRodemKeyAccepted) != 0) {
                gRodemTerminalState = 2;
            }
            break;
        case 2:
            if (isEventFlagSet((s32) Common_flg, 0x46) != 0) {
                gRodemMsgLine1Ptr = (s32) (gRodemMessageText + D_800A3E6A);
                gRodemMsgLine2Ptr = (s32) (gRodemMessageText + D_800A3E6C);
                printRodemMessage(1, D_80010C00, (u32 *) &gRodemPrintDone);
                if ((gRodemPrintDone & gRodemKeyAccepted) != 0) {
                    gRodemTerminalState = 0xB;
                }
            } else {
                gRodemMsgLine1Ptr = (s32) (gRodemMessageText + D_800A3E6E);
                gRodemMsgLine2Ptr = (s32) (gRodemMessageText + D_800A3E70);
                printRodemMessage(1, D_80010C24, (u32 *) &gRodemPrintDone);
                if ((gRodemPrintDone & gRodemKeyAccepted) != 0) {
                    gRodemTerminalState = 3;
                }
            }
            break;
        case 3:
            gRodemMsgLine1Ptr = (s32) (gRodemMessageText + D_800A3E72);
            gRodemMsgLine2Ptr = (s32) (gRodemMessageText + D_800A3E74);
            printRodemMessage(1, D_80010C48, (u32 *) &gRodemPrintDone);
            if ((gRodemPrintDone & gRodemKeyAccepted) != 0) {
                if (isEventFlagSet((s32) Common_flg, 0x46) != 0) {
                    gRodemTerminalState = 0xB;
                } else {
                    gRodemTerminalState = 4;
                }
            }
            break;
        case 4:
            slot = findItemSlotById(0x35);
            if (slot >= 0) {
                gMessItemId = 0x35;
                mojiSetMessage(0, 0x100, 7, (s32) 0xFF000000U);
            } else {
                gRodemTerminalState = 0xB;
            }
            gRodemTerminalState = 5;
            break;
        case 5:
            msgFlags = gMessageFlags;
            if ((msgFlags[0] & 0x80) == 0) {
                if (findItemSlotById(0x35) >= 0) {
                    if ((msgFlags[0] & 1) == 0) {
                        setFlagBit((s32) Common_flg, 0x46);
                        slot = findItemSlotById(0x35);
                        Inventory[slot].Id = 0;
                        Inventory[slot].Num = 0;
                        Inventory[slot].Size = 0;
                        removeInventoryItem();
                        gRodemTerminalState = 6;
                    } else {
                        printRodemMessage(0, D_80010C78, (u32 *) &gRodemPrintDone);
                        clearRodemConsole();
                        gRodemTerminalState = 0xB;
                    }
                } else {
                    gRodemTerminalState = 0xB;
                    printRodemMessage(0, D_80010C78, (u32 *) &gRodemPrintDone);
                }
            }
            break;
        case 6:
            gRodemMsgLine2Ptr = (s32) (gRodemMessageText + D_800A3E76);
            printRodemMessage(1, D_80010C7C, (u32 *) &gRodemPrintDone);
            if (gRodemPrintDone != 0) {
                gRodemTerminalState = 7;
            }
            break;
        case 7:
            cutPtr = (u8 *) gCutNo;
            cutNo = *(s16 *) cutPtr;
            if (((gGameStatusFlags & 0x40000000) == 0) || (isEventFlagSet((s32) (cutPtr + 0x214), 0x11) == 0)) {
                gNextCutNo = 9;
                gBgChangeFlag = 1;
                for (i = 0; i < 60; i++) {
                    TaskSleep(1);
                }
                stageSoundEffect(0x02120000U, 0);
                for (i = 0; i < 60; i++) {
                    TaskSleep(1);
                }
            }
            gNextCutNo = 2;
            gBgChangeFlag = 1;
            for (i = 0; i < 60; i++) {
                TaskSleep(1);
            }
            stageSoundEffect(0x02120000U, 0);
            for (i = 0; i < 60; i++) {
                TaskSleep(1);
            }
            if ((gGameStatusFlags & 0x40000000) != 0) {
                gNextCutNo = 0xC;
                gBgChangeFlag = 1;
                for (i = 0; i < 60; i++) {
                    TaskSleep(1);
                }
                stageSoundEffect(0x02120000U, 0);
                for (i = 0; i < 60; i++) {
                    TaskSleep(1);
                }
            }
            gBgChangeFlag = 1;
            gNextCutNo = cutNo;
            gRodemTerminalState = 8;
            break;
        case 8:
            gRodemMsgLine2Ptr = (s32) (gRodemMessageText + D_800A3E78);
            printRodemMessage(1, D_80010CA8, (u32 *) &gRodemPrintDone);
            if ((gRodemPrintDone & gRodemKeyAccepted) != 0) {
                gRodemTerminalState = 0xB;
            }
            break;
        case 9:
            gRodemMsgLine2Ptr = (s32) (gRodemMessageText + D_800A3E7A);
            printRodemMessage(1, D_80010CCC, (u32 *) &gRodemPrintDone);
            gRodemAnyKeyMode = 1;
            if ((gRodemPrintDone & gRodemKeyAccepted) != 0) {
                clearRodemConsole();
                gRodemTerminalState = 0xB;
                gRodemAnyKeyMode = 0;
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
        if (*(u8 *) ((u8 *) workPtr + 0x2D9) == 1) {
            *(u8 *) ((u8 *) workPtr + 0x2D9) = 0;
            gRodemTerminalState = 0xB;
        }
    }
    if (((gRodemKeyAccepted & gRodemPrintDone) != 0) || (state != gRodemTerminalState)) {
        gRodemPrintDone = 0;
        gRodemKeyAccepted = 0;
        gRodemMsgLine2Ptr = 0;
        gRodemMsgLine1Ptr = 0;
    }
    renderRodemText(1);
    flushRodemText(0x16C);
}
