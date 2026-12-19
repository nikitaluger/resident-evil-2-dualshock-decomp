s32 biosOpen(char *, s32);
s32 func_800957D4(s32, s32, s32);
s32 biosRead(s32, s32, s32);
s32 biosClose(s32);
void biosStrcpy(char *, s32);
void biosMemset(void *, s32, s32);
extern u8 *D_801C431C;
extern char gMemoryCardPath[];

typedef struct { char b[6]; } U6;

s32 func_801C382C(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    u8 filename[0x20];
    char *tmp;
    s32 temp_v0;
    s32 var_s1;

    tmp = gMemoryCardPath;
    *(U6 *)filename = *(U6 *)tmp;
    biosMemset(filename + 6, 0, 0x1A);
    filename[2] += *D_801C431C;
    biosStrcpy((char *)&filename[5], arg1);
    var_s1 = 0;

    do {
        temp_v0 = biosOpen((char *)filename, 1);
        if ((temp_v0 != -1) && (func_800957D4(temp_v0, arg3, 0) != -1)) {
            if (biosRead(temp_v0, arg0, arg2) == arg2) {
                biosClose(temp_v0);
                return 0;
            }
        }
        var_s1++;
    } while ((u32)var_s1 < 3);

    return 2;
}
