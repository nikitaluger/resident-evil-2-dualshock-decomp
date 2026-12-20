extern u8 gCdCmdResult[];
extern u8 gCdCmdResultCode;
extern u8 gCdDataResult[];
extern u8 gCdDataResultCode;
extern void func_8008B1A8(s32);
extern void cdResultCopy(s32, u8 *);

u8 func_8008AAC4(s32 arg0) {
    s32 var_v1;
    u8 var_v0;

    func_8008B1A8(0);
    if (*(s32 *)gCdDataResult == 1)
    {
      var_v1 = 4;
    }
    else
    {
        var_v1 = *(s32 *)gCdCmdResult == 1;
    }
    if (var_v1 == 4)
    {
        *(s32 *)gCdDataResult = 0;
        cdResultCopy(arg0, gCdDataResult + 5);
        return gCdDataResultCode;
    }
    if (var_v1 == 1)
    {
        *(s32 *)gCdCmdResult = 0;
        cdResultCopy(arg0, gCdCmdResult + 5);
        return gCdCmdResultCode;
    }
    return 0;
}
