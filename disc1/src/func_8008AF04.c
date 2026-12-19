void func_8008BF3C();
extern s32 D_800AD238[];
extern s8 cdStatus;
extern s32 D_800AD244[];
extern s32 cdControlState[5];
extern s8 D_800AD264;
extern s8 D_800AD265;
extern s8 D_800AD26A;
extern s8 D_800AD26B;
extern s8 D_800AD26C;
extern s8 D_800AD26D;
extern s8 D_800AD26E;
extern s8 D_800AD26F;
extern s32 cdCmdTimeout;
extern s32 cdCmdCount;
extern s32 cdWaitTimer;
extern s32 D_800AD27C;

void func_8008AF04(void) {
    u8 *var_a0;
    s32 var_v1;
    s32 var_v1_2;
    u8 *var_v0;

    D_800AD238[0] = 0;
    var_v1 = 3;
    var_a0 = (u8 *)&D_800AD238[0] + 8;
    cdStatus = 0;
    do {
        *var_a0 = 0;
        var_v1 -= 1;
        var_a0 -= 1;
    } while (var_v1 >= 0);
    D_800AD244[0] = 0;
    var_v1 = 7;
    var_v0 = (u8 *)&D_800AD244[0] + 0xB;
    do {
        *var_v0 = 0;
        var_v1 -= 1;
        var_v0 -= 1;
    } while (var_v1 >= 0);
    cdControlState[0] = 0;
    cdControlState[1] = 2;
    cdControlState[2] = 0xE;
    cdControlState[3] = 0x15;
    cdControlState[4] = 0;
    D_800AD264 = 0;
    D_800AD265 = 0;
    func_8008BF3C(0, (u8 *)&cdControlState[0] + 0x16);
    D_800AD26A = 0;
    D_800AD26B = 0;
    D_800AD26C = 0;
    D_800AD26D = 0;
    D_800AD26E = 0;
    D_800AD26F = 0;
    cdCmdTimeout = 0;
    cdCmdCount = 1;
    cdWaitTimer = 0;
    D_800AD27C = 0;
}
