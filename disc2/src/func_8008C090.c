/* identical to func_8008C0D8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
struct U32S {
    s32 w;
} __attribute__((packed));

void *func_8008B0FC(void);

u32 *func_8008C090(u32 *arg0) {
    u32 *ret;

    if (arg0 == NULL) {
        ret = func_8008B0FC();
    } else {
        *(struct U32S *)arg0 = *(struct U32S *)func_8008B0FC();
        ret = arg0;
    }
    return ret;
}
