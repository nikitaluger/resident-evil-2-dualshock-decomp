s32 func_8009577C(char *, s32);
s32 func_8009579C(s32, void *, s32);
s32 func_800957AC(s32, void *, u32);
s32 func_800957BC(s32);
void func_8009880C(char *, s32);
void func_8009883C(void *, s32, s32);
extern char g_mcPathPrefix[];

typedef struct { char b[6]; } U6;

/** Writes a data block to a memory-card file and verifies it.  Builds the
 *  "bu00:" path from the prefix, the card slot and the file-name argument,
 *  stores the block count and header argument in the data buffer, opens the
 *  file for writing (retrying), writes `size` bytes, closes it, then reopens
 *  it and reads back the 0x200-byte directory sector to confirm the write.
 *  Returns 0 on success, 1 if the file cannot be opened, 2 on a write or
 *  verify failure. */
s32 writeMemoryCardFile(void *pData, u8 cardSlot, s32 nameArg, s32 headerArg, u32 size) {
    u8 sectorBuf[0x200];
    u8 fileName[0x20];
    char *pPrefix;
    s32 fd;
    s32 fd2;
    s32 readSize;
    s32 retry;
    s32 retry2;
    u32 blockCount;
    u32 verifyCount;
    s16 invalidFd;

    pPrefix = g_mcPathPrefix;
    *(U6 *)fileName = *(U6 *)pPrefix;
    func_8009883C(fileName + 6, 0, 0x1A);
    blockCount = size >> 0xD;
    if (size & 0x1FFF) {
        ((u8 *)pData)[3] = (u8)(blockCount + 1);
    } else {
        ((u8 *)pData)[3] = (u8)blockCount;
    }
    fileName[2] += cardSlot;
    func_8009880C((char *)&fileName[5], nameArg);
    func_8009880C((char *)pData + 4, headerArg);
    invalidFd = -1;
    func_800957BC(func_8009577C((char *)fileName, (((u8 *)pData)[3] << 0x10) | 0x200));

    verifyCount = 0;
for (;;) {
    retry = 3;
    for (;;) {
        fd = func_8009577C((char *)fileName, 2);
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
    if (func_800957AC(fd, pData, size) == size) {
        goto write_ok;
    }
    retry2--;
    if (retry2 != 0) {
        goto loop_10;
    }
} while (0);
    return 2;

write_ok:
    func_800957BC(fd);
    fd = func_8009577C((char *)fileName, 1);
    if (fd != invalidFd) {
        readSize = func_8009579C(fd, sectorBuf, 0x200);
        func_800957BC(fd);
        verifyCount++;
        if (readSize == 0x200) {
        return 0;
    }
        else {
            retry = 3;
            if (verifyCount >= 3U) {
                return 2;
            }
            continue;
        }}
    break;
}
    return 2;
}
