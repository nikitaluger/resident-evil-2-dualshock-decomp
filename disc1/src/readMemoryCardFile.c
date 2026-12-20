s32 biosOpen(char *, s32);
s32 biosLseek(s32, s32, s32);
s32 biosRead(s32, s32, s32);
s32 biosClose(s32);
void biosStrcpy(char *, s32);
void biosMemset(void *, s32, s32);
extern u8 *gSelectMenuWork;
extern char gMemoryCardPath[];

typedef struct { char b[6]; } U6;

/**
 * Reads a file from the memory card into a buffer at a given offset: builds the full path from
 * gMemoryCardPath (adjusting for the card port), then retries open/seek/read up to three times.
 * Returns 0 on success and 2 on failure.
 */
s32 readMemoryCardFile(s32 buffer, s32 fileName, s32 size, s32 offset) {
    u8 filename[0x20];
    char *path;
    s32 fd;
    s32 retry;

    path = gMemoryCardPath;
    *(U6 *)filename = *(U6 *)path;
    biosMemset(filename + 6, 0, 0x1A);
    filename[2] += *gSelectMenuWork;
    biosStrcpy((char *)&filename[5], fileName);
    retry = 0;

    do {
        fd = biosOpen((char *)filename, 1);
        if ((fd != -1) && (biosLseek(fd, offset, 0) != -1)) {
            if (biosRead(fd, buffer, size) == size) {
                biosClose(fd);
                return 0;
            }
        }
        retry++;
    } while ((u32)retry < 3);

    return 2;
}
