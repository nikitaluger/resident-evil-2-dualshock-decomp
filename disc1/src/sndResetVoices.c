s32 spuSetKey(s32 arg0, s32 arg1);
s32 spuGetVoiceState(s32 arg0);
void SpuGetVoiceAttr(s32 *arg0);
extern char gSpuVoiceTable[];

/**
 * Stops the keyed-on SPU voices whose pitch is in the normal range, then resets the per-voice state
 * table entries that are not in the active playing state. Called when the room's sound setup changes.
 */
void sndResetVoices(void) {
    s32 voice;
    s32 offset;
    u32 voiceBit;
    s32 voiceAttr[16];

    voice = 24;
    do {
        voice--;
        voiceBit = 1 << voice;
        if (spuGetVoiceState(voiceBit) != 0) {
            voiceAttr[0] = voiceBit;
            SpuGetVoiceAttr(voiceAttr);
            if ((u32)(voiceAttr[7] + 0xFFFEBBBF) <= 0x2980E) {
                spuSetKey(0, voiceBit);
            }
        }
    } while (voice != 0);
    voice = 24;
    do {
        voice--;
        offset = voice * 0x20;
        if ((*(s16 *)(gSpuVoiceTable + offset + 4) != 4) || (*(u8 *)(gSpuVoiceTable + offset + 1) != 3)) {
            *(u8 *)(gSpuVoiceTable + offset) = 0;
            *(s16 *)(gSpuVoiceTable + offset + 0x12) = 0;
        }
    } while (voice != 0);
}
