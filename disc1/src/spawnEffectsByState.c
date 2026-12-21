s32 espCall(s32, s16, s32, s16 *);
extern s32 gGameStatusFlags[];
extern u16 gPlayerFacingY;

/**
 * Spawns the ESP effect burst attached to a work object, picking the effect set from its state byte at
 * 0x14D (1, 5 or 6): each effect is placed at the object's position block plus 0x7AC, state 5 offsets
 * one effect by the current camera value, and the function clears status flag 0x80 when done.
 */
void spawnEffectsByState(void *pWork) {
    s16 pos[3];
    s32 pPos;
    s32 pPos2;
    s32 pPos3;

    if (((u8 *)pWork)[0x14D] == 1) {
        pPos = *(s32 *)((u8 *)pWork + 0x198);
        pos[0] = 0x30C;
        pos[1] = 0x532;
        pos[2] = 0;
        pPos += 0x7AC;
        espCall(0x01002900, 0, pPos, pos);
        espCall(0x01041600, 0, pPos, pos);
        espCall(0x01054000, 0, pPos, pos);
        espCall(0x030C1600, 0, pPos, pos);
        pos[0] = 0x3BF;
        pos[1] = 0x65E;
        espCall(0x030E0E00, 0, pPos, pos);
        espCall(0x01041800, 0, pPos, pos);
        pos[0] = 0x4E5;
        pos[1] = 0x852;
        espCall(0x030E1600, 0, pPos, pos);
        espCall(0x01035900, 0, pPos, pos);
        espCall(0x01041A00, 0, pPos, pos);
        pos[0] = 0x646;
        pos[1] = 0xAAA;
        espCall(0x030E2000, 0, pPos, pos);
    }
    if (((u8 *)pWork)[0x14D] == 5) {
        pPos2 = *(s32 *)((u8 *)pWork + 0x198);
        pos[0] = 0xB8;
        pos[1] = 0x22E;
        pos[2] = -0x50;
        pPos2 += 0x7AC;
        espCall(0x03080D00, 0, pPos2, pos);
        espCall(0x02020900, (s16)(gPlayerFacingY + 0x514), pPos2, pos);
    }
    if (((u8 *)pWork)[0x14D] == 6) {
        pPos3 = *(s32 *)((u8 *)pWork + 0x198);
        pos[0] = 0xB8;
        pos[1] = 0x21A;
        pos[2] = -0x50;
        espCall(0x03080D00, 0, pPos3 + 0x7AC, pos);
    }
    gGameStatusFlags[0] &= ~0x80;
}
