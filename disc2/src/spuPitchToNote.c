/* identical to func_80079D0C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/**
 * Converts an SPU pitch value into a note number and fine-tune offset relative to a centre note: it
 * walks the 48-step interpolated pitch table to find the matching step, then returns (note << 8) |
 * fine. Used by getSpuVoiceAttr when reporting a voice's current note.
 */
s32 spuPitchToNote(u16 center_note, u16 center_fine, u16 pitch) {
    s32 lsb;
    s32 i;
    u16 invertedPitch;
    s32 octave;
    u32 mask;
    u32 t0;
    u32 val1, val2;
    u32 step;
    s32 j;
    u32 base;
    u32 acc, acc_step;
    s32 val;
    s32 s, f;
    s32 note, fine;

    invertedPitch = ~pitch;
    lsb = 0;
    for (i = 15; i >= 0; i--) {
        if (!((invertedPitch >> i) & 1)) {
            lsb = i;
            break;
        }
    }

    octave = lsb - 12;
    mask = 1 << lsb;
    t0 = 0x1000;
    for (i = 0; i < 48; i++) {
        val1 = mask * t0;
        t0 *= 0x103B;
        t0 >>= 12;
        val2 = mask * t0;
        j = 0;
        base = i << 5;
        acc = 0;
        step = (val2 - val1) >> 5;
        acc_step = step;
        for (; j < 32; j++) {
            u32 p0 = val1 + acc;
            u32 p1 = val1 + acc_step;
            p0 >>= 12;
            p1 >>= 12;
            if (pitch >= p0 && pitch < p1) {
                val = base + j;
                goto out;
            }
            acc_step += step;
            acc += step;
        }
    }
    val = 0x600;

out:
    s = val / 128;
    f = val % 128;
    note = center_note + s + octave * 12;
    fine = center_fine + f;
    return (note << 8) | fine;
}
