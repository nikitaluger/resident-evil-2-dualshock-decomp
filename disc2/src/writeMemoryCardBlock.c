s32 func_8009577C(char *, s32);
s32 func_8009578C(s32, s32, s32);
s32 func_8009579C(s32, s32, s32);
s32 func_800957BC(s32);
void func_8009880C(char *, s32);
void func_8009883C(void *, s32, s32);
extern u8 *gSaveScreenWork;
extern char g_mcPathPrefix[];

typedef struct { char b[6]; } U6;

/**
 * Writes size bytes of buffer at offset into the memory-card file named by
 * fileName. The path is "bu00:" with the port digit adjusted by *gSaveScreenWork,
 * followed by the file name; the write is retried up to three times (open,
 * seek, write, close). Returns 0 on success and 2 when every attempt fails.
 */
s32 writeMemoryCardBlock(s32 buffer, s32 fileName, s32 size, s32 offset) {
    u8 path[0x20];
    char *prefix;
    s32 fd;
    s32 retry;

    prefix = g_mcPathPrefix;
    *(U6 *)path = *(U6 *)prefix;
    func_8009883C(path + 6, 0, 0x1A);
    path[2] += *gSaveScreenWork;
    func_8009880C((char *)&path[5], fileName);
    retry = 0;

    do {
        fd = func_8009577C((char *)path, 1);
        if ((fd != -1) && (func_8009578C(fd, offset, 0) != -1)) {
            if (func_8009579C(fd, buffer, size) == size) {
                func_800957BC(fd);
                return 0;
            }
        }
        retry++;
    } while ((u32)retry < 3);

    return 2;
}
