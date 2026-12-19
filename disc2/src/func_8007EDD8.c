/* identical to func_8007EE20 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 D_800AB9E4;
extern s32 D_800AB9E8;
extern s32 D_800EA1E0;
s32 func_80086B34(void);

s32 func_8007EDD8(s32 arg0) {
    s32 r;
    s32 ret;

    r = func_80086B34();
    if (arg0 & 0x1000) {
        D_800AB9E8 = 1;
        D_800AB9E4 = arg0 & 0xFFF;
    } else {
        D_800AB9E8 = 0;
        D_800AB9E4 = arg0;
    }
    if (D_800AB9E4 < 6) {
        switch (D_800AB9E4) {
        case 4:
            D_800EA1E0 = 0x32;
            if (r != 1) {
                D_800AB9E4 = 0x32;
                return 5;
            }
            ret = 5;
            D_800AB9E4 = ret;
            return ret;
        case 1:
            ret = 0x3C;
            D_800EA1E0 = ret;
            if (r == 0) {
                do { ret = 5; } while (0);
            }
            D_800AB9E4 = ret;
            return ret;
        case 3:
            D_800EA1E0 = 0x78;
            return 0x78;
        case 2:
            D_800EA1E0 = 0xF0;
            return 0xF0;
        case 5:
            if (r == 0) {
                ret = 0x3C;
                D_800EA1E0 = ret;
                return ret;
            }
            if (r == 1) {
                ret = 0x32;
                D_800EA1E0 = ret;
                return ret;
            }
            ret = 0x3C;
            D_800EA1E0 = ret;
            return ret;
        case 0:
            if (r == 0) {
                ret = 0x3C;
                D_800EA1E0 = ret;
                return ret;
            }
            if (r == 1) {
                ret = 0x32;
                D_800EA1E0 = ret;
                return ret;
            }
            ret = 0x3C;
            D_800EA1E0 = ret;
            return ret;
        default:
            ret = 0x3C;
            D_800EA1E0 = ret;
            return ret;
        }
    }
    D_800EA1E0 = D_800AB9E4;
}
