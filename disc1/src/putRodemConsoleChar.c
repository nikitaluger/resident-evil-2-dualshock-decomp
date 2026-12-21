typedef struct {
    unsigned char Cx;
    unsigned char Cy;
    unsigned char pad[2];
    unsigned char Con_buf[12][30];
} COM_WORK;

extern COM_WORK *gRodemWorkBuf;

/**
 * Writes one character into the Rodem terminal console buffer at the cursor cell (row Cy, column Cx).
 * Called by updateRodemInput.
 */
void putRodemConsoleChar(unsigned char moji) {
    COM_WORK *pConsole;

    pConsole = gRodemWorkBuf;
    pConsole->Con_buf[pConsole->Cy][pConsole->Cx] = moji;
}
