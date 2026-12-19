s32 func_80095C74(s8 *arg0, s32 arg1);
s32 biosStrcmp(s8 *arg0, s8 *arg1);
s32 func_80095B70(void);
extern s8 D_800C4080;
extern s32 D_800C4078;

typedef struct Entry {
    s8 *field_0;
    u8 pad_4[0x30];
    void *field_34;
    u8 pad_38[0x18];
} Entry;
s32 func_800959D4(s8 *arg0, s32 arg1) {
    s8 *p;
    s8 *dst;
    struct Entry *entry;
    struct Entry *end;
    struct Entry *tmp_end;
    u32 count;
    s32 found;
    p = arg0;
    dst = ((s8 *)&D_800C4080);
    if (*p >= 0x3B) {
        do {
            *dst = *p;
            p++;
            dst++;
        } while (*p >= 0x3B);
    }
    *dst = 0;
    entry = *(struct Entry **)0x150;
    count = *(u32 *)0x154;
    tmp_end = entry + count / 80;
    if (entry < tmp_end) {
        end = tmp_end;
        do {
            if (entry->field_0 != NULL && biosStrcmp(entry->field_0, (s8 *)(dev_hi95b() + 0x4080)) == 0) {
                D_800C4078 = (s32)entry->field_34;
                found = 1;
                goto check_found;
            }
            entry++;
        } while (entry < end);
    }
    found = 0;
check_found:
    if (found == 0) {
        return 0;
    }
    entry = *(struct Entry **)0x150;
    count = *(u32 *)0x154;
    tmp_end = entry + count / 80;
    if (entry < tmp_end) {
        empty_barrier();
        end = tmp_end;
        do {
            if (entry->field_0 != NULL && biosStrcmp(entry->field_0, (s8 *)(dev_hi95b() + 0x4080)) == 0) {
                entry->field_34 = (void *)func_80095B70;
                break;
            }
            entry++;
        } while (entry < end);
    }
    return func_80095C74(arg0, arg1);
}
