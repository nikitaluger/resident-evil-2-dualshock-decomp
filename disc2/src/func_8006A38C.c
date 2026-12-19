/* identical to func_8006A38C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 D_800D5BA8[];
extern s8 D_800D5BC4;
extern s8 D_800D5BC8;
extern u8 D_800D49F6[];

void func_8006A38C(u32 arg0) {
    u8 *base;
    u32 size;
    u32 type;

    base = D_800D5BA8;
    type = arg0;
    if (type) {
        type = base[0xD];
        size = D_800D49F6[type * 4];
        if (base[0xC] & 1) {
            if (size) {
                D_800D5BC4 = -2;
            } else if (!(type & 1)) {
                D_800D5BC4 = -4;
            } else {
                D_800D5BC4 = 0;
            }
        } else {
            if (size) {
                D_800D5BC4 = 2;
            } else if (type & 1) {
                D_800D5BC4 = 4;
            } else {
                D_800D5BC4 = 0;
            }
        }
        size = base[0xC];
        type = base[0xD];
        do { } while (0);
        size = ((type >> 1) - (size >> 1)) * 3;
        base[0x1D] = (s8) size;
    } else {
        size = D_800D49F6[base[0xC] * 4];
        if (base[0xC] & 1) {
            if (size) {
                if (base[0xD] & 1) {
                    D_800D5BC8 = -2;
                } else {
                    D_800D5BC8 = 2;
                }
            } else {
                if (base[0xD] & 1) {
                    D_800D5BC8 = 0;
                } else {
                    D_800D5BC8 = 4;
                }
            }
        } else {
            if (size) {
                if (base[0xD] & 1) {
                    D_800D5BC8 = -2;
                } else {
                    D_800D5BC8 = 2;
                }
            } else {
                if (base[0xD] & 1) {
                    D_800D5BC8 = -4;
                } else {
                    D_800D5BC8 = 0;
                }
            }
        }
        type = base[0xC];
        size = base[0xD];
        base[0x21] = (s8) (((type >> 1) - (size >> 1)) * 3);
    }
}
