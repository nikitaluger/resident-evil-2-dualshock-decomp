struct U32S {
    s32 w;
} __attribute__((packed));

void *func_8008B144(void);

u32 *dsGetPosition(u32 *arg0) {
    u32 *ret;

    if (arg0 == NULL) {
        ret = func_8008B144();
    } else {
        *(struct U32S *)arg0 = *(struct U32S *)func_8008B144();
        ret = arg0;
    }
    return ret;
}
