void mojiPrintf(s32 arg0, s32 arg1, s32 arg2, s32 *arg3);

/**
 * Formats and queues a text print by combining color and priority into a moji
 * attribute word, then forwarding the position, attribute, and variadic
 * arguments to mojiPrintf.
 */
void printText(s32 x, s32 y, s32 color, s32 priority, s32 format) {
    color <<= 4;
    priority |= 0x200;
    mojiPrintf(x, y, color | priority, &format);
}
