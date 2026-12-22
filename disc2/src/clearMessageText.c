/* identical to func_8003A668 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    unsigned char Cx;
    unsigned char Cy;
    unsigned char pad[2];
    unsigned char Con_buf[12][30];
    unsigned char Con_col_buf[12][30];
    unsigned char pad2[3];
    unsigned char Ccol;
} COM_WORK;

extern COM_WORK *gMessageWork;

/**
 * Clears the message console text and color buffers (12x30 cells) to spaces/zero and resets the cursor
 * position and text color.
 */
void clearMessageText(void) {
    COM_WORK *msg;
    unsigned char *textPtr;
    unsigned char *colorPtr;
    unsigned int index;

    msg = gMessageWork;
    textPtr = &msg->Con_buf[0][0];
    colorPtr = &msg->Con_col_buf[0][0];
    for (index = 0; index < 360; index++) {
        *textPtr++ = ' ';
        *colorPtr++ = 0;
    }
    msg->Ccol = 0;
    msg->Cy = 0;
    msg->Cx = 0;
}
