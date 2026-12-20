typedef struct {
    u8 pad[0x12];
    s8 field12;
} StructBF0;

extern u8 File_tag_bk[];
extern StructBF0 gStatus;
extern s8 gStatusSelBook;

/**
 * Moves the file-select cursor to the next or previous occupied slot within the current 8-entry
 * file book, skipping empty entries.
 */
void moveFileSelectCursor(s32 backward) {
    StructBF0 *status;
    s32 i;
    s32 occupiedCount;
    s32 bookOffset;

    status = &gStatus;
    i = 8;
    occupiedCount = 0;
    bookOffset = gStatusSelBook * 8;
    do {
        i--;
        if (File_tag_bk[bookOffset + i] != 0xFF) {
            occupiedCount++;
        }
    } while (i != 0);
    if (occupiedCount != 0) {
        if (backward != 0) {
        dec_label:
            status->field12--;
            if (status->field12 < 0) {
                status->field12 = 7;
            }
            if (File_tag_bk[bookOffset + status->field12] == 0xFF) {
                goto dec_label;
            }
        } else {
        inc_label:
            status->field12++;
            if (status->field12 >= 8) {
                status->field12 = 0;
            }
            if (File_tag_bk[bookOffset + status->field12] == 0xFF) {
                goto inc_label;
            }
        }
    }
}
