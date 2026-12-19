extern s32 D_800ACD64[];
extern s32 gCdCallbackSync;
extern u8 gCdStatus;
s32 CdSync(s32 arg0, s32 arg1);
s32 cdIssueCommandSync(s32 arg0, s32 arg1, s32 arg2, s32 arg3);

s32 func_800870C0(u8 arg0, s32 arg1, s32 arg2) {
    s32 temp_s3;
    s32 temp_s5;
    s32 var_s0;
    s32 var_v0;
s32 __repair_result_var_v0;
    s32 *entry;
    s32 *base;

    temp_s3 = arg0 & 0xFF;
    base = &D_800ACD64[0];
    temp_s5 = gCdCallbackSync;
    var_s0 = 3;
    entry = &base[temp_s3];
loop_1:
    gCdCallbackSync = 0;
    if ((temp_s3 != 1) && (gCdStatus & 0x10)) {
        cdIssueCommandSync(1, 0, 0, 0);
    }
    if ((arg1 != 0) && (*entry != 0) && (cdIssueCommandSync(2, arg1, arg2, 0) != 0)) {
        goto dec;
    }
    gCdCallbackSync = temp_s5;
    __repair_result_var_v0 = cdIssueCommandSync(arg0 & 0xFF, arg1, arg2, 0);
    if (__repair_result_var_v0 == 0) {
        var_v0 = 0;
        goto end;
    }
dec:
    var_s0 -= 1;
    var_v0 = -1;
    if (var_s0 != -1) {
        goto loop_1;
    }
    gCdCallbackSync = temp_s5;
end:
    if (var_v0 != 0) {
        return 0;
    }
    return CdSync(0, arg2) == 2;
}
