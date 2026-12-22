s32 espCall(s32, s16, s32, s16 *);
extern u8 gGameStatusFlag[];
extern u16 gPlayerCdirY;

/**
 * Spawns the ESP effect sprites for the player's frame-triggered animations:
 * on animation frame 1 it emits a burst anchored high on body part 11, and on
 * frame 4 a second burst (one effect aimed with the player's facing). Finally
 * clears bit 0x80 of gGameStatusFlag to acknowledge the effects.
 */
void spawnFrameTriggeredPlayerEffects(void *pActor) {
    s16 hotSpot[3];

    if (((u8 *)pActor)[0x14D] == 1) {
        s32 pPartWork;
        pPartWork = *(s32 *)((u8 *)pActor + 0x198) + 0x7AC;
        hotSpot[0] = 0x82;
        hotSpot[1] = 0x384;
        hotSpot[2] = -0xA;
        espCall(0x030A1800, 0, pPartWork, hotSpot);
        espCall(0x01002000, 0, pPartWork, hotSpot);
        hotSpot[1] = 0x44C;
        espCall(0x01023000, 0, pPartWork, hotSpot);
    }
    if (((u8 *)pActor)[0x14D] == 4) {
        s32 pPartWork;
        pPartWork = *(s32 *)((u8 *)pActor + 0x198) + 0x7AC;
        hotSpot[0] = 0x14A;
        hotSpot[1] = 0x32;
        hotSpot[2] = 0;
        espCall(0x03080900, 0, pPartWork, hotSpot);
        espCall(0x03080900, 0, pPartWork, hotSpot);
        espCall(0x02000900, (s16) (gPlayerCdirY + 0x694), pPartWork, hotSpot);
    }
    {
        s32 *pStatus;
        s32 status;
        pStatus = &gGameStatusFlag;
        status = *pStatus;
        *pStatus = status & ~0x80;
    }
}
