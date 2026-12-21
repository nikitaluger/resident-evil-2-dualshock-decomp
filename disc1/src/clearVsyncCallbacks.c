/* identical to clearInterruptEnv (matched), with its names changed by decompdecomp */
/* Zeroes count 32-bit words starting at dest; used by initVsync to clear the 8-entry vsync callback table. */ void clearVsyncCallbacks(s32 *dest, s32 count) {
    u8 frame[8];
    s32 end = count - 1;

    if (count != 0) {
        do {
            *dest = 0;
            end--;
            dest++;
        } while (end != -1);
    }
}
