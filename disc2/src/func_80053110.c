/* identical to func_80053138 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void func_800530C4(u8 *arg0, s32 arg1);
extern u8 D_800D7818[];
extern u8 D_800D8C80;

void func_80053110(u32 Task_level, u32 Evt_no) {
    s32 *pSpd;
    u32 i;
    u8 *pSce;
    u8 *pTask;

    pSce = (u8 *)D_800D7818;

    if (D_800D8C80 == 0) {
        if (Task_level >= 10) {
            Task_level = 2;
            pTask = pSce + Task_level * 0x174;

            while (pTask[1] && Task_level != 9) {
                Task_level++;
                pTask += 0x174;

                if (Task_level >= 10) return;
            }
        }
    } else {
        if (Task_level >= 14) {
            Task_level = 10;
            pTask = pSce + Task_level * 0x174;

            for (; pTask[1] && Task_level != 13; pTask += 0x174) {
                Task_level++;

                if (Task_level >= 14) return;
            }
        }
    }

    pTask = pSce + Task_level * 0x174;
    pTask[2] = 0;
    pSpd = (s32 *)(pTask + 0x158);
    i = 6;
    do {
        *pSpd++ = 0;
    } while (--i);

    func_800530C4(pTask, Evt_no);
}
