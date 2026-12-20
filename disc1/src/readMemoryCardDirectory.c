void biosMemset(void *, s32, s32);
void biosStrcpy(char *, char *);
void *installFirstfileHook(char *, void *);
void *biosNextfile(void *);
extern char gMemoryCardPath[];

typedef struct { char b[6]; } U6;
typedef struct { char name[0x16]; } Entry;
typedef struct {
    Entry entries[15];
    u8 count;
    u8 pad14B;
    s32 total;
    s32 sizes[15];
} List;
typedef struct {
    char name[0x15];
    u8 pad[3];
    s32 size;
    u8 rest[0xC];
} Dir;

/**
 * Reads the memory-card directory matching filePattern: it builds the device path from
 * gMemoryCardPath, enumerates files through installFirstfileHook/biosNextfile, and fills the caller's
 * 15-entry list with each file name and size plus a running total, clearing the unused slots.
 */
void readMemoryCardDirectory(s32 dirOffset, List *list, char *filePattern) {
    Dir dirEntry;
    u8 path[0x20];
    char *basePath;
    u32 index;
    char *entryPtr;

    basePath = gMemoryCardPath;
    *(U6 *)path = *(U6 *)basePath;
    biosMemset(path + 6, 0, 0x1A);
    biosStrcpy(path + 5, filePattern);
    path[2] += dirOffset;
    list->count = 0;
    list->total = 0;
    if (installFirstfileHook(path, &dirEntry) == &dirEntry) {
        do {
            biosStrcpy(list->entries[list->count].name, dirEntry.name);
            list->sizes[list->count] = dirEntry.size;
            list->total += dirEntry.size;
            list->count++;
        } while (biosNextfile(&dirEntry) == &dirEntry);
    }
    index = 0;
    entryPtr = (char *)list;
    do {
        if (index < list->count) {
            entryPtr[0x14] = 0;
        } else {
            entryPtr[0] = 0;
        }
        index++;
        entryPtr += 0x16;
    } while (index < 0xF);
}
