/* identical to func_80079694 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 *gSpuRegisterBase;
extern u32 g_spuKonState;

/**
 * Returns SPU playback status for the first voice set in the bitmask (1 keyed-on/active, 2 releasing,
 * 3 keyed-on but silent, 0 inactive, -1 if no bit set).
 */
s32 getSpuVoiceStatus(u32 voiceMask) {
    s32 voice;
    s32 i;
    u16 adsrVol;

    voice = -1;
    for (i = 0; i < 0x18; i++) {
        if (voiceMask & (1 << i)) {
            voice = i;
            break;
        }
    }
    if (voice == -1) {
        return -1;
    }
    adsrVol = *(u16 *)(gSpuRegisterBase + ((voice << 4) + 0xC));
    if (g_spuKonState & (1 << voice)) {
        if (adsrVol != 0) {
            return 1;
        }
        return 3;
    }
    return (adsrVol != 0) * 2;
}
