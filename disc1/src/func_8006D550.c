typedef struct {
    u8 pad[0x12];
    s8 field12;
} StructBF0;

extern u8 File_tag_bk[];
extern StructBF0 gStatus;
extern s8 gStatusSelBook;

void func_8006D550(s32 arg0) {
    StructBF0 *p;
    s32 i;
    s32 count;
    s32 offset;

    p = &gStatus;
    i = 8;
    count = 0;
    offset = gStatusSelBook * 8;
    do {
        i--;
        if (File_tag_bk[offset + i] != 0xFF) {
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
            if (File_tag_bk[offset + p->field12] == 0xFF) {
                goto dec_label;
            }
        } else {
        inc_label:
            p->field12++;
            if (p->field12 >= 8) {
                p->field12 = 0;
            }
            if (File_tag_bk[offset + p->field12] == 0xFF) {
                goto inc_label;
            }
        }
    }
}
