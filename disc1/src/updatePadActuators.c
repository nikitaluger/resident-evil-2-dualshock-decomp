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

extern s32 gVsyncTotal;

void func_80098864(void *, s32);

/**
 * Updates pad actuator output bytes from the active actuator table and current pad input/state.
 * It clears actuator outputs, applies supported actuator mappings when present, and falls back to simple controller-specific defaults.
 */
void updatePadActuators(padPort *port)
{
    int slotIndex;
    static void *lp97 = &&L97_off;

    func_80098864(port->unk57, 6);

    if (port->curExId != 0 && port->unk28 != NULL) {
        int actIndex;
        int maxBytes = port->unk34 < 7 ? port->unk34 : 6;
        int actOffset;
        int one;

        if (port->actCount != 0) {
            actIndex = 0;
            one = 1;
        L97_off:
            actOffset = 0;
            do {
{
            int found = 0;
            int mask = ((u8 *)port->actTable)[actOffset + 2] != 0 ? 0xFF : 1;
            u8 *mapSlot = port->unk5D;
            u8 *input = port->unk28;

            for (slotIndex = 0; slotIndex < maxBytes; ++mapSlot, ++slotIndex, ++input) {
                if (*mapSlot == actIndex && (*input & mask)) {
                    found = 1;
                    break;
                }
            }

            if (found) {
                int curr = gVsyncTotal + ((u8 *)port->actTable)[actOffset + 3];

                if (curr <= 0x3C) {
                    store_total_at_dep(curr);
                } else {
                    found = 0;
                }
                empty_barrier();
                if (found) {
                    mapSlot = port->unk5D;
                    input = port->unk57;

                    for (slotIndex = 0; slotIndex < maxBytes; ++slotIndex) {
                        if (*mapSlot++ == actIndex) {
                            *input = one;
                        }
                        ++input;
                    }
                }
            }
        }                actOffset += 5;
                ++actIndex;
            } while (actIndex < port->actCount);
        }
        return;
    }

    if ((port->curId == 4 || port->curId == 5 || port->curId == 7) && port->curExId == 0
        && port->unk34 >= 2) {
        if ((port->unk28[0] & 0xC0) == 0x40 && (port->unk28[1] & 1)
            && gVsyncTotal + 0xA <= 0x3C) {
            port->unk57[1] = 1;
            port->unk57[0] = 1;
            store_total_at_dep(gVsyncTotal + 0xA);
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
