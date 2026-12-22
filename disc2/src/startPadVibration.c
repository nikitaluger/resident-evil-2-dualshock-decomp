/* identical to func_80043D30 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 gPadVibParamTable[];
extern u8 D_800A6E8E[];
void padVibSet0(u8 arg0, s32 arg1);
void padVibSet1(u8 arg0, u8 arg1, s32 arg2);
void padVibFadeSet(u8 arg0, u8 arg1, u8 arg2, u8 arg3);

/**
 * Starts the controller vibration effect for an entity by looking up its vibration parameters from the
 * pad-vibration table using the entity's type field.
 */
void startPadVibration(u8 *entity) {
    u32 row;
    s32 vibIndex;

    row = (u8)(*(u16 *)(entity + 0x10E) - 2) * 6;
    padVibSet0(gPadVibParamTable[row], 0);
    vibIndex = *(u16 *)(entity + 0x10E) - 2;
    padVibSet1(gPadVibParamTable[row + 1], D_800A6E8E[vibIndex * 6], 0);
    padVibFadeSet(gPadVibParamTable[row + 5], gPadVibParamTable[row + 3], gPadVibParamTable[row + 4], gPadVibParamTable[row + 1]);
}
