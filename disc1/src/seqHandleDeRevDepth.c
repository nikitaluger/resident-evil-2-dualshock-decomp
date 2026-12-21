typedef struct {
    u8 pad[0xA];
    u8 fA;
    u8 pad1[0x10 - 0xB];
    s16 f10;
    s16 f12;
    u8 pad2[0x24 - 0x14];
    u8 f24;
    u8 pad3[3];
} S784;

s32 setSpuReverbDepth(s16 depthLeft, s16 depthRight);

/**
 * Sets the SPU reverb depth from the sequence tone parameter (f24), applying the same value to both left and right channels.
 */
void seqHandleDeRevDepth(s16 vabId, s16 program, s16 tone, S784 s) {
    setSpuReverbDepth(s.f24, s.f24);
}
