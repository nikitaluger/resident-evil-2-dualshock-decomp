/* identical to func_8008ACC4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 D_800C3E34;
extern u8 D_800C3E38[];
s32 func_8008B0C4(s32 arg0);
void func_8008B010(u8 arg0, s32 arg1);

void func_8008AC7C(void) {
    s32 temp_v0;
    register s32 *count_ptr;
    s32 *temp_v1;

    temp_v0 = func_8008B0C4(0);
    if (temp_v0 == 1) {
        count_ptr = D_800C3E38;
        if ((*count_ptr > 0) && (func_8008B0C4(0) == temp_v0)) {
            temp_v1 = (s32 *)((u8 *)D_800C3E38 - 0xC8 + D_800C3E34 * 0x18);
            if (*temp_v1 != 0) {
                func_8008B010(*(u8 *)((u8 *)temp_v1 + 4), *(s32 *)((u8 *)temp_v1 + 0xC));
            }
        }
    }
}
