typedef struct {
    s16 f0;
    u8 pad[52];
} Slot_800CBCE0;

extern Slot_800CBCE0 gSvmVoiceSeqSepNo[];
extern u8 gSvMaxVoice;
extern s16 gSvCurVoice;
void svmSetVoiceKeyOff(s32 arg0);

void selectVoiceByKey(s16 arg0) {
    u8 var_s0;

    var_s0 = 0;
    if (gSvMaxVoice != 0) {
        do {
            if (gSvmVoiceSeqSepNo[var_s0].f0 == arg0) {
                gSvCurVoice = var_s0;
                svmSetVoiceKeyOff(0);
            }
            var_s0 += 1;
        } while ((u32)(var_s0) < (u8)gSvMaxVoice);
    }
}
