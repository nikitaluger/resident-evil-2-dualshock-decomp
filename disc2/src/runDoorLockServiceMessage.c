/* identical to func_8003A9F4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void openMessageWindow(s32 arg0, s32 arg1);
typedef struct {
    u8 Id;
    u8 Num;
    u8 Size;
    u8 pad;
} ITEM_WORK;

u32 animateMessageWindow(void);
void renderMessageTextSprites(s32 arg0);
void buildMessageSprites(u32 arg0);
s32 updateMessageInput(u32 arg0, u32 arg1);
u32 advanceMessageText(u32 arg0, u8 *arg1, u32 *arg2);
void openMessageWindow(s32 arg0, s32 arg1);
void clearMessageText(void);
void closeMessageWindow(u32 arg0);
int findItemSlotById(unsigned int id);
void compactInventoryItems(void);
s32 startMessage(u16 arg0, s16 arg1, s32 arg2, s32 arg3);
void taskSleep(s32 arg0);
void soundEffect(u32 arg0, s32 arg1);
void setBitFlag(s32 arg0, u32 arg1);
s32 checkBitFlag(s32 arg0, u32 arg1);

extern u8 D_80010BCC[];
extern u8 D_80010C00[];
extern u8 D_80010C24[];
extern u8 D_80010C48[];
extern u8 D_80010C78[];
extern u8 D_80010C7C[];
extern u8 D_80010CA8[];
extern u8 D_80010CCC[];
extern u8 gDoorLockMsgText[];
extern u16 gDoorLockMsgTextOfs;
extern u16 D_800A3E26;
extern u16 D_800A3E28;
extern u16 D_800A3E2A;
extern u16 D_800A3E2C;
extern u16 D_800A3E2E;
extern u16 D_800A3E30;
extern u16 D_800A3E32;
extern u16 D_800A3E34;
extern u16 D_800A3E36;
extern s32 gDoorLockMsgAck;
extern s32 gDoorLockMsgStatus;
extern u8 gDoorLockMsgInputMode;
extern u8 gDoorLockKeyItemSlot;
extern s32 gDoorLockMsgTextLinePtr;
extern s32 gDoorLockMsgTextPtr;
extern u16 pad1Trigger;
extern s32 gKeyHeld;
extern s32 gWorkAllocPtr[];
extern u8 gMessageRequest;
extern s32 gGameStatusFlag;
extern u8 gCurCutId;
extern u8 gMsgWinState;
extern u8 gMsgWinAnimState;
extern s16 gViewIndex[];
extern u8 gCommonFlags[];
extern ITEM_WORK g_itemIdBySlot[];
extern u8 gItemUseFlags[];
extern u8 g_mojiMessItem;
extern u8 gBgChangeFlag;
extern void *gMessageWork;

/**
 * Runs the door-lock service terminal message sequence: shows hall door lock status, prompts for the
 * ID card, and plays the unlock/cutscene steps before closing the message window.
 */
void runDoorLockServiceMessage(void) {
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

    pCom = gMessageWork;
    if (animateMessageWindow() == 0) {
        switch (gDoorLockMsgInputMode) {
        case 0:
            if ((gDoorLockMsgStatus != 0) && ((gKeyHeld & 0x1000) != 0)) {
                gDoorLockMsgAck = 1;
            }
            break;
        case 1:
            if (gDoorLockMsgStatus != 0) {
                if ((pad1Trigger & 0xF0) != 0) {
                    gDoorLockMsgAck = gDoorLockMsgInputMode;
                }
                if ((pad1Trigger & 0xF) != 0) {
                    gDoorLockMsgAck = gDoorLockMsgInputMode;
                }
            }
            break;
        }
        if (gDoorLockMsgAck != 0) {
            gDoorLockMsgTextPtr = 0;
            gDoorLockMsgTextLinePtr = 0;
        }
        var_s3 = gMsgWinState;
        switch (var_s3) {
        case 0:
            temp_v1 = gWorkAllocPtr;
            temp = *temp_v1;
            temp_a2 = temp + 0x53E0;
            pCom = (void *) temp;
            gMessageWork = pCom;
            *temp_v1 = temp_a2;
            openMessageWindow(gMessageRequest >> 4, 1);
            temp_v0 = findItemSlotById(0x35);
            gDoorLockKeyItemSlot = temp_v0;
            if ((s8) temp_v0 < 0) {
                temp_v0 = findItemSlotById(0x35);
                gDoorLockKeyItemSlot = temp_v0;
            }
            gDoorLockMsgStatus = 0;
            gDoorLockMsgAck = 0;
            gMsgWinState = 1;
        case 1:
            gDoorLockMsgTextPtr = (s32) (gDoorLockMsgText + gDoorLockMsgTextOfs);
            advanceMessageText(1, D_80010BCC, (u32 *) &gDoorLockMsgStatus);
            if ((gDoorLockMsgStatus & gDoorLockMsgAck) != 0) {
                gMsgWinState = 2;
            }
            break;
        case 2:
            if (checkBitFlag((s32) gCommonFlags, 0x46) != 0) {
                gDoorLockMsgTextLinePtr = (s32) (gDoorLockMsgText + D_800A3E26);
                gDoorLockMsgTextPtr = (s32) (gDoorLockMsgText + D_800A3E28);
                advanceMessageText(1, D_80010C00, (u32 *) &gDoorLockMsgStatus);
                if ((gDoorLockMsgStatus & gDoorLockMsgAck) != 0) {
                    gMsgWinState = 0xB;
                }
            } else {
                gDoorLockMsgTextLinePtr = (s32) (gDoorLockMsgText + D_800A3E2A);
                gDoorLockMsgTextPtr = (s32) (gDoorLockMsgText + D_800A3E2C);
                advanceMessageText(1, D_80010C24, (u32 *) &gDoorLockMsgStatus);
                if ((gDoorLockMsgStatus & gDoorLockMsgAck) != 0) {
                    gMsgWinState = 3;
                }
            }
            break;
        case 3:
            gDoorLockMsgTextLinePtr = (s32) (gDoorLockMsgText + D_800A3E2E);
            gDoorLockMsgTextPtr = (s32) (gDoorLockMsgText + D_800A3E30);
            advanceMessageText(1, D_80010C48, (u32 *) &gDoorLockMsgStatus);
            if ((gDoorLockMsgStatus & gDoorLockMsgAck) != 0) {
                if (checkBitFlag((s32) gCommonFlags, 0x46) != 0) {
                    gMsgWinState = 0xB;
                } else {
                    gMsgWinState = 4;
                }
            }
            break;
        case 4:
            temp_v0 = findItemSlotById(0x35);
            if (temp_v0 >= 0) {
                g_mojiMessItem = 0x35;
                startMessage(0, 0x100, 7, (s32) 0xFF000000U);
            } else {
                gMsgWinState = 0xB;
            }
            gMsgWinState = 5;
            break;
        case 5:
            temp_s0 = gItemUseFlags;
            if ((temp_s0[0] & 0x80) == 0) {
                if (findItemSlotById(0x35) >= 0) {
                    if ((temp_s0[0] & 1) == 0) {
                        setBitFlag((s32) gCommonFlags, 0x46);
                        temp_v0 = findItemSlotById(0x35);
                        g_itemIdBySlot[temp_v0].Id = 0;
                        g_itemIdBySlot[temp_v0].Num = 0;
                        g_itemIdBySlot[temp_v0].Size = 0;
                        compactInventoryItems();
                        gMsgWinState = 6;
                    } else {
                        advanceMessageText(0, D_80010C78, (u32 *) &gDoorLockMsgStatus);
                        clearMessageText();
                        gMsgWinState = 0xB;
                    }
                } else {
                    gMsgWinState = 0xB;
                    advanceMessageText(0, D_80010C78, (u32 *) &gDoorLockMsgStatus);
                }
            }
            break;
        case 6:
            gDoorLockMsgTextPtr = (s32) (gDoorLockMsgText + D_800A3E32);
            advanceMessageText(1, D_80010C7C, (u32 *) &gDoorLockMsgStatus);
            if (gDoorLockMsgStatus != 0) {
                gMsgWinState = 7;
            }
            break;
        case 7:
            temp_a0 = (u8 *) gViewIndex;
            var_s2 = *(s16 *) temp_a0;
            if (((gGameStatusFlag & 0x40000000) == 0) || (checkBitFlag((s32) (temp_a0 + 0x214), 0x11) == 0)) {
                gCurCutId = 9;
                gBgChangeFlag = 1;
                for (var_s0 = 0; var_s0 < 60; var_s0++) {
                    taskSleep(1);
                }
                soundEffect(0x02120000U, 0);
                for (var_s0 = 0; var_s0 < 60; var_s0++) {
                    taskSleep(1);
                }
            }
            gCurCutId = 2;
            gBgChangeFlag = 1;
            for (var_s0 = 0; var_s0 < 60; var_s0++) {
                taskSleep(1);
            }
            soundEffect(0x02120000U, 0);
            for (var_s0 = 0; var_s0 < 60; var_s0++) {
                taskSleep(1);
            }
            if ((gGameStatusFlag & 0x40000000) != 0) {
                gCurCutId = 0xC;
                gBgChangeFlag = 1;
                for (var_s0 = 0; var_s0 < 60; var_s0++) {
                    taskSleep(1);
                }
                soundEffect(0x02120000U, 0);
                for (var_s0 = 0; var_s0 < 60; var_s0++) {
                    taskSleep(1);
                }
            }
            gBgChangeFlag = 1;
            gCurCutId = var_s2;
            gMsgWinState = 8;
            break;
        case 8:
            gDoorLockMsgTextPtr = (s32) (gDoorLockMsgText + D_800A3E34);
            advanceMessageText(1, D_80010CA8, (u32 *) &gDoorLockMsgStatus);
            if ((gDoorLockMsgStatus & gDoorLockMsgAck) != 0) {
                gMsgWinState = 0xB;
            }
            break;
        case 9:
            gDoorLockMsgTextPtr = (s32) (gDoorLockMsgText + D_800A3E36);
            advanceMessageText(1, D_80010CCC, (u32 *) &gDoorLockMsgStatus);
            gDoorLockMsgInputMode = 1;
            if ((gDoorLockMsgStatus & gDoorLockMsgAck) != 0) {
                clearMessageText();
                gMsgWinState = 0xB;
                gDoorLockMsgInputMode = 0;
            }
            break;
        case 10:
            if (updateMessageInput(0, 2) != 0) {
                clearMessageText();
                gMsgWinAnimState = 2;
                gMsgWinState = 0xB;
            }
            break;
        case 11:
            closeMessageWindow(1);
            return;
        default:
            break;
        }
        if (*(u8 *) ((u8 *) pCom + 0x2D9) == 1) {
            *(u8 *) ((u8 *) pCom + 0x2D9) = 0;
            gMsgWinState = 0xB;
        }
    }
    if (((gDoorLockMsgAck & gDoorLockMsgStatus) != 0) || (var_s3 != gMsgWinState)) {
        gDoorLockMsgStatus = 0;
        gDoorLockMsgAck = 0;
        gDoorLockMsgTextPtr = 0;
        gDoorLockMsgTextLinePtr = 0;
    }
    renderMessageTextSprites(1);
    buildMessageSprites(0x16C);
}
