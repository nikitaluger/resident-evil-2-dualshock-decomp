void biosA0Printf();
extern s32 D_80011F90;
extern s32 D_80011FAC;
extern s32 *D_800ACD2C;

void func_8008690C(void) {
    s32 i;
    u32 bits;
    s32 *p;
    u32 mask;
    s32 one;
    s32 *base;

    bits = ((u32) *D_800ACD08 >> 0x18) & 0x7F;
    if (bits != 0) {
        one = 1;
        mask = 0xFFFFFF;
        base = D_800ACD0C;
        do {
            i = 0;
            if (bits != 0) {
                p = base;
                while (1) {
                    if (i >= 7) {
                        break;
                    }
                    if (bits & 1) {
                        *D_800ACD08 &= (one << (i + 0x18)) | mask;
                        if (*p != 0) {
                            ((void (*)(void)) *p)();
                        }
                    }
                    p++;
                    bits >>= 1;
                    i++;
                    if (bits == 0) {
                        break;
                    }
                }
            }
            bits = ((u32) *D_800ACD08 >> 0x18) & 0x7F;
        } while (bits != 0);
    }
    if (((*D_800ACD08 & 0xFF000000) == 0x80000000) || (*D_800ACD08 & 0x8000)) {
        biosA0Printf(&D_80011F90, *D_800ACD08);
        i = 0;
        do {
            biosA0Printf(&D_80011FAC, i, ((s32 *) D_800ACD2C)[i * 4]);
            i++;
        } while (i < 7);
    }
}
