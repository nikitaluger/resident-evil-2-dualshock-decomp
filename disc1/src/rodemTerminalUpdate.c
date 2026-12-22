typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;

extern s32 gRodemKeyPressed;
extern s32 gRodemMessageDone;
extern u8 gRodemInputMode;
extern s8 D_800C3B60;
extern s8 D_800C3B64;
extern u16 gPadTrigger1;
extern s32 gKeyHeld;
extern s32 gRodemBufPtr[];
extern s32 gGameStatusFlags[];
extern u8 gRodemTerminalConfig;
extern u8 gRodemTerminalState;
extern u8 gRodemTerminalSubstep;
extern u8 *gRodemWorkBuf;
extern s32 s_rodemRegisterFingerprintPrompt[];
extern s32 s_rodemSystemHeader[];
extern s32 s_rodemStaffRegistryMsg[];
extern s32 s_rodemAccessingMsg[];
extern s32 s_rodemEnterNameMsg[];
extern s32 s_rodemGuestName[];
extern s32 s_rodemUnknownNameMsg[];
extern s32 s_rodemFingerprintMsg[];
extern s32 s_rodemPleaseWaitMsg[];
extern s32 s_rodemRegistrationCompleteMsg[];
extern s32 s_rodemGuestValidMsg[];

s32 updateRodemWindow(void);
void openRodemTerminal(s32, s32);
void printRodemMessage(s32, s32 *, s32 *);
s32 updateRodemInput(s32, s32);
s32 biosStrcmp(s32, s32 *);
void clearRodemConsole(void);
void setFlagBit(s32, s32);
void closeRodemTerminal(s32);
void renderRodemText(s32);
s32 flushRodemText(s32);

/**
 * Per-frame update for the RODEM computer terminal: reads key input, runs the message/registration
 * state machine (fingerprint check, name entry, guest registration) and renders the console text. When
 * the sequence ends it closes the terminal and restores the saved state.
 */
void rodemTerminalUpdate(void) {
    u8 *pWork;
    s32 state;

    pWork = gRodemWorkBuf;
    if (updateRodemWindow() == 0) {
        switch (gRodemInputMode) {
        case 0:
            if (gRodemMessageDone != 0 && (gKeyHeld & 0x1000)) {
                gRodemKeyPressed = 1;
            }
            break;
        case 1:
            if (gRodemMessageDone != 0) {
                if (gPadTrigger1 & 0xF0) {
                    gRodemKeyPressed = 1;
                }
                if (gPadTrigger1 & 0xF) {
                    gRodemKeyPressed = 1;
                }
            }
            break;
        }
        if (gRodemKeyPressed != 0) {
            D_800C3B64 = 0;
            D_800C3B60 = 0;
        }
        state = gRodemTerminalState;
        switch (state) {
        case 0: {
            s32 *cp = gRodemBufPtr;
            pWork = gRodemWorkBuf = (u8 *)cp[0];
            cp[0] = (s32)pWork + 0x53E0;
            if (gGameStatusFlags[0] & 0x200) {
                openRodemTerminal(gRodemTerminalConfig >> 4, 0);
                printRodemMessage(0, s_rodemRegisterFingerprintPrompt, &gRodemMessageDone);
            } else {
                openRodemTerminal(gRodemTerminalConfig >> 4, 1);
            }
            gRodemMessageDone = 0;
            gRodemKeyPressed = 0;
            if (gGameStatusFlags[0] & 0x200) {
                gRodemTerminalState = 8;
                break;
            }
            gRodemTerminalState = 1;
        }
        /* fall through */
        case 1:
            do { printRodemMessage(1, s_rodemSystemHeader, &gRodemMessageDone); } while (0);
            if (gRodemMessageDone != 0) {
                gRodemTerminalState = 2;
            }
            break;
        case 2:
            printRodemMessage(1, s_rodemStaffRegistryMsg, &gRodemMessageDone);
            if ((gRodemMessageDone & gRodemKeyPressed) != 0) {
                gRodemTerminalState = 3;
            }
            break;
        case 3:
            printRodemMessage(1, s_rodemAccessingMsg, &gRodemMessageDone);
            if (gRodemMessageDone != 0) {
                gRodemTerminalState = 4;
            }
            break;
        case 4:
            printRodemMessage(1, s_rodemEnterNameMsg, &gRodemMessageDone);
            if ((gRodemMessageDone & gRodemKeyPressed) != 0) {
                gRodemTerminalState = 5;
                gRodemTerminalSubstep = 1;
            }
            break;
        case 5:
            if (updateRodemInput(8, 0) != 0) {
                gRodemTerminalSubstep = 2;
                if (biosStrcmp((s32)(pWork + 0x2E4), s_rodemGuestName) == 0) {
                    gRodemTerminalState = 7;
                    clearRodemConsole();
                } else {
                    gRodemTerminalState = 6;
                }
            }
            break;
        case 6:
            printRodemMessage(1, s_rodemUnknownNameMsg, &gRodemMessageDone);
            if ((gRodemMessageDone & gRodemKeyPressed) != 0) {
                gRodemTerminalState = 4;
            }
            break;
        case 7:
            printRodemMessage(1, s_rodemFingerprintMsg, &gRodemMessageDone);
            if ((gRodemMessageDone & gRodemKeyPressed) != 0) {
                gGameStatusFlags[0] |= 0x200;
                setFlagBit((s32)gGameStatusFlags + 0x4C7C, 0x5B);
                gRodemTerminalState = 0xC;
            }
            break;
        case 8:
            printRodemMessage(1, s_rodemPleaseWaitMsg, &gRodemMessageDone);
            if (gRodemMessageDone != 0) {
                gRodemTerminalState = 9;
            }
            break;
        case 9:
            printRodemMessage(1, s_rodemRegistrationCompleteMsg, &gRodemMessageDone);
            if ((gRodemMessageDone & gRodemKeyPressed) != 0) {
                gRodemTerminalState = 0xA;
            }
            break;
        case 0xA:
            printRodemMessage(1, s_rodemGuestValidMsg, &gRodemMessageDone);
            if ((gRodemMessageDone & gRodemKeyPressed) != 0) {
                gGameStatusFlags[0] &= ~0x200;
                closeRodemTerminal(1);
                return;
            }
            break;
        case 0xB:
            closeRodemTerminal(1);
            return;
        case 0xC:
            closeRodemTerminal(0);
            return;
        }
        if (pWork[0x2D9] == 1) {
            pWork[0x2D9] = 0;
            gRodemTerminalState = 0xB;
        }
    }
    if ((gRodemKeyPressed & gRodemMessageDone) || state != gRodemTerminalState) {
        gRodemMessageDone = 0;
        gRodemKeyPressed = 0;
        D_800C3B64 = 0;
        D_800C3B60 = 0;
    }
    renderRodemText(1);
    flushRodemText(0x16C);
}
