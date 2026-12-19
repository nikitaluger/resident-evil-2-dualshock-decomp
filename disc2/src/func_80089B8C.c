/* identical to func_80089BD4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
extern s32 D_800C3E30;
extern s32 D_800C3E38;
void *func_80089B8C(void) {
    s32 *count = &D_800C3E38;
    s32 idx;
    if (*count >= 8) return NULL;
    idx = D_800C3E30 + *count;
    if (idx >= 8) idx -= 8;
    return (void *)((u8 *)&D_800C3E38 - 0xC8 + idx * 0x18);
}
