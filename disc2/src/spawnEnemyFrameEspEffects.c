/* identical to func_8004429C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 espCall(s32 arg0, s16 arg1, s32 arg2, s16 *arg3);    /* extern */
extern u16 gPlayerCdirY;

/**
 * Spawn ESP particle effects from an enemy work struct: when its state field is 1 or 3 it plays
 * one-shot spark effects at a position derived from a pointer field, using the player's facing
 * angle for the state-3 variant.
 */
void spawnEnemyFrameEspEffects(void *work) {
    s16 svec[3];
    s32 base;

    if (((u8 *)work)[0x14D] == 1) {
        s32 temp_s0;
        temp_s0 = *(s32 *)((u8 *)work + 0x198) + 0x7AC;
        svec[0] = 0x8A;
        svec[1] = 0x267;
        svec[2] = 8;
        espCall(0x030A0E00, 0, temp_s0, svec);
        espCall(0x01000E00, 0, temp_s0, svec);
    }
    if (((u8 *)work)[0x14D] == 3) {
        s32 temp_s0;
        temp_s0 = *(s32 *)((u8 *)work + 0x198) + 0x7AC;
        svec[0] = 0xA0;
        svec[1] = 0xC8;
        svec[2] = 0x3C;
        espCall(0x03080900, 0, temp_s0, svec);
        espCall(0x03080900, 0, temp_s0, svec);
        espCall(0x02000700, (s16) (gPlayerCdirY + 0x514), temp_s0, svec);
    }
}
