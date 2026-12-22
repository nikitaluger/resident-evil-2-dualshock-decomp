/* identical to func_80092F48 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
/**
 * Fills length bytes at dest with value. A byte-at-a-time memory set used throughout the game.
 */
void memset(s8 *dest, s8 value, s32 length) {
    u8 __repair_frame[8];
    s32 remaining;
    s8 *cursor;

    cursor = dest;
    remaining = length - 1;
    if (length != 0) {
        do {
            *cursor = value;
            remaining -= 1;
            cursor += 1;
        } while (remaining != -1);
    }
}
