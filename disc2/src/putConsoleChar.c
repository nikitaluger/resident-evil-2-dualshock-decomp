/* 12x30 character console for the message window: Cx/Cy is the write cursor. */
typedef struct {
    u8 Cx;              /* 0x00: cursor column (0..29) */
    u8 Cy;              /* 0x01: cursor row (0..11) */
    u8 pad[2];
    u8 Con_buf[12][30]; /* 0x04: one character code per cell */
} COM_WORK;

extern COM_WORK *gMessageWork;

/**
 * Stores one character code into the message window's 12x30 console buffer at the
 * current cursor cell (row Cy, column Cx).  The cursor is not advanced; callers
 * echo text here as they process their own input.
 */
void putConsoleChar(u8 charCode) {
    COM_WORK *console;

    console = gMessageWork;
    console->Con_buf[console->Cy][console->Cx] = charCode;
}
