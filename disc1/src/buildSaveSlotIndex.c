extern u8 *gSelectMenuWork;

void buildSaveSlotIndex(s8 *arg0) {
    s8 *p;
    s8 *end;
    u32 i;
    u32 idx;

    i = 0xF;
    p = arg0;
    end = arg0 + 0xF;
    do {
        *p = i;
        p += 1;
    } while ((u32)p < (u32)end);
    for (i = 0; i < 0xF; i++) {
        u8 *p;
        u8 *q;
        p = gSelectMenuWork;
        if (i >= p[0x176]) {
            break;
        }
        q = p + i * 0x16;
        idx = ((q[0x38] - 0x30) * 0xA + q[0x39]) - 0x30;
        arg0[idx] = i;
    }
}
