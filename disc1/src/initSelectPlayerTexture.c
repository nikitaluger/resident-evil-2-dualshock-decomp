void DrawSync(s32);
s32 OpenTIM(s32);
s32 ReadTIM(s32);
void CdRead(u16, s32 *, s32, void *);
void LoadImage(void *, s32);
extern s32 D_801BFA1C;
extern s8 gSelectMenuState;
extern u8 func_801C3A98[];

void initSelectPlayerTexture(void *arg0, s32 *arg1) {
    u8 sp10[0x18];
    void *temp_v0;

    CdRead(*(u16 *)(&func_801C3A98[0x98 + gSelectMenuState * 2]), arg1, 0, &D_801BFA1C);
    OpenTIM((s32)arg1 + *(s32 *)((u8 *)arg1 + *arg1 + 0xC));
    temp_v0 = (void *)ReadTIM((s32)sp10);

    *(s16 *)(*(s32 *)((u8 *)temp_v0 + 0xC) + 0) = (*(u8 *)((u8 *)arg0 + 0x104) << 6) - 0x39C;
    *(s16 *)(*(s32 *)((u8 *)temp_v0 + 0xC) + 2) = 0xE0;
    *(s16 *)(*(s32 *)((u8 *)temp_v0 + 0xC) + 4) = 0x1C;
    *(s16 *)(*(s32 *)((u8 *)temp_v0 + 0xC) + 6) = 0x20;
    LoadImage(*(void **)((u8 *)temp_v0 + 0xC), *(s32 *)((u8 *)temp_v0 + 0x10));
    DrawSync(0);

    *(s16 *)(*(s32 *)((u8 *)temp_v0 + 4) + 0) = 0xF0;
    *(s16 *)(*(s32 *)((u8 *)temp_v0 + 4) + 2) = *(u8 *)((u8 *)arg0 + 0x105) + 0x1E1;
    *(s16 *)(*(s32 *)((u8 *)temp_v0 + 4) + 4) = 0x10;
    LoadImage(*(void **)((u8 *)temp_v0 + 4), *(s32 *)((u8 *)temp_v0 + 8));
    DrawSync(0);
}
