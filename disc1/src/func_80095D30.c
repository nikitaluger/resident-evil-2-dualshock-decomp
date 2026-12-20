extern void *(*pPadGetPort)();

u8 func_80095D30(void) {
    u8 *p;
    u8 s;

    p = pPadGetPort();
    if ((*(u32 *)(p + 0x34) & 0xFFFF0000) ||
        (p != *(u8 **)(p + 0x10) && p[0x38] != 0) ||
        (*(*(u8 **)(p + 0x30)) != 0)) {
        s = p[0x49];
        switch (s) {
        case 3:
            return 1;
        case 2:
            return 1;
        case 6:
            return 4;
        }
    }
    return p[0x49];
}
