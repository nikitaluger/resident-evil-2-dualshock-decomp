typedef struct {
    u8 pad[0x12];
    s8 selFile;   /* 0x12: selected save slot in the current book */
} FileSelectCursor;

extern u8 g_fileSlot[];
extern FileSelectCursor g_statusScreenWork;
extern s8 g_fileSelBook;

/**
 * Moves the file-select cursor to the previous (prev != 0) or next (prev == 0)
 * occupied save slot in the current book, wrapping around and skipping empty
 * slots (0xFF). Does nothing when the book has no saved files.
 */
void moveFileSelectCursor(s32 prev) {
    FileSelectCursor *p;
    s32 slot;
    s32 usedCount;
    s32 bookOffset;

    p = &g_statusScreenWork;
    slot = 8;
    usedCount = 0;
    bookOffset = g_fileSelBook * 8;
    do {
        slot--;
        if (g_fileSlot[bookOffset + slot] != 0xFF) {
            usedCount++;
        }
    } while (slot != 0);
    if (usedCount != 0) {
        if (prev != 0) {
        dec_label:
            p->selFile--;
            if (p->selFile < 0) {
                p->selFile = 7;
            }
            if (g_fileSlot[bookOffset + p->selFile] == 0xFF) {
                goto dec_label;
            }
        } else {
        inc_label:
            p->selFile++;
            if (p->selFile >= 8) {
                p->selFile = 0;
            }
            if (g_fileSlot[bookOffset + p->selFile] == 0xFF) {
                goto inc_label;
            }
        }
    }
}
