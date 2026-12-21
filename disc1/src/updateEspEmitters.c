extern s32 gGameStatusFlags[];
s32 Rnd(void);
s32 espCall(s32 arg0, s16 arg1, void *arg2, s16 *arg3);
s32 updateMotionSequence(void *arg0, s32 arg1, s32 arg2, s32 arg3);

/** Per-frame update for an effect emitter. On first use it arms the emitter
 * and selects motion sequence 0xF0109; while the effect timer runs it spawns
 * ESP effect #26 with a random size at the two emitter matrices whenever the
 * timer is below each matrix's threshold, and steers the emitter yaw from the
 * flags bits (8 = one way, 2 = the other). It then advances the motion
 * sequence and, when that sequence ends, marks the emitter done and clears
 * its status bits. */
void updateEspEmitters(void *work, s32 arg1, s32 arg2, s32 flags) {
    s16 emitPos[3];
    void *emitter;

    if (*(u8 *)((u8 *)work + 7) == 0) {
        *(u8 *)((u8 *)work + 7) = 1;
        *(s32 *)((u8 *)work + 0x14C) = 0xF0109;
    }
    if (*(s16 *)((u8 *)work + 0x10C) != 0) {
        emitter = *(void **)((u8 *)work + 0x198);
        emitPos[0] = 0;
        emitPos[1] = 0xC8;
        emitPos[2] = 0;
        if (*(s16 *)((u8 *)work + 0x10C) < (*(s32 *)((u8 *)emitter + 0x7C4) + 0x12C)) {
            espCall(((Rnd() * 4) + 0x60C) | 0x1A000000, *(s16 *)((u8 *)work + 0x76), (u8 *)emitter + 0x7AC, emitPos);
        }
        emitter = *(void **)((u8 *)work + 0x198);
        if (*(s16 *)((u8 *)work + 0x10C) < (*(s32 *)((u8 *)emitter + 0x9C8) + 0x12C)) {
            espCall(((Rnd() * 4) + 0x60C) | 0x1A000000, *(s16 *)((u8 *)work + 0x76), (u8 *)emitter + 0x9B0, emitPos);
        }
    }
    if (flags & 8) {
        *(s16 *)((u8 *)work + 0x76) = (s16)((u16)*(s16 *)((u8 *)work + 0x76) - 0x40);
    }
    if (flags & 2) {
        *(s16 *)((u8 *)work + 0x76) = (s16)((u16)*(s16 *)((u8 *)work + 0x76) + 0x40);
    }
    if (updateMotionSequence(work, arg1, arg2, 0x10100) != 0) {
        s32 *p = gGameStatusFlags;
        *(s32 *)((u8 *)work + 4) = 1;
        *(u8 *)((u8 *)work + 0x1C0) = (u8)(*(u8 *)((u8 *)work + 0x1C0) & 0xED);
        *p &= ~0x80;
    }
}
