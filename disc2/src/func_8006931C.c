/* identical to func_8006931C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s16 D_800D47D4;
extern s16 D_800D47D6[];
void func_800772C4(s32 arg0, u32 arg1);
s32 func_8006E7A8(s16 arg0, s16 arg1);

void func_8006931C(void) {
    register u32 flag;
    register s16 *pRoomNo;

    flag = 0;
    switch (D_800D47D4) {
    case 0:
        break;
    case 1:
        flag = 0x1E;
        break;
    case 2:
        flag = 0x3A;
        break;
    case 3:
        flag = 0x48;
        break;
    case 4:
        flag = 0x59;
        break;
    case 5:
        flag = 99;
        break;
    case 6:
        flag = 0x7B;
        break;
    }
    pRoomNo = &D_800D47D6[0];
    flag += *pRoomNo;
    func_800772C4((s32)pRoomNo + 0xEE, flag);
    flag = func_8006E7A8(D_800D47D4, *pRoomNo);
    func_800772C4((s32)pRoomNo + 0xEA, flag);
}
