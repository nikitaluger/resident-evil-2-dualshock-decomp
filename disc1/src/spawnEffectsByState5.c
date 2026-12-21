s32 espCall(s32, s16, s32, s16 *);
extern u8 gGameStatusFlags[];
extern u16 gPlayerFacingY;

/*
 * Spawns the ESP effect burst attached to a work object's state byte at 0x14D
 * (state 1 or 4), placing each effect at the object's position block plus
 * 0x7AC and offsetting one effect by the camera yaw. Clears status flag 0x80.
 */
void spawnEffectsByState5(void *pWork) {
    s16 hotSpot[3];

    if (((u8 *)pWork)[0x14D] == 1) {
        s32 effectPos;
        effectPos = *(s32 *)((u8 *)pWork + 0x198) + 0x7AC;
        hotSpot[0] = 0x82;
        hotSpot[1] = 0x384;
        hotSpot[2] = -0xA;
        espCall(0x030A1800, 0, effectPos, hotSpot);
        espCall(0x01002000, 0, effectPos, hotSpot);
        hotSpot[1] = 0x44C;
        espCall(0x01023000, 0, effectPos, hotSpot);
    }
    if (((u8 *)pWork)[0x14D] == 4) {
        s32 effectPos;
        effectPos = *(s32 *)((u8 *)pWork + 0x198) + 0x7AC;
        hotSpot[0] = 0x14A;
        hotSpot[1] = 0x32;
        hotSpot[2] = 0;
        espCall(0x03080900, 0, effectPos, hotSpot);
        espCall(0x03080900, 0, effectPos, hotSpot);
        espCall(0x02000900, (s16) (gPlayerFacingY + 0x694), effectPos, hotSpot);
    }
    {
        s32 *pStatusFlags;
        s32 statusFlags;

        pStatusFlags = &gGameStatusFlags;
        statusFlags = *pStatusFlags;
        *pStatusFlags = statusFlags & ~0x80;
    }
}
