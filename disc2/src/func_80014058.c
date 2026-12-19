/* identical to func_80014058 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s8 D_800D8C80;
extern s32 D_800D8C74;
extern u8 D_800D7818[];
extern u32 (*D_800A7484[])(u8 *arg0);

void func_80014058(void) {
    s32 Ifel_idx;
    u32 Op_result;
    u8 *pSce;
    u32 Task_idx;

    D_800D8C80 = 1;
    D_800D8C74 = 0x801A1008;
    for (Task_idx = 10; Task_idx < 0xE; Task_idx++) {
        pSce = D_800D7818 + Task_idx * 0x174;
        if (pSce[1] == 0) {
            continue;
        }
        while (1) {
            Op_result = D_800A7484[*(u8 *)*(u8 **)(pSce + 0x1C)](pSce);
            if (Op_result == 1) {
                continue;
            }
            if (Op_result == 2) {
                break;
            }
            if (((s8 *)(pSce + *(s8 *)(pSce + 2)))[4] < 0) {
                break;
            }
            Op_result = (u32)*(u32 **)(pSce + 0x140);
            *(u32 **)(pSce + 0x140) = (u32 *)(Op_result - 4);
            Ifel_idx = *(s8 *)(pSce + 2);
            *(u8 **)(pSce + 0x1C) = (u8 *)**(u32 ***)(pSce + 0x140);
            ((s8 *)(pSce + Ifel_idx))[4]--;
        }
    }
}
