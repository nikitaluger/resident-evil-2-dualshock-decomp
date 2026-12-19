struct ESP_WORK {
    u8 f0;
    u8 f1;
    u8 pad2[0x16];
    s16 f18;
    u8 pad1A[2];
    u8 f1C;
    u8 pad1D;
    u8 f1E;
    u8 pad1F[0x4D];
    void *f6C;
    u8 pad70[0xC];
};

extern struct ESP_WORK gEspSlots[];

void func_8001CEFC(s32 arg0, s32 arg1, void *arg2) {
    u32 i;
    struct ESP_WORK *p;

    i = 0;
    if (arg2 != NULL) {
        arg0 &= 0xFF;
        arg1 &= 0xFF;
        p = gEspSlots;
        do {
            if ((p->f1C == arg0) && (p->f1E == arg1) && (p->f6C == arg2)) {
                p->f1 = 0;
                p->f0 = 0;
                p->f18 = 0;
            }
            i++;
            p++;
        } while (i < 0x60);
        return;
    }
    arg0 &= 0xFF;
    arg1 &= 0xFF;
    p = gEspSlots;
    do {
        if ((p->f1C == arg0) && (p->f1E == arg1)) {
            p->f1 = 0;
            p->f0 = 0;
            p->f18 = 0;
        }
        i++;
        p++;
    } while (i < 0x60);
}
