s32 func_800957C4(char *, s32);
s32 func_800957D4(s32, s32, s32);
s32 func_800957E4(s32, s32, s32);
s32 func_80095804(s32);
void func_80098854(char *, s32);
void func_80098884(void *, s32, s32);
extern u8 *D_801C431C;
extern char D_801BFD0C[];

typedef struct { char b[6]; } U6;

s32 func_801C382C(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    u8 filename[0x20];
    char *tmp;
    s32 temp_v0;
    s32 var_s1;

    tmp = D_801BFD0C;
    *(U6 *)filename = *(U6 *)tmp;
    func_80098884(filename + 6, 0, 0x1A);
    filename[2] += *D_801C431C;
    func_80098854((char *)&filename[5], arg1);
    var_s1 = 0;

    do {
        temp_v0 = func_800957C4((char *)filename, 1);
        if ((temp_v0 != -1) && (func_800957D4(temp_v0, arg3, 0) != -1)) {
            if (func_800957E4(temp_v0, arg0, arg2) == arg2) {
                func_80095804(temp_v0);
                return 0;
            }
        }
        var_s1++;
    } while ((u32)var_s1 < 3);

    return 2;
}
