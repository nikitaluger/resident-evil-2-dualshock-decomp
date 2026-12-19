s32 biosOpen(char *, s32);
s32 biosRead(s32, void *, s32);
s32 biosWrite(s32, void *, u32);
s32 biosClose(s32);
void biosStrcpy(char *, s32);
void biosMemset(void *, s32, s32);
extern char gMemoryCardPath[];

typedef struct { char b[6]; } U6;

/**
 * Writes a save block to the memory card: it builds the file path from gMemoryCardPath (adjusted for
 * the card port), stores the block count and entry name in the block header, then opens the file,
 * writes the block and verifies it by reading the first 0x200 bytes back. Returns 0 on success, 1 if
 * the file cannot be opened, and 2 if writing or verification fails.
 */
s32 writeMemoryCardFile(void *block, u8 cardPort, s32 fileName, s32 entryName, u32 size) {
    u8 sp10[0x200];
    u8 name[0x20];
    char *tmp;
    s32 fd;
    s32 fd2;
    s32 readSize;
    s32 retry;
    s32 retry2;
    u32 blockCount;
    u32 attempt;
    s16 invalidFd;

    tmp = gMemoryCardPath;
    *(U6 *)name = *(U6 *)tmp;
    biosMemset(name + 6, 0, 0x1A);
    blockCount = size >> 0xD;
    if (size & 0x1FFF) {
        ((u8 *)block)[3] = (u8)(blockCount + 1);
    } else {
        ((u8 *)block)[3] = (u8)blockCount;
    }
    name[2] += cardPort;
    biosStrcpy((char *)&name[5], fileName);
    biosStrcpy((char *)block + 4, entryName);
    invalidFd = -1;
    biosClose(biosOpen((char *)name, (((u8 *)block)[3] << 0x10) | 0x200));

    attempt = 0;
for (;;) {
    retry = 3;
    for (;;) {
        fd = biosOpen((char *)name, 2);
        retry--;
        if (fd != invalidFd) {
            break;
        }
        if (retry == 0) {
            return 1;
        }
    }

    do {
retry2 = 3;
loop_10:
    if (biosWrite(fd, block, size) == size) {
        goto write_ok;
    }
    retry2--;
    if (retry2 != 0) {
        goto loop_10;
    }
} while (0);
    return 2;

write_ok:
    biosClose(fd);
    fd = biosOpen((char *)name, 1);
    if (fd != invalidFd) {
        readSize = biosRead(fd, sp10, 0x200);
        biosClose(fd);
        attempt++;
        if (readSize == 0x200) {
        return 0;
    }
        else {
            retry = 3;
            if (attempt >= 3U) {
                return 2;
            }
            continue;
        }}
    break;
}
    return 2;
}
