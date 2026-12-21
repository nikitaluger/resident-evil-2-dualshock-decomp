/* identical to func_8007FA84 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 svmVSetUp(s16 arg0, s16 arg1);
extern u8 gVabLoadState[];
extern u8 *g_svmPg;

/**
 * Reads one 16-byte attribute entry of a VAB program into the caller's buffer, after making sure the
 * program's VAB is set up; returns 0 on success and -1 when that program is not loaded.
 */
s32 svmGetProgAtr(s16 arg0, s16 arg1, u8 *arg2) {
    s32 entryOfs;

    if (gVabLoadState[arg0] == 1) {
        svmVSetUp(arg0, arg1);
        entryOfs = arg1 * 0x10;
        arg2[0] = *(u8 *)(entryOfs + (s32)g_svmPg);
        arg2[1] = *(u8 *)(entryOfs + (s32)g_svmPg + 1);
        arg2[2] = *(u8 *)(entryOfs + (s32)g_svmPg + 2);
        arg2[3] = *(u8 *)(entryOfs + (s32)g_svmPg + 3);
        arg2[4] = *(u8 *)(entryOfs + (s32)g_svmPg + 4);
        *(u16 *)(arg2 + 6) = *(u16 *)(entryOfs + (s32)g_svmPg + 6);
        return 0;
    }
    return -1;
}
