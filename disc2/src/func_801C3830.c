/* identical to func_801C382C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 func_8009577C(char *, s32);
s32 func_8009578C(s32, s32, s32);
s32 func_8009579C(s32, s32, s32);
s32 func_800957BC(s32);
void func_8009880C(char *, s32);
void func_8009883C(void *, s32, s32);
extern u8 *D_801C4320;
extern char D_801BFD0C[];

typedef struct { char b[6]; } U6;

s32 func_801C3830(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    u8 filename[0x20];
    char *tmp;
    s32 temp_v0;
    s32 var_s1;

    tmp = D_801BFD0C;
    *(U6 *)filename = *(U6 *)tmp;
    func_8009883C(filename + 6, 0, 0x1A);
    filename[2] += *D_801C4320;
    func_8009880C((char *)&filename[5], arg1);
    var_s1 = 0;

    do {
        temp_v0 = func_8009577C((char *)filename, 1);
        if ((temp_v0 != -1) && (func_8009578C(temp_v0, arg3, 0) != -1)) {
            if (func_8009579C(temp_v0, arg0, arg2) == arg2) {
                func_800957BC(temp_v0);
                return 0;
            }
        }
        var_s1++;
    } while ((u32)var_s1 < 3);

    return 2;
}
