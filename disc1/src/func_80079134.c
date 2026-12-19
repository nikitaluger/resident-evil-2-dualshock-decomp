/* adapted from similar verified C in func_80079160 (matched), with its names changed by decompdecomp */
extern volatile s32 *D_800AB230;

void func_80079134(void) {
    *D_800AB230 = (*D_800AB230 & 0xF0FFFFFF) | 0x20000000;
}
