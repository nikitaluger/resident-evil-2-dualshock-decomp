extern u8 D_800DBAF4[];

void func_8001D07C(void) {
    u8 *p;
    u8 *end;

    end = D_800DBAF4;
    p = end - 0x2E80;
    do {
        p += 0x7C;
        p[1] = 0;
        p[0] = 0;
        *(s16 *) (p + 0x18) = 0;
    } while (p != end);
}
