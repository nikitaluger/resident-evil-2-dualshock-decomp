void updateEnemyRoot(void *arg0, s32 *arg1, s32 arg2, s32 arg3);
void footSetPlayer(void *arg0, s32 arg1, s32 arg2);
extern void (*gPlayerRoutineTable[])(void *, s32, s32);

/**
 * Per-frame player update: initialises the target position and status flags for early routines,
 * dispatches the player's current action through gPlayerRoutineTable, then toggles the foot flags and
 * calls footSetPlayer for each active foot.
 */
void updatePlayerRoutine(void *arg0, s32 arg1, s32 arg2) {
    s32 sp10[3];
    s32 callArg1;
    s32 callArg2;
    u16 newFootFlags;
    u16 temp_v1;
    u16 footFlags;

    callArg1 = arg1;
    callArg2 = arg2;
    if (*(u8 *)((u8 *)arg0 + 8) < 0x10U) {
        temp_v1 = *(u16 *)((u8 *)arg0 + 0x10E);
        if (!(temp_v1 & 0x4000)) {
            *(u16 *)((u8 *)arg0 + 0x10E) = temp_v1 | 0x5000;
        }
        if (!(*(u16 *)((u8 *)arg0 + 0x10E) & 0x1000)) {
            sp10[0] = *(s16 *)((u8 *)arg0 + 0x1D8);
            sp10[2] = *(s16 *)((u8 *)arg0 + 0x1DA);
            sp10[1] = 0;
            updateEnemyRoot(arg0, sp10, 0, 0);
        }
    }
    if ((u32)(*(u8 *)((u8 *)arg0 + 8) - 0x10) < 0x10U) {
        callArg1 = *(s32 *)((u8 *)arg0 + 0x108);
        callArg2 = *(s32 *)((u8 *)arg0 + 0x17C);
    }
    footFlags = *(u16 *)((u8 *)arg0 + 0x1CC);
    if (!(footFlags & 0x10)) {
        gPlayerRoutineTable[*(u8 *)((u8 *)arg0 + 5)](arg0, callArg1, callArg2);
    } else if (!(footFlags & 0x20)) {
        gPlayerRoutineTable[*(u8 *)((u8 *)arg0 + 5)](arg0, callArg1, callArg2);
    }
    newFootFlags = *(u16 *)((u8 *)arg0 + 0x1CC) ^ 0x20;
    *(u16 *)((u8 *)arg0 + 0x1CC) = newFootFlags;
    if (newFootFlags & 1) {
        footSetPlayer(arg0, 0, 0);
    }
    if (*(u16 *)((u8 *)arg0 + 0x1CC) & 2) {
        footSetPlayer(arg0, 0, 1);
    }
}
