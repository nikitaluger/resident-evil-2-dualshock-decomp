/**
 * Converts a linear SPU pitch value into a note/fine-tune pair relative to a centre note: it scans the
 * SPU pitch table (48 blocks of 32 entries, each block 1/48 octave higher) for the entry bracketing
 * pitch, then packs the resulting MIDI note number and fine tune as (note << 8) | fine.
 */
s32 spuPitchToNote(u16 center_note, u16 center_fine, u16 pitch) {
    s32 lsb;
    s32 i;
    u16 inv;
    s32 octave;
    u32 mask;
    u32 freqAcc;
    u32 val1, val2;
    u32 step;
    s32 j;
    u32 base;
    u32 acc, acc_step;
    s32 val;
    s32 s, f;
    s32 note, fine;

    inv = ~pitch;
    lsb = 0;
    for (i = 15; i >= 0; i--) {
        if (!((inv >> i) & 1)) {
            lsb = i;
            break;
        }
    }

    octave = lsb - 12;
    mask = 1 << lsb;
    freqAcc = 0x1000;
    for (i = 0; i < 48; i++) {
        val1 = mask * freqAcc;
        freqAcc *= 0x103B;
        freqAcc >>= 12;
        val2 = mask * freqAcc;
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
