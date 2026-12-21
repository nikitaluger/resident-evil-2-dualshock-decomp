/* Per-port pad driver work area, only the members this routine touches. */
typedef struct {
    u8 pad00[4];
    u8 *actTable;      /* 5-byte actuator descriptors: func, sub, size, curr, sign */
    u8 pad08[0x18];
    u8 *actAlign;      /* 6-byte table mapping each actuator slot to an actuator id */
    u8 pad24[0x22];
    u8 state;          /* command/parse state; 0xFE marks the set-align command done */
    u8 pad47[0x16];
    u8 actMap[6];      /* resolved actuator id per slot, 0xFF when the slot is unused */
    u8 pad63[0x86];
    u8 actCount;       /* number of actuator descriptors in actTable */
} PadActAlignWork;

/**
 * Resolves the actuator slot map for the "set actuator align" pad command.
 * For every actuator in actTable it counts how many of the six slots in actAlign
 * drive it, then keeps only as many slots as the descriptor's size allows (a size
 * of 0 means one); surplus slots are marked 0xFF (unused). Finally it moves the
 * port state to 0xFE, the terminal "command finished" state. Always returns 0.
 */
s32 padCallbackB(PadActAlignWork *p) {
    s32 act;
    s32 slots;
    s32 slot;
    s32 maxSlots;
    u8 *src;

    act = 0;
    if (p->actCount != 0) {

        do {
            src = p->actAlign;
            slots = 0;
            slot = 5;
            do {
                if (*src++ == act) {
                    slots++;
                }
                slot--;
            } while (slot >= 0);
            do { maxSlots = p->actTable[act * 5 + 2]; } while (0);
            src = p->actAlign;
            do { slot = 0; } while (0);
            if (maxSlots == 0) {
                maxSlots = 1;
            }
            do {
                if (*src++ == act) {
                    if (slots < maxSlots) {
                        p->actMap[slot] = -1;
                        slots--;
                    } else {
                        p->actMap[slot] = act;
                    }
                }
                slot++;
            } while (slot < 6);
            act++;

        } while (act < p->actCount);
    }
    p->state = 0xFE;
    return 0;
}
