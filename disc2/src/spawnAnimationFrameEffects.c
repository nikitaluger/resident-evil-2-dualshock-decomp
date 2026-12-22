/* identical to func_80044908 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 espCall(s32, s16, s32, s16 *);
extern s32 gGameStatusFlag[];
extern u16 gPlayerCdirY;

/**
 * Spawns ESP effect sprites anchored at body part 11's work matrix on specific animation frames (1, 5
 * and 6) of the actor, aiming one effect with the player's facing direction, and then clears bit 0x80
 * of gGameStatusFlag.
 */
void spawnAnimationFrameEffects(void *pActor) {
    s16 hotSpot[3];
    s32 temp_s0;
    s32 temp_s0_2;
    s32 temp_s0_3;

    if (((u8 *)pActor)[0x14D] == 1) {
        temp_s0 = *(s32 *)((u8 *)pActor + 0x198);
        hotSpot[0] = 0x30C;
        hotSpot[1] = 0x532;
        hotSpot[2] = 0;
        temp_s0 += 0x7AC;
        espCall(0x01002900, 0, temp_s0, hotSpot);
        espCall(0x01041600, 0, temp_s0, hotSpot);
        espCall(0x01054000, 0, temp_s0, hotSpot);
        espCall(0x030C1600, 0, temp_s0, hotSpot);
        hotSpot[0] = 0x3BF;
        hotSpot[1] = 0x65E;
        espCall(0x030E0E00, 0, temp_s0, hotSpot);
        espCall(0x01041800, 0, temp_s0, hotSpot);
        hotSpot[0] = 0x4E5;
        hotSpot[1] = 0x852;
        espCall(0x030E1600, 0, temp_s0, hotSpot);
        espCall(0x01035900, 0, temp_s0, hotSpot);
        espCall(0x01041A00, 0, temp_s0, hotSpot);
        hotSpot[0] = 0x646;
        hotSpot[1] = 0xAAA;
        espCall(0x030E2000, 0, temp_s0, hotSpot);
    }
    if (((u8 *)pActor)[0x14D] == 5) {
        temp_s0_2 = *(s32 *)((u8 *)pActor + 0x198);
        hotSpot[0] = 0xB8;
        hotSpot[1] = 0x22E;
        hotSpot[2] = -0x50;
        temp_s0_2 += 0x7AC;
        espCall(0x03080D00, 0, temp_s0_2, hotSpot);
        espCall(0x02020900, (s16)(gPlayerCdirY + 0x514), temp_s0_2, hotSpot);
    }
    if (((u8 *)pActor)[0x14D] == 6) {
        temp_s0_3 = *(s32 *)((u8 *)pActor + 0x198);
        hotSpot[0] = 0xB8;
        hotSpot[1] = 0x21A;
        hotSpot[2] = -0x50;
        espCall(0x03080D00, 0, temp_s0_3 + 0x7AC, hotSpot);
    }
    gGameStatusFlag[0] &= ~0x80;
}
