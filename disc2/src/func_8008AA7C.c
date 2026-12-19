/* identical to func_8008AAC4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 D_800C3D50[];
extern u8 D_800C3D54;
extern u8 D_800C3D60[];
extern u8 D_800C3D64;
extern void func_8008B160(s32);
extern void func_8008BD40(s32, u8 *);

u8 func_8008AA7C(s32 arg0) {
    s32 var_v1;
    u8 var_v0;

    func_8008B160(0);
    if (*(s32 *)D_800C3D60 == 1)
    {
      var_v1 = 4;
    }
    else
    {
        var_v1 = *(s32 *)D_800C3D50 == 1;
    }
    if (var_v1 == 4)
    {
        *(s32 *)D_800C3D60 = 0;
        func_8008BD40(arg0, D_800C3D60 + 5);
        return D_800C3D64;
    }
    if (var_v1 == 1)
    {
        *(s32 *)D_800C3D50 = 0;
        func_8008BD40(arg0, D_800C3D50 + 5);
        return D_800C3D54;
    }
    return 0;
}
