/* identical to func_8008156C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 D_800D4C38[];
extern u8 D_800DCC68[];
extern u8 D_800DCC6A[];

s16 func_80081524(s16 voice, s16 voll, s16 volr) {
    if (voice >= 0 && voice < 0x18) {
        *(s16 *)((D_800DCC68 + 0x2) + voice * 0x10) = volr;
        *(s16 *)(D_800DCC68 + voice * 0x10) = voll;
        D_800D4C38[voice] |= 3;
        return 0;
    }
    return -1;
}
