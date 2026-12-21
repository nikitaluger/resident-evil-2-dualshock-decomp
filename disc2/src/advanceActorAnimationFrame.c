/* identical to func_8003F658 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 advanceAnimationFrame(void *, s32, s32, s32);
void soundEffect(s32, void *);

/* Advances an actor's per-frame animation state machine: state 0 initializes the sequence and plays a step SE, state 1 steps the frame each tick, state 2 marks the animation complete. */ void advanceActorAnimationFrame(void *entity, s32 kan, s32 seq) {
    u8 state = *(u8 *)((u8 *)entity + 6);

    switch (state) {
    case 0:
        *(s32 *)((u8 *)entity + 0x14C) = 0x30005;
        *(u8 *)((u8 *)entity + 6) = 1;
        *(s32 *)((u8 *)entity + 0x144) = 0;
        *(s16 *)((u8 *)entity + 0x148) = 0;
        *(u8 *)((u8 *)entity + 0x1D3) |= 0x80;
        if (*(u8 *)((u8 *)entity + 5) == 0) {
            soundEffect(0x4000001, (u8 *)entity + 0x38);
        } else {
            soundEffect(0x4010001, (u8 *)entity + 0x38);
        }
        *(u8 *)((u8 *)entity + 0x1C0) |= 0x12;
        *(s32 *)entity &= ~4;
        /* fall through */
    case 1:
        *(u8 *)((u8 *)entity + 6) += advanceAnimationFrame(entity, kan, seq, 0x400);
        break;
    case 2:
        *(s32 *)((u8 *)entity + 4) = 1;
        *(u8 *)((u8 *)entity + 0x1D3) = 0;
        *(u8 *)((u8 *)entity + 0x1C0) &= 0xED;
        *(u16 *)((u8 *)entity + 0x154) |= 2;
        break;
    }
}
