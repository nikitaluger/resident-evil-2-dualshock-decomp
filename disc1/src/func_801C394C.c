void func_80098884(void *, s32, s32);
void func_80098854(char *, char *);
void *func_800959D4(char *, void *);
void *func_80095824(void *);
extern char D_801BFD0C[];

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

void func_801C394C(s32 arg0, List *arg1, char *arg2) {
    Dir entry;
    u8 filename[0x20];
    char *tmp;
    u32 i;
    char *p;

    tmp = D_801BFD0C;
    *(U6 *)filename = *(U6 *)tmp;
    func_80098884(filename + 6, 0, 0x1A);
    func_80098854(filename + 5, arg2);
    filename[2] += arg0;
    arg1->count = 0;
    arg1->total = 0;
    if (func_800959D4(filename, &entry) == &entry) {
        do {
            func_80098854(arg1->entries[arg1->count].name, entry.name);
            arg1->sizes[arg1->count] = entry.size;
            arg1->total += entry.size;
            arg1->count++;
        } while (func_80095824(&entry) == &entry);
    }
    i = 0;
    p = (char *)arg1;
    do {
        if (i < arg1->count) {
            p[0x14] = 0;
        } else {
            p[0] = 0;
        }
        i++;
        p += 0x16;
    } while (i < 0xF);
}
