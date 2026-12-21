/* identical to func_80044730 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 espCall(s32, s16, s32, s16 *);
s32 soundEffect(s32, void *);
extern u16 gPlayerCdirY;

/**
 * Spawns ESP effect sprites anchored at body part 11's work matrix on player animation frames 1, 0x1A
 * and 0x1B (one effect is aimed with the player's facing direction), then forwards a pad-triggered
 * sound effect whose id is built from the pad bits.
 */
void spawnEffectsByState2(void *pActor) {
    s16 hotSpot[3];
    s32 temp_s0;
    s32 padState;

    if (((u8 *)pActor)[0x14D] == 1) {
s32 __repair_branch_temp_s0_0;

        __repair_branch_temp_s0_0 = *(s32 *)((u8 *)pActor + 0x198);
        __repair_branch_temp_s0_0 += 0x7AC;
        hotSpot[0] = 0x96;
        hotSpot[1] = 0x514;
        hotSpot[2] = 0;
        espCall(0x01001D00, 0, __repair_branch_temp_s0_0, hotSpot);
        espCall(0x01041000, 0, __repair_branch_temp_s0_0, hotSpot);
        espCall(0x030C1800, 0, __repair_branch_temp_s0_0, hotSpot);
        hotSpot[1] = 0x708;
        espCall(0x030E1000, 0, __repair_branch_temp_s0_0, hotSpot);
        espCall(0x01025000, 0, __repair_branch_temp_s0_0, hotSpot);
        hotSpot[1] = 0x8FC;
        espCall(0x030E1D00, 0, __repair_branch_temp_s0_0, hotSpot);
    }
    if (((u8 *)pActor)[0x14D] == 0x1A) {
s32 __repair_branch_temp_s0_1;

        __repair_branch_temp_s0_1 = *(s32 *)((u8 *)pActor + 0x198);
        __repair_branch_temp_s0_1 += 0x7AC;
        hotSpot[0] = 0xB8;
        hotSpot[1] = 0x22E;
        hotSpot[2] = -0x50;
        espCall(0x03080D00, 0, __repair_branch_temp_s0_1, hotSpot);
        espCall(0x02020900, (s16)(gPlayerCdirY + 0x514), __repair_branch_temp_s0_1, hotSpot);
    }
    if (((u8 *)pActor)[0x14D] == 0x1B) {
s32 __repair_branch_temp_s0_2;

        __repair_branch_temp_s0_2 = *(s32 *)((u8 *)pActor + 0x198);
        hotSpot[0] = 0xB8;
        hotSpot[1] = 0x21A;
        hotSpot[2] = -0x50;
        espCall(0x03080D00, 0, __repair_branch_temp_s0_2 + 0x7AC, hotSpot);
    }
    padState = *(*(s32 **)((u8 *)pActor + 0x178));
    if (padState & 0x100000) {
        soundEffect((padState & 0xF0000) | 0x01000001, (u8 *)pActor + 0x38);
    }
}
