/* identical to func_801C21B4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* adapted from similar verified C in func_8003A92C (matched), with its names changed by decompdecomp */
extern u8 D_800CE598[];
extern s32 *D_801C431C;

void func_80091264(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void func_8008F8D0(void *arg0, void *arg1);

void func_801C21B4(void) {
    s32 com;
    s32 count;
    u8 *bytep;
    u8 *desc;
    s32 offset;
    s32 t;
    s32 t2;

    com = (s32) D_801C431C;
    count = 8;
    bytep = D_800CE598;
    desc = bytep - 0x2394;
    offset = 0x60;
    do {
        desc -= 4;
        offset -= 0xC;
        t = (*bytep * 0x60) + 0x9F8;
        func_80091264((void *) (com + t + offset), 0, 0, 0x9A, 0);
        count--;
        t2 = (*bytep * 0x60) + 0x9F8;
        func_8008F8D0((void *) ((*bytep << 12) + (s32) desc), (void *) (com + t2 + offset));
    } while (count != 0);
}
