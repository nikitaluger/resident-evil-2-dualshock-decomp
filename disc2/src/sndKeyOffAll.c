/* identical to func_800597A4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 spuKeyOnOff(s32 arg0, s32 arg1);
s32 getSpuVoiceStatus(s32 arg0);
void getSpuVoiceAttr(s32 *arg0);
extern char gSeRequest[];

/**
 * Stops every SPU voice that is playing a sound effect: walks the 24 voices, reads each active voice's
 * attributes and keys it off when its current sample address lies in the SE sample range. It then
 * clears the SE request slots that are not in the playing state (status 4, mode 3).
 */
void sndKeyOffAll(void) {
    s32 idx;
    s32 offset;
    u32 voiceBit;
    s32 voiceAttr[16];

    idx = 24;
    do {
        idx--;
        voiceBit = 1 << idx;
        if (getSpuVoiceStatus(voiceBit) != 0) {
            voiceAttr[0] = voiceBit;
            getSpuVoiceAttr(voiceAttr);
            if ((u32)(voiceAttr[7] + 0xFFFEBBBF) <= 0x2980E) {
                spuKeyOnOff(0, voiceBit);
            }
        }
    } while (idx != 0);
    idx = 24;
    do {
        idx--;
        offset = idx * 0x20;
        if ((*(s16 *)(gSeRequest + offset + 4) != 4) || (*(u8 *)(gSeRequest + offset + 1) != 3)) {
            *(u8 *)(gSeRequest + offset) = 0;
            *(s16 *)(gSeRequest + offset + 0x12) = 0;
        }
    } while (idx != 0);
}
