/* identical to clearEspWorksExceptPersistent in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 D_800DBAAC[];

void clearEspWorksExceptPersistent(void) {
    u8 *p;
    u8 *end;
    s32 clear;
    u8 type;
    u8 subtype;

    end = D_800DBAAC;
    p = end - 0x2E80;
    do {
        p += 0x7C;
        type = p[0x1C];
        clear = 1;
        if (type == 0) {
            clear = 0;
        } else if (type == 5) {
            subtype = p[0x1E];
            if (subtype == 2) {
                clear = 0;
            }
            if (subtype == 3) {
                clear = 0;
            }
        }
        if (clear != 0) {
            p[1] = 0;
            *p = 0;
            *(s16 *)(p + 0x18) = 0;
        }
    } while (p != end);
}
