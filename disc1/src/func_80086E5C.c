s32 cdIssueCommandSync();

extern s32 D_800ACD64[];
extern s32 gCdCallbackSync;
extern u8 gCdStatus;

s32 func_80086E5C(u8 arg0, s32 arg1, s32 arg2) {
    s32 i;
    s32 idx;
    s32 *base;
    s32 *p;
    s32 saved;
    s32 result;

    idx = arg0 & 0xFF;
    base = D_800ACD64;
    saved = gCdCallbackSync;
    i = 3;
    p = &base[idx];
    result = 0;
    do {
        gCdCallbackSync = 0;
        if ((idx != 1) && (gCdStatus & 0x10)) {
            cdIssueCommandSync(1, 0, 0, 0);
        }
        if ((arg1 != 0) && (*p != 0) && (cdIssueCommandSync(2, arg1, arg2, 0) != 0)) {
            goto retry;
        }
        gCdCallbackSync = saved;
        if (cdIssueCommandSync(arg0 & 0xFF, arg1, arg2, 0) == 0) {
            goto done;
        }
    retry:
        ;
    } while (--i != -1);
    gCdCallbackSync = saved;
    result = -1;
done:
    return result + 1;
}
