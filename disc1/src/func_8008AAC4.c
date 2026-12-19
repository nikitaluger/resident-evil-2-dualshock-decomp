extern u8 D_800C3D98[];
extern u8 D_800C3D9C;
extern u8 D_800C3DA8[];
extern u8 D_800C3DAC;
extern void func_8008B1A8(s32);
extern void cdResultCopy(s32, u8 *);

u8 func_8008AAC4(s32 arg0) {
    s32 var_v1;
    u8 var_v0;

    func_8008B1A8(0);
    if (*(s32 *)D_800C3DA8 == 1)
    {
      var_v1 = 4;
    }
    else
    {
        var_v1 = *(s32 *)D_800C3D98 == 1;
    }
    if (var_v1 == 4)
    {
        *(s32 *)D_800C3DA8 = 0;
        cdResultCopy(arg0, D_800C3DA8 + 5);
        return D_800C3DAC;
    }
    if (var_v1 == 1)
    {
        *(s32 *)D_800C3D98 = 0;
        cdResultCopy(arg0, D_800C3D98 + 5);
        return D_800C3D9C;
    }
    return 0;
}
