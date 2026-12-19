/* identical to func_80079134 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern volatile s32 *D_800AB1EC;
/* adapted from similar verified C in func_80079160 (matched), with its names changed by decompdecomp */
extern volatile s32 *D_800AB1EC;

void func_800790EC(void) {
    *D_800AB1EC = (*D_800AB1EC & 0xF0FFFFFF) | 0x20000000;
}
