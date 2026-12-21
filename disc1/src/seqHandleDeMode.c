typedef struct {
    u8 pad[1];
    u8 f1;
    u8 pad1[0x24 - 0x2];
    u8 f24;
    u8 pad2[0x28 - 0x25];
} S784;

void svmGetToneAtr(s16, s16, s16, S784 *);
void setVagAtr(s16, s16, s16, S784 *);
void setReverbOff(void);
void setReverbOn(void);

/**
 * Applies a tone-attribute update for one sequencer voice. It remembers the mode byte at atr+0x24,
 * refills the attribute block via svmGetToneAtr, writes the mode byte back into atr+1, sends the block
 * to setVagAtr, and then turns SPU reverb off for mode 0 or on for mode 4.
 */
void seqHandleDeMode(s16 seqNo, s16 channelNo, s16 toneNo, S784 atr) {
    u8 mode;

    mode = atr.f24;
    svmGetToneAtr(seqNo, channelNo, toneNo, &atr);
    atr.f1 = mode;
    setVagAtr(seqNo, channelNo, toneNo, &atr);
    if (mode == 0) {
        setReverbOff();
    } else if (mode == 4) {
        setReverbOn();
    }
}
