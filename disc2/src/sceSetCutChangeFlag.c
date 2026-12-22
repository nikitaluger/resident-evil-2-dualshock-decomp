/* identical to func_800548C8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 gGameStatusFlag[];

/**
 * SCE opcode that sets or clears game-status bit 0x100 (camera/cut change flag)
 * based on the script parameter: clears when the parameter is 1, sets otherwise.
 * Advances the SCE task data pointer by 2 bytes.
 */
u32 sceSetCutChangeFlag(u8 *pTask) {
    if (*(u8 *)(*(u8 **)(pTask + 0x1C) + 1) == 1) {
        gGameStatusFlag[0] &= ~0x100;
    } else {
        gGameStatusFlag[0] |= 0x100;
    }
    *(u8 **)(pTask + 0x1C) += 2;
    return 1;
}
