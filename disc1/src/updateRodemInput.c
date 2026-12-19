typedef struct {
    u8 cursorX;      /* 0x000 */
    u8 pad1[0x2D7];
    u8 inputLen;     /* 0x2D8 */
    u8 selectedKey;  /* 0x2D9 */
    u8 pad2[4];      /* 0x2DA */
    u8 cursorAdjust; /* 0x2DE */
    u8 pad3[5];      /* 0x2DF */
    u8 inputBuf[16]; /* 0x2E4 */
} RodemWork;

extern RodemWork *gRodemWorkBuf;
extern u8 s_rodemNewlineMsg;
s32 rodemKeyToAscii(s32);
void putRodemConsoleChar(u8);
s32 rodemCursorInput(void);
s32 printRodemMessage(s32, void *, s32 *);

/**
 * Handles RODEM terminal input after a key selection.
 * In text-entry mode (maxLen != 0), it appends typed characters, handles backspace,
 * and flushes the buffer on Enter. In selection mode (maxLen == 0), it accepts only
 * the keys allowed by the given mode and flushes the corresponding response.
 * Returns 1 when an input sequence was completed/flushed, or 0 otherwise.
 */
s32 updateRodemInput(u32 maxLen, u32 mode) {
    s32 sp10[2];
    RodemWork *work;
    u32 i;

    work = gRodemWorkBuf;
    sp10[0] = 0;
    if (rodemCursorInput() == 0) {
        return 0;
    }
    work->cursorAdjust = 1;
    if (work->selectedKey == 1) {
        work->inputLen = 0;
        goto flush;
    }
    if (maxLen == 0) {
        switch (mode) {
        case 0:
            work->inputBuf[work->inputLen] = work->selectedKey;
            if (work->selectedKey == 0x1A) {
                work->inputLen = 1;
                putRodemConsoleChar(0x59);
            } else if (work->selectedKey != 0xF) {
                return 0;
            } else {
                work->inputLen = 1;
                putRodemConsoleChar(0x4E);
            }
            goto flush;
        case 1:
            work->inputBuf[work->inputLen] = work->selectedKey;
            if (work->selectedKey == 2) {
                work->inputLen = 1;
                putRodemConsoleChar(0x41);
            } else if (work->selectedKey == 3) {
                work->inputLen = 1;
                putRodemConsoleChar(0x42);
            } else if (work->selectedKey == 4) {
                work->inputLen = 1;
                putRodemConsoleChar(0x43);
            } else if (work->selectedKey == 5) {
                work->inputLen = 1;
                putRodemConsoleChar(0x44);
            } else {
                return 0;
            }
            goto flush;
        case 2:
            work->inputLen = 1;
            goto flush;
        default:
            return 0;
        }
    } else {
        switch (work->selectedKey) {
        case 0x1C:
flush:
            printRodemMessage(0, &s_rodemNewlineMsg, sp10);
            for (i = 0; i < work->inputLen; i++) {
                work->inputBuf[i] = rodemKeyToAscii(work->inputBuf[i]);
            }
            work->inputBuf[i] = 0;
            work->inputLen = 0;
            return 1;
        case 0x1D:
            if (work->inputLen != 0) {
                work->cursorX--;
                work->inputLen--;
                putRodemConsoleChar(0x20);
            }
            return 0;
        default:
            if (work->inputLen < maxLen) {
                if (mode != 0) {
                    putRodemConsoleChar(0x2A);
                } else {
                    putRodemConsoleChar(rodemKeyToAscii(work->selectedKey));
                }
                work->inputBuf[work->inputLen] = work->selectedKey;
                work->cursorX++;
                work->inputLen++;
            }
            return 0;
        }
    }
}
