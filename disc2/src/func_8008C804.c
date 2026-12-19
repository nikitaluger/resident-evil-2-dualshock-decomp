/* identical to func_8008C84C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
extern s32 D_800AD2E8;
extern s32 D_800AD2EC;
extern s32 D_800AD2F0;
extern s32 D_800AD2F4;
extern s32 D_800AD2F8;
extern s32 D_800AD2FC;
extern s32 D_800AD300;
s32 func_8008CC44(void *arg0);
void func_8008C8F0(void);

s32 func_8008C804(s32 arg0, s32 arg1) {
    s32 *flag;
    s32 temp_v0;

    flag = &D_800AD300;
    if (*flag != 1) {
        D_800AD2F0 = arg0;
        D_800AD2E8 = -1;
        D_800AD2EC = 0;
        D_800AD2F4 = 0;
        D_800AD2F8 = arg1;
        temp_v0 = func_8008CC44((void *)func_8008C8F0);
        D_800AD2FC = temp_v0;
        *flag = 1;
        return temp_v0;
    }
    return 0;
}
