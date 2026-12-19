extern s8 D_800D4C4A[];
extern void *pRoom;
extern s32 D_800DBB8C;
extern s32 D_800DBB80;
extern s32 D_800D75A8;

s16 func_80085398(s32, s16, s32);
s32 SsVabClose(s8);
s8 func_800852C8(s8);

void func_8005A338(void) {
    s32 temp_v1;
    s8 temp_v0;
    s8 temp_v0_2;

    if (D_800D4C4A[0] != -1) {
        SsVabClose(D_800D4C4A[0]);
        D_800D4C4A[0] = -1;
    }
    /*__repair_chain_scope*/do { temp_v1 = ((s32 *)pRoom)[2];
    D_800DBB8C = temp_v1; } while (0);
    /*__repair_chain_scope*/do { D_800DBB80 = temp_v1; } while (0);
    D_800D75A8 = ((s32 *)pRoom)[3];
    do {
        temp_v0 = func_80085398(D_800D75A8, 2, 0x14440);
        D_800D4C4A[0] = temp_v0;
    } while (temp_v0 == -1);
    do {
        temp_v0_2 = func_800852C8(D_800D4C4A[0]);
        D_800D4C4A[0] = temp_v0_2;
    } while (temp_v0_2 == -1);
}
