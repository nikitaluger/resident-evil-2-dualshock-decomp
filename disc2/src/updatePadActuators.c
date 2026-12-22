
typedef struct padPort_act {
    u8 func;
    u8 sub;
    u8 size;
    u8 curr;
    u8 sign;
} padPort_act;

typedef struct padPort {
    u8 pad00[4];
    padPort_act *actTable;
    u8 pad08[0x20];
    u8 *unk28;
    u8 pad2C[8];
    u8 unk34;
    u8 pad35[0x22];
    u8 unk57[6];
    u8 unk5D[0x89];
    u16 curExId;
    u8 curId;
    u8 actCount;
} padPort;

extern s32 gPadActuatorTotal;

/**
 * Computes the Dual Shock motor output levels for one pad port: clears the output levels, then for an
 * extended controller walks the actuator table matching it against the received data and the actuator
 * slot map, scheduling each actuator's duration and turning its motor on. Falls back to fixed motor
 * patterns for standard controllers and clears the levels when no extended controller is present.
 */
void updatePadActuators(padPort *port)
{
    int j;
    static void *lp97 = &&L97_off;

    memClearBytes(port->unk57, 6);

    if (port->curExId != 0 && port->unk28 != NULL) {
        int i;
        int n = port->unk34 < 7 ? port->unk34 : 6;
        int off;
        int one;

        if (port->actCount != 0) {
            i = 0;
            one = 1;
        L97_off:
            off = 0;
            do {
{
            int found = 0;
            int mask = ((u8 *)port->actTable)[off + 2] != 0 ? 0xFF : 1;
            u8 *slot = port->unk5D;
            u8 *data = port->unk28;

            for (j = 0; j < n; ++slot, ++j, ++data) {
                if (*slot == i && (*data & mask)) {
                    found = 1;
                    break;
                }
            }

            if (found) {
                int curr = gPadActuatorTotal + ((u8 *)port->actTable)[off + 3];

                if (curr <= 0x3C) {
                    store_total_at_dep(curr);
                } else {
                    found = 0;
                }
                empty_barrier();
                if (found) {
                    slot = port->unk5D;
                    data = port->unk57;

                    for (j = 0; j < n; ++j) {
                        if (*slot++ == i) {
                            *data = one;
                        }
                        ++data;
                    }
                }
            }
        }                off += 5;
                ++i;
            } while (i < port->actCount);
        }
        return;
    }

    if ((port->curId == 4 || port->curId == 5 || port->curId == 7) && port->curExId == 0
        && port->unk34 >= 2) {
        if ((port->unk28[0] & 0xC0) == 0x40 && (port->unk28[1] & 1)
            && gPadActuatorTotal + 0xA <= 0x3C) {
            port->unk57[1] = 1;
            port->unk57[0] = 1;
            store_total_at_dep(gPadActuatorTotal + 0xA);
        }
        return;
    }

    if (port->curId == 3) {
        port->unk57[0] = 1;
        return;
    }

    asm_noreorder_tail();
    if (port->curExId != 0) {
        return;
    }

    asm_noreorder_tail();
    tail97_clear6();
}
