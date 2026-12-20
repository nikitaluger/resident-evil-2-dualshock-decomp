extern s32 D_800AD32C;
extern s32 D_800AD330;
extern s32 D_800AD334;
extern s32 D_800AD338;
extern s32 D_800AD33C;
extern s32 D_800AD340;
extern s32 D_800AD344;
s32 setDsEventHook(void *arg0);
void CdReadyCallback(void);

s32 func_8008C84C(s32 arg0, s32 arg1) {
    s32 *flag;
    s32 temp_v0;

    flag = &D_800AD344;
    if (*flag != 1) {
        D_800AD334 = arg0;
        D_800AD32C = -1;
        D_800AD330 = 0;
        D_800AD338 = 0;
        D_800AD33C = arg1;
        temp_v0 = setDsEventHook((void *)CdReadyCallback);
        D_800AD340 = temp_v0;
        *flag = 1;
        return temp_v0;
    }
    return 0;
}
