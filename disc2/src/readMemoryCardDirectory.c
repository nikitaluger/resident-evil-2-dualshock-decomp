void func_8009883C(void *, s32, s32);
void func_8009880C(char *, char *);
void *installFirstfileHook(char *, void *);
void *func_800957DC(void *);
extern char g_mcPathPrefix[];

typedef struct { char b[6]; } PathPrefix;
typedef struct { char name[0x16]; } FileName;
typedef struct {
    FileName entries[15];
    u8 count;
    u8 pad14B;
    s32 total;
    s32 sizes[15];
} FileList;
typedef struct {
    char name[0x15];
    u8 pad[3];
    s32 size;
    u8 rest[0xC];
} DirEntry;

/**
 * Enumerates the files matching `pattern` on the memory card in `port` and
 * fills the file list with their names, sizes and total size.  Entries past the
 * number found are blanked.
 */
void readMemoryCardDirectory(s32 port, FileList *list, char *pattern) {
    DirEntry entry;
    u8 path[0x20];
    char *prefix;
    u32 i;
    char *p;

    prefix = g_mcPathPrefix;
    *(PathPrefix *)path = *(PathPrefix *)prefix;
    func_8009883C(path + 6, 0, 0x1A);
    func_8009880C(path + 5, pattern);
    path[2] += port;
    list->count = 0;
    list->total = 0;
    if (installFirstfileHook(path, &entry) == &entry) {
        do {
            func_8009880C(list->entries[list->count].name, entry.name);
            list->sizes[list->count] = entry.size;
            list->total += entry.size;
            list->count++;
        } while (func_800957DC(&entry) == &entry);
    }
    i = 0;
    p = (char *)list;
    do {
        if (i < list->count) {
            p[0x14] = 0;
        } else {
            p[0] = 0;
        }
        i++;
        p += 0x16;
    } while (i < 0xF);
}
