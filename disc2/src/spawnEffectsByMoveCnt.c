s32 espCall(s32 espId, s16 dirY, s32 pPartWork, s16 *hotSpot);
extern u16 gPlayerCdirY;

/**
 * Spawns the player's ESP effect sprites from the move-animation counter
 * (actor byte 0x14D): moves 1, 4 and 7 emit a two-part burst at a fixed
 * hotspot, while moves 3, 6 and 10 emit three effects (the last aimed with the
 * player's facing) at another hotspot.  Effects are anchored on the actor's
 * part work (0x198 + 0x7AC).
 */
void spawnEffectsByMoveCnt(u8 *pActor) {
    s16 hotSpot[3];
    u8 moveCnt;

    moveCnt = pActor[0x14D];
    if ((moveCnt == 1) || (moveCnt == 4) || (moveCnt == 7)) {
        s32 pPartWork;

        pPartWork = *(s32 *)(pActor + 0x198) + 0x7AC;
        hotSpot[0] = 0x78;
        hotSpot[1] = 0x258;
        hotSpot[2] = -0x8A;
        espCall(0x030A0D00, 0, pPartWork, hotSpot);
        espCall(0x01000D00, 0, pPartWork, hotSpot);
    }
    if ((pActor[0x14D] == 3) || (pActor[0x14D] == 6) || (pActor[0x14D] == 0xA)) {
        s32 pPartWork;

        pPartWork = *(s32 *)(pActor + 0x198) + 0x7AC;
        hotSpot[0] = 0xA0;
        hotSpot[1] = 0xC8;
        hotSpot[2] = 0x3C;
        espCall(0x03080900, 0, pPartWork, hotSpot);
        espCall(0x03080900, 0, pPartWork, hotSpot);
        espCall(0x02000700, (s16)(gPlayerCdirY + 0x514), pPartWork, hotSpot);
    }
}
