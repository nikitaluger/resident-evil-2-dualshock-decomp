/* identical to func_8003B264 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void openMessageWindow(s32 arg0, s32 arg1);
typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;

extern s32 gMsgWinAck;
extern s32 gMsgTextStatus;
extern u8 gMsgWinInputMode;
extern s8 gMsgWinMsgWork0;
extern s8 gMsgWinScratch2;
extern u16 pad1Trigger;
extern s32 gKeyHeld;
extern s32 gWorkAllocPtr[];
extern s32 gGameStatusFlag[];
extern u8 gMessageRequest;
extern u8 gMsgWinState;
extern u8 gMsgWinAnimState;
extern u8 *gMessageWork;
extern s32 D_80010D0C[];
extern s32 D_80010D28[];
extern s32 D_80010D60[];
extern s32 D_80010D8C[];
extern s32 D_80010DB4[];
extern s32 D_80010DCC[];
extern s32 D_80010DD4[];
extern s32 D_80010E08[];
extern s32 D_80010E24[];
extern s32 D_80010E4C[];
extern s32 D_80010E68[];

s32 animateMessageWindow(void);
void openMessageWindow(s32, s32);
void advanceMessageText(s32, s32 *, s32 *);
s32 updateMessageInput(s32, s32);
s32 biosStrcmp(s32, s32 *);
void clearMessageText(void);
void setBitFlag(s32, s32);
void closeMessageWindow(s32);
void renderMessageTextSprites(s32);
s32 buildMessageSprites(s32);

/**
 * Message-window state machine for scripted text: it requests the next message, feeds it to the text
 * parser, waits for the player to confirm, handles the special "register fingerprint" branch, and
 * closes the window when the sequence ends. It also resets the pending key/confirm flags when the
 * state changes.
 */
void updateMessageWindow(void) {
    u8 *pMsg;
    s32 stateAtEntry;

    pMsg = gMessageWork;
    if (animateMessageWindow() == 0) {
        switch (gMsgWinInputMode) {
        case 0:
            if (gMsgTextStatus != 0 && (gKeyHeld & 0x1000)) {
                gMsgWinAck = 1;
            }
            break;
        case 1:
            if (gMsgTextStatus != 0) {
                if (pad1Trigger & 0xF0) {
                    gMsgWinAck = 1;
                }
                if (pad1Trigger & 0xF) {
                    gMsgWinAck = 1;
                }
            }
            break;
        }
        if (gMsgWinAck != 0) {
            gMsgWinScratch2 = 0;
            gMsgWinMsgWork0 = 0;
        }
        stateAtEntry = gMsgWinState;
        switch (stateAtEntry) {
        case 0: {
            s32 *pWorkPtr = gWorkAllocPtr;
            pMsg = gMessageWork = (u8 *)pWorkPtr[0];
            pWorkPtr[0] = (s32)pMsg + 0x53E0;
            if (gGameStatusFlag[0] & 0x200) {
                openMessageWindow(gMessageRequest >> 4, 0);
                advanceMessageText(0, D_80010D0C, &gMsgTextStatus);
            } else {
                openMessageWindow(gMessageRequest >> 4, 1);
            }
            gMsgTextStatus = 0;
            gMsgWinAck = 0;
            if (gGameStatusFlag[0] & 0x200) {
                gMsgWinState = 8;
                break;
            }
            gMsgWinState = 1;
        }
        /* fall through */
        case 1:
            do { advanceMessageText(1, D_80010D28, &gMsgTextStatus); } while (0);
            if (gMsgTextStatus != 0) {
                gMsgWinState = 2;
            }
            break;
        case 2:
            advanceMessageText(1, D_80010D60, &gMsgTextStatus);
            if ((gMsgTextStatus & gMsgWinAck) != 0) {
                gMsgWinState = 3;
            }
            break;
        case 3:
            advanceMessageText(1, D_80010D8C, &gMsgTextStatus);
            if (gMsgTextStatus != 0) {
                gMsgWinState = 4;
            }
            break;
        case 4:
            advanceMessageText(1, D_80010DB4, &gMsgTextStatus);
            if ((gMsgTextStatus & gMsgWinAck) != 0) {
                gMsgWinState = 5;
                gMsgWinAnimState = 1;
            }
            break;
        case 5:
            if (updateMessageInput(8, 0) != 0) {
                gMsgWinAnimState = 2;
                if (biosStrcmp((s32)(pMsg + 0x2E4), D_80010DCC) == 0) {
                    gMsgWinState = 7;
                    clearMessageText();
                } else {
                    gMsgWinState = 6;
                }
            }
            break;
        case 6:
            advanceMessageText(1, D_80010DD4, &gMsgTextStatus);
            if ((gMsgTextStatus & gMsgWinAck) != 0) {
                gMsgWinState = 4;
            }
            break;
        case 7:
            advanceMessageText(1, D_80010E08, &gMsgTextStatus);
            if ((gMsgTextStatus & gMsgWinAck) != 0) {
                gGameStatusFlag[0] |= 0x200;
                setBitFlag((s32)gGameStatusFlag + 0x4C7C, 0x5B);
                gMsgWinState = 0xC;
            }
            break;
        case 8:
            advanceMessageText(1, D_80010E24, &gMsgTextStatus);
            if (gMsgTextStatus != 0) {
                gMsgWinState = 9;
            }
            break;
        case 9:
            advanceMessageText(1, D_80010E4C, &gMsgTextStatus);
            if ((gMsgTextStatus & gMsgWinAck) != 0) {
                gMsgWinState = 0xA;
            }
            break;
        case 0xA:
            advanceMessageText(1, D_80010E68, &gMsgTextStatus);
            if ((gMsgTextStatus & gMsgWinAck) != 0) {
                gGameStatusFlag[0] &= ~0x200;
                closeMessageWindow(1);
                return;
            }
            break;
        case 0xB:
            closeMessageWindow(1);
            return;
        case 0xC:
            closeMessageWindow(0);
            return;
        }
        if (pMsg[0x2D9] == 1) {
            pMsg[0x2D9] = 0;
            gMsgWinState = 0xB;
        }
    }
    if ((gMsgWinAck & gMsgTextStatus) || stateAtEntry != gMsgWinState) {
        gMsgTextStatus = 0;
        gMsgWinAck = 0;
        gMsgWinScratch2 = 0;
        gMsgWinMsgWork0 = 0;
    }
    renderMessageTextSprites(1);
    buildMessageSprites(0x16C);
}
