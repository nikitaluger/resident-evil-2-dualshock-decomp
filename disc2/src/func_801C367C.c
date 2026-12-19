/* identical to func_801C3678 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 func_8009577C(char *, s32);
s32 func_8009579C(s32, void *, s32);
s32 func_800957AC(s32, void *, u32);
s32 func_800957BC(s32);
void func_8009880C(char *, s32);
void func_8009883C(void *, s32, s32);
extern char D_801BFD0C[];

typedef struct { char b[6]; } U6;

s32 func_801C367C(void *arg0, u8 arg1, s32 arg2, s32 arg3, u32 arg4) {
    u8 sp10[0x200];
    u8 name[0x20];
    char *tmp;
    s32 fd;
    s32 fd2;
    s32 readSize;
    s32 retry;
    s32 retry2;
    u32 temp_v1;
    u32 var_s3;
    s16 neg1;

    tmp = D_801BFD0C;
    *(U6 *)name = *(U6 *)tmp;
    func_8009883C(name + 6, 0, 0x1A);
    temp_v1 = arg4 >> 0xD;
    if (arg4 & 0x1FFF) {
        ((u8 *)arg0)[3] = (u8)(temp_v1 + 1);
    } else {
        ((u8 *)arg0)[3] = (u8)temp_v1;
    }
    name[2] += arg1;
    func_8009880C((char *)&name[5], arg2);
    func_8009880C((char *)arg0 + 4, arg3);
    neg1 = -1;
    func_800957BC(func_8009577C((char *)name, (((u8 *)arg0)[3] << 0x10) | 0x200));

    var_s3 = 0;
for (;;) {
    retry = 3;
    for (;;) {
        fd = func_8009577C((char *)name, 2);
        retry--;
        if (fd != neg1) {
            break;
        }
        if (retry == 0) {
            return 1;
        }
    }

    do {
retry2 = 3;
loop_10:
    if (func_800957AC(fd, arg0, arg4) == arg4) {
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
    fd = func_8009577C((char *)name, 1);
    if (fd != neg1) {
        readSize = func_8009579C(fd, sp10, 0x200);
        func_800957BC(fd);
        var_s3++;
        if (readSize == 0x200) {
        return 0;
    }
        else {
            retry = 3;
            if (var_s3 >= 3U) {
                return 2;
            }
            continue;
        }}
    break;
}
    return 2;
}
