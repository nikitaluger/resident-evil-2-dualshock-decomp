/* identical to func_8006D550 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    u8 pad[0x12];
    s8 field12;
} StructBF0;

extern u8 D_800D4B20[];
extern StructBF0 D_800D5BA8;
extern s8 D_800D5BB9;

void func_8006D508(s32 arg0) {
    StructBF0 *p;
    s32 i;
    s32 count;
    s32 offset;

    p = &D_800D5BA8;
    i = 8;
    count = 0;
    offset = D_800D5BB9 * 8;
    do {
        i--;
        if (D_800D4B20[offset + i] != 0xFF) {
            count++;
        }
    } while (i != 0);
    if (count != 0) {
        if (arg0 != 0) {
        dec_label:
            p->field12--;
            if (p->field12 < 0) {
                p->field12 = 7;
            }
            if (D_800D4B20[offset + p->field12] == 0xFF) {
                goto dec_label;
            }
        } else {
        inc_label:
            p->field12++;
            if (p->field12 >= 8) {
                p->field12 = 0;
            }
            if (D_800D4B20[offset + p->field12] == 0xFF) {
                goto inc_label;
            }
        }
    }
}
