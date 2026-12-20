extern s32 D_800AD340;
extern u8 D_800AD344[];
extern void setDsEventHook(s32);
extern void dsCQEnqueue(s32, s32, s32, s32);

void func_8008C8D8(void) {
    s32 *p = D_800AD344;

    if (*p == 1) {
        setDsEventHook(D_800AD340);
        dsCQEnqueue(9, 0, 0, -1);
    }
    *p = 0;
}
