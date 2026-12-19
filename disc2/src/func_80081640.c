/* identical to func_80081688 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 D_800D4C38[];
extern u8 D_800DCC68[];
extern u8 D_800DCC6A[];

s16 func_80081640(s16 voice, s16 voll, s16 volr) {
    s16 l;
    s16 r;

    if (voice >= 0 && voice < 0x18) {
        l = voll * 0x81;
        r = volr * 0x81;
        *(s16 *)((D_800DCC68 + 0x2) + voice * 0x10) = r;
        *(s16 *)(D_800DCC68 + voice * 0x10) = l;
        D_800D4C38[voice] |= 3;
        return 0;
    }
    return -1;
}
