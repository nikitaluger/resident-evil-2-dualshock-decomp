typedef struct {
    u8 Cx;
    u8 Cy;
    u8 pad[2];
    u8 Con_buf[140];
    u8 Con_col_buf[140];
    u8 pad2[1];
    u8 Ccol;
} COM_WORK;

extern COM_WORK *gSelectMenuWork;

/**
 * Clears the select-menu text console: blanks the 140-character line buffer, zeroes its colour buffer,
 * and resets the cursor position and colour.
 */
void clearSelectMenuWork(void) {
    COM_WORK *work;
    u8 *conBuf;
    u8 *colBuf;
    u32 index;

    work = gSelectMenuWork;
    conBuf = work->Con_buf;
    colBuf = work->Con_col_buf;
    for (index = 0; index < 140; index++) {
        *conBuf++ = ' ';
        *colBuf++ = 0;
    }
    work->Ccol = 0;
    work->Cy = 0;
    work->Cx = 0;
}
