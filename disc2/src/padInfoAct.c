/* identical to func_80095EE8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
extern void *(*gPadWritePort)(void);
/**
 * Returns pad actuator info: when actuator index is negative returns the actuator count, otherwise
 * returns the selected field byte from that actuator entry.
 */
u8 padInfoAct(s32 port, s32 actuator, s32 field) {
    u8 *pad;
    u8 *entry;
    pad = gPadWritePort();
    if (actuator < 0) {
        return pad[0xE9];
    }
    if (actuator < (s32)pad[0xE9]) {
        entry = *(u8 **)(pad + 4) + actuator * 5;
        switch (field - 1) {
        case 0: return entry[0];
        case 1: return entry[1];
        case 2: return entry[2];
        case 3: return entry[3];
        case 4: return entry[4];
        }
    }
    return 0;
}
