extern u8 D_800DBAF4[];

void func_8001CFBC(s32 Id) {
    u8 *p;
    u8 *end;

    end = D_800DBAF4;
    p = end - 0x2E80;
    do {
        p += 0x7C;
        if (*(u8 *) (p + 0x1D) == Id) {
            *(u8 *) (p + 1) = 0;
            *(u8 *) p = 0;
            *(s16 *) (p + 0x18) = 0;
        }
    } while (p != end);
}
