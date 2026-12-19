/* identical to func_8008690C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern volatile s32 *D_800ACCC4;
extern s32 D_800ACCC8[];
void func_8009884C();
extern s32 D_80011F90;
extern s32 D_80011FAC;
extern s32 *D_800ACCE8;

void func_800868C4(void) {
    s32 i;
    u32 bits;
    s32 *p;
    u32 mask;
    s32 one;
    s32 *base;

    bits = ((u32) *D_800ACCC4 >> 0x18) & 0x7F;
    if (bits != 0) {
        one = 1;
        mask = 0xFFFFFF;
        base = D_800ACCC8;
        do {
            i = 0;
            if (bits != 0) {
                p = base;
                while (1) {
                    if (i >= 7) {
                        break;
                    }
                    if (bits & 1) {
                        *D_800ACCC4 &= (one << (i + 0x18)) | mask;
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
            bits = ((u32) *D_800ACCC4 >> 0x18) & 0x7F;
        } while (bits != 0);
    }
    if (((*D_800ACCC4 & 0xFF000000) == 0x80000000) || (*D_800ACCC4 & 0x8000)) {
        func_8009884C(&D_80011F90, *D_800ACCC4);
        i = 0;
        do {
            func_8009884C(&D_80011FAC, i, ((s32 *) D_800ACCE8)[i * 4]);
            i++;
        } while (i < 7);
    }
}
