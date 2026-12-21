/* identical to func_800846DC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 g_svmMaxVoice;
typedef struct {
    s16 f0;
    u8 pad[52];
} Slot_800CBCE0;

extern Slot_800CBCE0 gSvmVoiceSep[];
extern u8 g_svmMaxVoice;
extern s16 gSvmVoiceNo;
void svmKeyOffVoice(s32 arg0);

/**
 * Plays a voice by id: searches the voice slots for one whose voice id matches,
 * records that slot as gSvmVoiceNo and keys it off via svmKeyOffVoice.
 */
void playVoiceById(s16 voiceId) {
    u8 slot;

    slot = 0;
    if (g_svmMaxVoice != 0) {
        do {
            if (gSvmVoiceSep[slot].f0 == voiceId) {
                gSvmVoiceNo = slot;
                svmKeyOffVoice(0);
            }
            slot += 1;
        } while ((u32)(slot) < (u8)g_svmMaxVoice);
    }
}
