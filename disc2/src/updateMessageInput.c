typedef struct {
    u8 cursor;      /* 0x000 */
    u8 pad1[0x2D7];
    u8 length;      /* 0x2D8 */
    u8 selected;    /* 0x2D9 */
    u8 pad2[4];     /* 0x2DA */
    u8 active;      /* 0x2DE */
    u8 pad3[5];     /* 0x2DF */
    u8 buffer[16];  /* 0x2E4 */
} MessageInput;

extern MessageInput *gMessageWork;
extern u8 D_80010BA4;
s32 charIndexToCode(s32);
void putConsoleChar(u8);
s32 rodemCursorInput(void);
s32 advanceMessageText(s32, void *, s32 *);

/**
 * Processes one step of message-window input. Given a character limit and a
 * key, it appends the selected character to the buffer, handles backspace and
 * line terminators, and echoes characters to the console. When a line is
 * flushed it converts the buffered character indices to display codes and
 * advances the message text.
 */
s32 updateMessageInput(u32 maxLength, u32 key) {
    s32 pos[2];
    MessageInput *work;
    u32 idx;

    work = gMessageWork;
    pos[0] = 0;
    if (rodemCursorInput() == 0) {
        return 0;
    }
    work->active = 1;
    if (work->selected == 1) {
        work->length = 0;
        goto flush;
    }
    if (maxLength == 0) {
        switch (key) {
        case 0:
            work->buffer[work->length] = work->selected;
            if (work->selected == 0x1A) {
                work->length = 1;
                putConsoleChar(0x59);
            } else if (work->selected != 0xF) {
                return 0;
            } else {
                work->length = 1;
                putConsoleChar(0x4E);
            }
            goto flush;
        case 1:
            work->buffer[work->length] = work->selected;
            if (work->selected == 2) {
                work->length = 1;
                putConsoleChar(0x41);
            } else if (work->selected == 3) {
                work->length = 1;
                putConsoleChar(0x42);
            } else if (work->selected == 4) {
                work->length = 1;
                putConsoleChar(0x43);
            } else if (work->selected == 5) {
                work->length = 1;
                putConsoleChar(0x44);
            } else {
                return 0;
            }
            goto flush;
        case 2:
            work->length = 1;
            goto flush;
        default:
            return 0;
        }
    } else {
        switch (work->selected) {
        case 0x1C:
flush:
            advanceMessageText(0, &D_80010BA4, pos);
            for (idx = 0; idx < work->length; idx++) {
                work->buffer[idx] = charIndexToCode(work->buffer[idx]);
            }
            work->buffer[idx] = 0;
            work->length = 0;
            return 1;
        case 0x1D:
            if (work->length != 0) {
                work->cursor--;
                work->length--;
                putConsoleChar(0x20);
            }
            return 0;
        default:
            if (work->length < maxLength) {
                if (key != 0) {
                    putConsoleChar(0x2A);
                } else {
                    putConsoleChar(charIndexToCode(work->selected));
                }
                work->buffer[work->length] = work->selected;
                work->cursor++;
                work->length++;
            }
            return 0;
        }
    }
}
